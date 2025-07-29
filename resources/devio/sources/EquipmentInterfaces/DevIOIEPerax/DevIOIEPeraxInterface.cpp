//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4251 4275)
#endif

#define SECURITY_WIN32
#include <WinSock2.h>
#include <Windows.h>
#include <http.h>

#include "DevIOIEPeraxInterface.h"

extern "C"
{
#include "DevioIEModbusAddress.h"
}

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h> 
#include <conio.h>
#include <sys\types.h>
#include <sys\stat.h>
#include <iostream>

#include <locale>
#include <codecvt>

#include <boost/regex.hpp>
#include <libxml/tree.h>

#include <DevIOKitTrace.h>
#include <DevIOCreateThread.h>
#include <ServError.h>

class HttpError :public ServNT::ErrorSystem<HttpError>
{};

//-----------------------------------------------------------------------------
// DevIOIEPeraxInterface class
//-----------------------------------------------------------------------------
PCSTR DevIOIEPeraxInterface::m_szVersion		= "V2.0";
PCSTR DevIOIEPeraxInterface::m_szVariantType	= "33";

// Parameter description repository
//  Expose here all possible parameters for command line, equipement interface, equipment, blocs and data
//  
DevIOParameterDescription DevIOIEPeraxInterface::m_parametersDescription[] =
{
	// Command line parameters - MANDATORY
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeHandle,					"-HANDLE" },
	{ ParamIeNumber,					"-NUMBER" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeXmlRpcPort,				"-IN",				DEVIO_PARAMETER_NUMBER(0) },

	// Equipment interface parameters - MANDATORY =>	Get the address of the equipment modbus MANDATORY
	{ ParamModbusDll,					"-DLL",				"RTUMaster" },

	// Equipment parameters
	{ ParamEquipmentModbusAddress,		"-MOD" },
	{ ParamEquipmentNoSignal,			"-NOSIG",			DevIOParameterDescription::NoValue },
	{ ParamEquipmentYearOffset,			"-YO",				DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamModbusFrameSize,				"-FS",				DEVIO_PARAMETER_NUMBER( MODBUS_MAX_BYTES_EXTENDED_PDU )},
	{ ParamEquipmentDeviceType,			"-TYPE" },	
	{ ParamIeRpcLog,						"-LR",				DevIOParameterDescription::NoValue },
	{ ParamIeUpdateTime,					"-UT",				DevIOParameterDescription::NoValue },
	// Last parameter - MANDATORY
	{ ParamLast }
};


PCSTR DevIOIEPeraxInterface::m_modbusDllPrefix = "DevIOIEDLLModbus";

DevIOIEPeraxInterface * DevIOIEPeraxInterface::pPeraxInterface = 0;

DevIOIEPeraxInterface::DevIOIEPeraxInterface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_stopChannelProcessing( false )
{
}

VOID DevIOIEPeraxInterface::main(INT argc, CHAR *argv[])
{
	pPeraxInterface = this;
	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIOScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2023 PERAX %s",		
			m_szVersion );

		setupBinPath();

		if (!parameters[ParamIeServer].in(argc, argv).getValue( m_szServerName ) ||
			!parameters[ParamIeName].in(argc, argv).getValue( m_szInternalName ) ||
			!parameters[ParamIeNumber].in(argc, argv).getValue( m_usNumber ) )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\nBad parameters");
			throw InitError();
		}

		DevIOKitInitializer devIOKitInitializer(m_szInternalName, m_szServerName);
		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();
		m_logAll = parameters[ParamIeRpcLog].in(argc, argv).isSet();
		m_updateTime = parameters[ParamIeUpdateTime].in(argc, argv).isSet();

		USHORT port;
		if (parameters[ParamIeXmlRpcPort].in(argc, argv).isSet())
		{
			parameters[ParamIeXmlRpcPort].in(argc, argv).getValue(port);
			try {
				m_xmlRpcServer = std::make_shared<XmlRpcServer>(port, m_logAll);
			}
			catch (ServNT::Error& e)
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Error initializing scadaCall server: %s", e.why().c_str());
			}
		}

		// Démarrer les threads ==> Start threads
		DevIOTimerInit(FALSE);
		m_connectedEquipments.startEventProcessing();
		m_channelProcessingThread.start(this, &DevIOIEPeraxInterface::channelProcessing);
		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		e_DEVIO_Status usErreur;
		
		do
		{
			// The task is declared in the DEVIO system
			// it waits for messages from the DevIO server
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur );
			

			if ( usErreur == DEVIO_OK )     // Step1
			{
				// Processing the request
				switch ( request.rid() )
				{				
				    
				   case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :					
						// Equipment interface initialisation
						setup(request);
						break;

					case DEVIO_RID_EQUIPMENT:						
						// Logical equipment connection/disconnection												
						m_connectedEquipments.pushConnectDisconnectEvent(request);											
						
						break;

					case DEVIO_RID_READ:
					case DEVIO_RID_WRITE:
						// data read/write
						m_connectedEquipments.pushReadWriteDataEvent(request);
						break;
				
					case DEVIO_RID_READ_DAYTIME:					
					case DEVIO_RID_WRITE_DAYTIME:
						// lecture/écriture de l'heure équipement => reading / writing time equipment
						m_connectedEquipments.pushReadWriteTimeEvent(request);
						break;				

					case DEVIO_RID_HISTORICAL:
							m_connectedEquipments.pushHistoricalEvent(request);
						break;

					case DEVIO_RID_STOP :
						// interface stop
						usErreur = DEVIO_WAIT_INIT; 
						stopRequest = request;
						break;

					default :
						// unsupported request
						request->sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
				}

				if ( request->sStatus.usEquipmentInterface != DEVIO_OK )  // Step 11
				{
					// l'interface stop => stop interface
					usErreur = DEVIO_WAIT_INIT;
				}
			}
		}
		while( (usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA) ); // Step 12 ..... usErreur = DEVIO_OK

		m_stopChannelProcessing = true;
		m_channelProcessingThread.wait();
		m_connectedEquipments.stopEventProcessing();
		m_xmlRpcServer.reset();

		DevIOTimerUninit();
	}
	catch (const InitError &)
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(5000);
	}
}

VOID DevIOIEPeraxInterface::setupBinPath()
{
	HKEY hKey;
	LONG rc = RegOpenKeyEx( HKEY_LOCAL_MACHINE,
		"Software\\TECHNILOG\\DevIOParameters",
		0,
		KEY_QUERY_VALUE,
		&hKey );

	if ( rc != ERROR_SUCCESS )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't open HKLM\\Software\\TECHNILOG\\DevIOParameters");
		throw InitError();
	}

	DWORD size = 0;
	rc = RegQueryValueEx( hKey, "PATH_BIN", 0, 0, 0, &size );

	if ( rc != ERROR_SUCCESS && rc != ERROR_MORE_DATA )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError();
	}

	auto_ptr<char> buffer( new char[ size ] );

	rc = RegQueryValueEx(   hKey,
							"PATH_BIN",
							0,
							0,
							reinterpret_cast<BYTE *>( buffer.get() ),
							&size );

	if ( (rc != ERROR_SUCCESS) || (size < 1) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError();
	}

	m_binPath = string(buffer.get(), size - 1);

	if ( !m_binPath.empty() && *m_binPath.rbegin() != '\\' )
	{
		m_binPath += '\\';
	}

	RegCloseKey(hKey);
}

bool DevIOIEPeraxInterface::loadEntry( DllEntry &e, DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest, bool init )
{
typedef BOOL (*CheckFileSecurity) ( PSZ pszSourceFile );
CheckFileSecurity checkFileSecurity;

	checkFileSecurity = (CheckFileSecurity)GetProcAddress( GetModuleHandle( "devioapi.dll" ), "DevIOCheckFileSecurity" );

	std::string dll = m_binPath + "DevIOIEDLLModbus" + e.dll + ".dll";

	if (!checkFileSecurity((PSZ)dll.c_str()))
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Modbus layer <%s> not signed or invalid certificate !! ", dll.c_str() );
		return false;
	}

	e.modbusDllHandle = LoadLibrary( dll.c_str() );
	if ( e.modbusDllHandle == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Modbus layer not found !! " );
		return false;
	}

	// rechercher les points d'entrées sur les fonction d'init, d'émission...
	e.modbusDllFctInit = (CALLBACKDEVIOIEDLLINIT)GetProcAddress(e.modbusDllHandle,
																"DevIOIEDLLInitialisation");
	if ( e.modbusDllFctInit == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Modbus layer: DevIOIEDLLInitialisation not found !! " );
		return false;
	}

	e.modbusDllFctCnxDcnx = (CALLBACKDEVIOIEDLLCNX)GetProcAddress(	e.modbusDllHandle,
																	"DevIOIEDLLEquipmentConnectionDeconnexion");
	if ( e.modbusDllFctCnxDcnx == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Modbus layer: DevIOIEDLLEquipmentConnectionDeconnexion not found !! " );
		return false;
	}

	e.modbusDllFctSend = (CALLBACKDEVIOIEDLLSEND)GetProcAddress(e.modbusDllHandle,
																"DevIOIEDLLSend");
	if ( e.modbusDllFctSend == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Modbus layer: DevIOIEDLLSend not found !! " );
		return false;
	}
	e.modbusDllFctReceive = (CALLBACKDEVIOIEDLLRECEIVE)GetProcAddress(e.modbusDllHandle,
																"DevIOIEDLLReceive");
	if ( e.modbusDllFctReceive == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Modbus layer: DevIOIEDLLReceive not found !! " );
		return false;
	}

	e.modbusDllFctIoCtrl = (CALLBACKDEVIOIEDLLIOCTRL)GetProcAddress(e.modbusDllHandle,
																	"DevIOIEDLLIoCtrl");
	if ( e.modbusDllFctIoCtrl == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Modbus layer: DevIOIEDLLIoCtrl not found !! " );
		return false;
	}
	e.modbusDllFctUpdateEqAdd = (CALLBACKDEVIOIEDLLUPDATEEQADD)GetProcAddress(e.modbusDllHandle,
																	          "DevIOIEDLLUpdateEquipmentAddress");
	if ( e.modbusDllFctUpdateEqAdd == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Modbus layer: DevIOIEDLLUpdateEquipmentAddress not found !! " );
		return false;
	}

	if ( init )
	{
		// on initialise la couche MODBUS inférieure
		DEVIOIEDLLINIT sDllLayerInit;
		memset( &sDllLayerInit, 0, sizeof(sDllLayerInit) );

		m_szServerName.copy( (PSZ) sDllLayerInit.aucServerName, DEVIO_LEN_OBJECT_NAME );
		m_szInternalName.copy( (PSZ) sDllLayerInit.aucInternalName, DEVIO_LEN_OBJECT_NAME );
		sDllLayerInit.psInitialisation = setupRequest.data();
		sDllLayerInit.CallBackReceive = modbusDllCallBackReceive;
		sDllLayerInit.bModbusProcessUnsollicitedData = TRUE;
		sDllLayerInit.IeTransmitReceive = TRUE; //c'est IE qui transmet les données reçues du canal à la DLL!

		setupRequest->sHeader.sStatus.usEquipmentInterface = e.modbusDllFctInit(&sDllLayerInit);
	}

	return true;
}

VOID DevIOIEPeraxInterface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	// Store path for description display in trace mode
	DevIOSetDataBasePath(setupRequest->pszDataBase);

	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen); // à l'init on force l'affichage

	m_dataBasePath = setupRequest->pszDataBase;

	// We should find the -DLL <xxxx> argument where <xxxx> is the modbus lower layer DLL
	// Defaulted to the RTU master DLL

	

	std::string dllString;
	if ( !parameters[ ParamModbusDll ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( dllString ) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}
	std::set<std::string> dllSet;
		// boost::split ne fonctionne pas !
	std::string token;
	while ( !dllString.empty() )
	{
		std::string::size_type p = dllString.find( ',' );
		if ( p != std::string::npos )
		{
			token = dllString.substr( 0, p );
			dllString.erase( 0, p+1 );
		}
		else
		{
			token = dllString;
			dllString = "";
		}
		p = token.find( ':' );
		if ( p == std::string::npos )
		{
			token = ".*:" + token;
			p = 2;
		}
		if ( p != std::string::npos )
		{
			DllEntry entry;
			std::string channel = token.substr( 0, p );

			entry.dll = token.substr( p+1 );

			p = 0;
			while ( ( p = channel.find_first_of( "?*", p+1 ) ) != std::string::npos )
			{
				if ( p == 0 || ( channel[p-1] != '.' && channel[p-1] != ']' ) )
				{
					if ( channel[ p ] == '?' )
					{
						channel[ p ] = '.';
					}
					else
					{
						channel.insert( p, "." );
					}
				}
			}

			if ( loadEntry( entry, setupRequest, dllSet.find( entry.dll ) == dllSet.end() ) )
			{
				m_dllMap.insert( std::make_pair( channel, entry ) );
				dllSet.insert( entry.dll );
			}
			else
			{
				setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_ERROR_LOAD;
				return;
			}
		}
	}

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;



	/*m_modbusDllFctUpdateEqAdd = (CALLBACKDEVIOIEDLLUPDATEEQADD)GetProcAddress(m_modbusDllHandle,
																	          "DevIOIEDLLUpdateEquipmentAddress");
	if ( m_modbusDllFctUpdateEqAdd == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer: DevIOIEDLLUpdateEquipmentAddress not found !! " );
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_ERROR_LOAD;
		return;
	}*/

}

USHORT DevIOIEPeraxInterface::modbusDllCallBackReceive(PDEVIOIEDLLSENDRECEIVE psReceive)
{	
	
	switch ( psReceive->sStatus.usChannel )
	{
		case DEVIO_OK:
		case DEVIO_DISCONNECTION:
		case DEVIO_INCOMING_CALL:
			DevIOScreenMsg(DEVIO_SCR_BLACK,"\n DevIOIEPeraxInterface::modbusDllCallBackReceive Channel & Equipment Status %s %s",
							DevIOStatus2Text((e_DEVIO_Status)psReceive->sStatus.usChannel),
							DevIOStatus2Text((e_DEVIO_Status)psReceive->sStatus.usEquipment));
			DevIOIEPeraxInterface::global().m_connectedEquipments.pushModbusEvent(psReceive);
			break;
	}

	return DEVIO_OK;
}

const DevIOIEPeraxInterface::DllEntry& DevIOIEPeraxInterface::getModbusDll( std::string channel ) const
{
	if ( channel.find( m_szServerName ) == 0 )
		channel.erase( 0, m_szServerName.length() );

	DllMap::const_iterator it = m_dllMap.begin(),
			e = m_dllMap.end();
	for ( ; it != e; ++it )
	{
		boost::regex re( it->first );
		boost::cmatch what;
		if ( boost::regex_match( channel.c_str(), what, re ) )
		{
			return it->second;
		}
	}

	throw DllNotFound( "Error: no DLL found for <%s>" ) % channel.c_str();
}


//-----------------------------------------------------------------------------
// class DevIOIEPeraxInterface::DevIOKitInitializer
//-----------------------------------------------------------------------------
DevIOIEPeraxInterface::DevIOKitInitializer::DevIOKitInitializer(const string & szInternalName, const string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIOScreenMsg( DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n",
					szInternalName.c_str(),
					DevIOStatus2Text(usErreur) );

	if ( usErreur != DEVIO_OK ) throw InitError();
}

DevIOIEPeraxInterface::DevIOKitInitializer::~DevIOKitInitializer()
{
	DevIOClose();
}
DWORD DevIOIEPeraxInterface::channelProcessing(LPVOID unused)
{
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) m_szInternalName.c_str() );
	e_DEVIO_Status usErreur;
	
	do {
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_NO_WAIT );
		
		if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL  )
		{
			try {
				CHAR source[ DEVIO_NAME_LAYER + 1 ];
				sprintf( source, channelData.source() );
				getModbusDll( std::string( channelData.source() ) ).modbusDllFctReceive(channelData.rid(),
																					  source,
																					  static_cast<USHORT>(channelData.length()),
																					  channelData.data());
			}
			catch ( Error &e )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing channel event from %s\n %s")
					% channelData.source()
					% e;
			}
		}
	}
	while ( !m_stopChannelProcessing );

	return 0;
}

DevIOIEPeraxInterface::XmlRpcServer::XmlRpcServer(int port, bool logAll)
	: m_logAll(logAll)
{
	m_timer.setCallBack(this, &XmlRpcServer::timerHandler);
	m_timer.start(1000, true);

	HTTPAPI_VERSION HttpApiVersion = HTTPAPI_VERSION_2;
	ULONG retCode = HttpInitialize(HttpApiVersion, HTTP_INITIALIZE_SERVER, NULL);
	if (retCode != NO_ERROR)
		throw HttpError::create(retCode, "HttpInitialize");

	m_ssID = HTTP_NULL_ID;
	retCode = HttpCreateServerSession(HttpApiVersion, &m_ssID, 0);
	if (retCode != NO_ERROR)
		throw HttpError::create(retCode, "HttpCreateServerSession");

	m_urlGroupId = HTTP_NULL_ID;
	retCode = HttpCreateUrlGroup(m_ssID, &m_urlGroupId, 0);
	if (retCode != NO_ERROR)
		throw HttpError::create(retCode, "HttpCreateUrlGroup");

	retCode = HttpCreateRequestQueue(HttpApiVersion, L"DevIOQueue", NULL, 0, &m_hReqQueue);
	if (retCode != NO_ERROR)
		throw HttpError::create(retCode, "HttpCreateRequestQueue");

	HTTP_BINDING_INFO bindingProperty;
	bindingProperty.Flags.Present = 1;
	bindingProperty.RequestQueueHandle = m_hReqQueue;

	retCode = HttpSetUrlGroupProperty(m_urlGroupId, HttpServerBindingProperty, &bindingProperty, sizeof(bindingProperty));
	if (retCode != NO_ERROR)
		throw HttpError::create(retCode, "HttpSetUrlGroupProperty");

	HTTP_TIMEOUT_LIMIT_INFO CGTimeout;
	ZeroMemory(&CGTimeout, sizeof(HTTP_TIMEOUT_LIMIT_INFO));

	CGTimeout.Flags.Present = 1;
	CGTimeout.EntityBody = 50;

	retCode = HttpSetUrlGroupProperty(m_urlGroupId, HttpServerTimeoutsProperty, &CGTimeout, sizeof(HTTP_TIMEOUT_LIMIT_INFO));
	if (retCode != NO_ERROR)
		throw HttpError::create(retCode, "HttpSetUrlGroupProperty");

	wchar_t buffer[20];
	retCode = HttpAddUrlToUrlGroup(m_urlGroupId, (std::wstring(L"http://+:") + _itow(port, buffer, 10) + L"/RPC2").c_str(), 0, 0);
	if (retCode != NO_ERROR)
		throw HttpError::create(retCode, "HttpAddUrlToUrlGroup");

	m_httpProcessingThread.start(this, &XmlRpcServer::httpProcessing);
}

DevIOIEPeraxInterface::XmlRpcServer::~XmlRpcServer()
{
	if (!HTTP_IS_NULL_ID(&m_urlGroupId))
	{
		HttpRemoveUrlFromUrlGroup(m_urlGroupId, NULL, HTTP_URL_FLAG_REMOVE_ALL);
		HttpCloseUrlGroup(m_urlGroupId);
	}
	if (!HTTP_IS_NULL_ID(&m_ssID))
		HttpCloseServerSession(m_ssID);

	if (m_hReqQueue)
		HttpCloseRequestQueue(m_hReqQueue);

	HttpTerminate(HTTP_INITIALIZE_SERVER, NULL);
}

#define INITIALIZE_HTTP_RESPONSE( resp, status, reason )                    \
    do                                                                      \
    {                                                                       \
        RtlZeroMemory( (resp), sizeof(*(resp)) );                           \
        (resp)->StatusCode = (status);                                      \
        (resp)->pReason = (reason);                                         \
        (resp)->ReasonLength = (USHORT) strlen(reason);                     \
    } while (FALSE)

#define ADD_KNOWN_HEADER(Response, HeaderId, RawValue)                      \
    do                                                                      \
    {                                                                       \
        (Response).Headers.KnownHeaders[(HeaderId)].pRawValue = (RawValue); \
        (Response).Headers.KnownHeaders[(HeaderId)].RawValueLength =        \
            (USHORT) strlen(RawValue);                                      \
    } while(FALSE)

#define COMPARE_HEADER(Response, HeaderId, RawValue) \
	(std::string((Response).Headers.KnownHeaders[(HeaderId)].pRawValue, \
			(Response).Headers.KnownHeaders[(HeaderId)].RawValueLength) == std::string(RawValue))

DWORD sendHttpResponse(HANDLE hReqQueue, HTTP_REQUEST_ID requestId, USHORT StatusCode, PSTR pReason, ULONG entitySize, PSTR pEntityString)
{
	HTTP_RESPONSE   response;
	HTTP_DATA_CHUNK dataChunk;

	INITIALIZE_HTTP_RESPONSE(&response, StatusCode, pReason);
	ADD_KNOWN_HEADER(response, HttpHeaderContentType, "text/xml");

	if (pEntityString)
	{
		dataChunk.DataChunkType = HttpDataChunkFromMemory;
		dataChunk.FromMemory.pBuffer = pEntityString;
		dataChunk.FromMemory.BufferLength = entitySize == 0 ? (ULONG)strlen(pEntityString) : entitySize;

		response.EntityChunkCount = 1;
		response.pEntityChunks = &dataChunk;
	}

	DWORD bytesSent;
	DWORD result = HttpSendHttpResponse(hReqQueue, requestId, 0, &response, NULL, &bytesSent, NULL, 0, NULL, NULL);

	return result;
}

DWORD WINAPI DevIOIEPeraxInterface::XmlRpcServer::httpProcessing(LPVOID lpParameter)
{
	ULONG requestBufferLength = sizeof(HTTP_REQUEST) + 2048;
	PCHAR pRequestBuffer = (PCHAR)DevIOMemAlloc(requestBufferLength);

	if (pRequestBuffer == NULL)
		return DEVIO_SYSTEM_ERROR;

	PHTTP_REQUEST pRequest = (PHTTP_REQUEST)pRequestBuffer;

	HTTP_REQUEST_ID    requestId;
	HTTP_SET_NULL_ID(&requestId);

	for (;;)
	{
		RtlZeroMemory(pRequest, requestBufferLength);

		DWORD bytesRead;
		ULONG result = HttpReceiveHttpRequest(m_hReqQueue, requestId, 0, pRequest, requestBufferLength, &bytesRead, NULL);

		if (NO_ERROR == result)
		{
			using convert_type = std::codecvt_utf8<wchar_t>;
			std::wstring_convert<convert_type, wchar_t> converter;
			std::string requestPath = converter.to_bytes(pRequest->CookedUrl.pAbsPath);

			std::string from;
			for (int i = 0; i < pRequest->Headers.UnknownHeaderCount; ++i)
			{
				if (_strnicmp(pRequest->Headers.pUnknownHeaders[i].pName, "X-Forwarded-For", pRequest->Headers.pUnknownHeaders[i].NameLength) == 0)
				{
					std::string value(pRequest->Headers.pUnknownHeaders[i].pRawValue, pRequest->Headers.pUnknownHeaders[i].RawValueLength);
					boost::smatch m;
					if (boost::regex_match(value, m, boost::regex("([^, ]*)(, ([^, ]*))?")))
						from = m.str(1);
					break;
				}
			}

			if (from.empty())
			{
				std::vector<wchar_t> remoteAddressBuffer(50);

				if (pRequest->Address.pRemoteAddress->sa_family == AF_INET6)
				{
					auto inAddr = &reinterpret_cast<SOCKADDR_IN6*>(pRequest->Address.pRemoteAddress)->sin6_addr;
					InetNtopW(AF_INET6, inAddr, &remoteAddressBuffer[0], remoteAddressBuffer.size());
				}
				else if (pRequest->Address.pRemoteAddress->sa_family == AF_INET)
				{
					auto inAddr = &reinterpret_cast<SOCKADDR_IN*>(pRequest->Address.pRemoteAddress)->sin_addr;
					InetNtopW(AF_INET, inAddr, &remoteAddressBuffer[0], remoteAddressBuffer.size());
				}
				else
					remoteAddressBuffer[0] = L'\0';

				from = converter.to_bytes(remoteAddressBuffer.data());
			}
			if (m_logAll)
			{
				std::map<HTTP_VERB, string> verbs = { {HttpVerbCONNECT, "CONNECT"},
					{HttpVerbCOPY, "COPY"},
					{HttpVerbDELETE, "DELETE"},
					{HttpVerbGET, "GET"},
					{HttpVerbHEAD, "HEAD"},
					{HttpVerbLOCK, "LOCK"},
					{HttpVerbMKCOL, "MKCOL"},
					{HttpVerbMOVE, "MOVE"},
					{HttpVerbOPTIONS, "OPTIONS"},
					{HttpVerbPOST, "POST"},
					{HttpVerbPROPFIND, "PROPFIND"},
					{HttpVerbPROPPATCH, "PROPPATCH"},
					{HttpVerbPUT, "PUT"},
					{HttpVerbSEARCH, "SEARCH"},
					{HttpVerbTRACE, "TRACE"},
					{HttpVerbTRACK, "TRACK"},
					{HttpVerbUNLOCK, "UNLOCK"},
				};
				std::string verb;
				decltype(verbs)::iterator ii = verbs.find(pRequest->Verb);
				if (ii != verbs.end())
					verb = ii->second;
				else if (pRequest->pUnknownVerb != nullptr)
					verb = std::string(pRequest->pUnknownVerb, pRequest->UnknownVerbLength);

				DevIOScreenMsg(DEVIO_SCR_BLACK, "\n scadaCall: incoming HTTP request from <%s> <%s><%s>", from.c_str(), requestPath.c_str(), verb.c_str());
			}

			if (requestPath != "/RPC2" || pRequest->Verb != HttpVerbPOST || !COMPARE_HEADER(*pRequest, HttpHeaderContentType, "text/xml"))
			{
				sendHttpResponse(m_hReqQueue, pRequest->RequestId, 400, "INVALID", 0, 0);
				continue;
			}

			std::string data;
			if (pRequest->Flags & HTTP_REQUEST_FLAG_MORE_ENTITY_BODY_EXISTS)
			{
				ULONG bytesRead = 0;
				ULONG entityBufferLength = 2048;
				PCHAR pEntityBuffer = (PCHAR)DevIOMemAlloc(entityBufferLength);

				for (;;)
				{
					DWORD result = HttpReceiveRequestEntityBody(m_hReqQueue, pRequest->RequestId, 0, pEntityBuffer, entityBufferLength, &bytesRead, NULL);
					if (result != NO_ERROR && result != ERROR_HANDLE_EOF)
					{
						DevIOMemFree(pEntityBuffer);
						return false;
					}
					data += std::string((PSZ)pEntityBuffer, bytesRead);
					if (result == ERROR_HANDLE_EOF)
					{
						DevIOMemFree(pEntityBuffer);
						break;
					}
				}
			}
			/*
			* <?xml version="1.0"?>
			* <methodCall>
			* 	<methodName>scada.StationCall</methodName>
			* 	<params>
			* 		<param>
			* 			<value>
			* 				<i4>65535</i4>
			* 			</value>
			* 		</param>
			* 		<param>
			* 			<value>
			* 				<i4>1</i4>
			* 			</value>
			* 		</param>
			* 	</params>
			* </methodCall>
			*/
			xmlDocPtr doc = xmlReadMemory(data.c_str(), data.length(), "rpc.xml", NULL, 0);
			xmlNode* root_element = xmlDocGetRootElement(doc);
			std::vector<std::string> params;
			std::string methodName;
			const std::map<std::string, int> nodes = { {"methodCall", 0}, {"params", 1}, {"param", 2}, {"value", 3} };
			int level = 0;
			if (root_element != 0)
			{
				// ; node = node->next != 0 ? node->next : node->parent != 0 ? node->parent->next : 0
				xmlNode* node = root_element;
				while (node != 0)
				{
					if (node->type == XML_ELEMENT_NODE)
					{
						decltype(nodes)::const_iterator ni;
						while ((ni = nodes.find((PSZ)node->name)) != nodes.end() && level == ni->second)
						{
							if (node->children != 0)
							{
								node = node->children;
								level += 1;
							}
							else
								break;
						}
						if (node != 0 && level == 4 && strcmp((char*)node->name, "i4") == 0 && node->children != 0)
						{
							params.push_back((char*)node->children->content);
						}
						else if (node != 0 && level == 1 && strcmp((char*)node->name, "methodName") == 0 && node->children != 0)
						{
							methodName = (char*)node->children->content;
						}
					}
					if (node->next != 0)
						node = node->next;
					else
					{
						do {
							node = node->parent;
							level -= 1;
						} while (level > 0 && node != 0 && node->next == 0);
						node = node != 0 ? node->next : 0;
					}
				}
			}

			std::string reply;
			if (methodName == "scada.StationCall" && params.size() == 2)
			{
				std::string address = (boost::format("%s/%s") % params[0] % params[1]).str();
				DevIOScreenMsg(DEVIO_SCR_GREEN, "\n scadaCall: incoming request from <%s> (<%s>)", address.c_str(), from.c_str());


				DevIOScopedLock g(m_mutex);
				m_incomingRequestMap.insert(std::make_pair(address, IncomingRequest() = { 10, m_hReqQueue, pRequest->RequestId }));
				DevIOReqUnsollicitedCallback((PSZ)DevIOIEPeraxInterface::global().serverName().c_str(),
					"",
					"",
					(PSZ)address.c_str(),
					"",
					TRUE);
			}
			else
			{
				reply = "<?xml version=\"1.0\"?><methodResponse><fault><value><struct><member><name>faultCode</name><value><int>4</int></value></member><member><name>faultString</name><value><string>Too many parameters.</string></value></member></struct></value></fault></methodResponse>";
				result = sendHttpResponse(m_hReqQueue, pRequest->RequestId, 200,
					"OK",
					(ULONG)reply.length(),
					reply.empty() ? nullptr : (PSTR)reply.c_str());

			}

			//
			// Reset the Request ID so that we pick up the next request.
			//
			HTTP_SET_NULL_ID(&requestId);
		}
		else if (result == ERROR_MORE_DATA)
		{
			//
			// The input buffer was too small to hold the request headers
			// We have to allocate more buffer & call the API again.
			//
			// When we call the API again, we want to pick up the request
			// that just failed. This is done by passing a RequestID.
			//
			// This RequestID is picked from the old buffer.
			//
			requestId = pRequest->RequestId;

			//
			// Free the old buffer and allocate a new one.
			//
			requestBufferLength = bytesRead;
			DevIOMemFree(pRequestBuffer);
			pRequestBuffer = (PCHAR)DevIOMemAlloc(requestBufferLength);

			if (pRequestBuffer == NULL)
			{
				result = ERROR_NOT_ENOUGH_MEMORY;
				break;
			}

			pRequest = (PHTTP_REQUEST)pRequestBuffer;

		}
		else if (ERROR_CONNECTION_INVALID == result &&
			!HTTP_IS_NULL_ID(&requestId))
		{
			// The TCP connection got torn down by the peer when we were
			// trying to pick up a request with more buffer. We'll just move
			// onto the next request.

			HTTP_SET_NULL_ID(&requestId);
		}
		else
		{
			break;
		}

	} // for(;;)

	if (pRequestBuffer)
	{
		DevIOMemFree(pRequestBuffer);
	}


	return 0;
}

void DevIOIEPeraxInterface::XmlRpcServer::signalIncomingConnection(std::string const& address, int code, std::string const& fault)
{
	DevIOScopedLock g(m_mutex);
	auto ii = m_incomingRequestMap.find(address);
	if (ii == m_incomingRequestMap.end())
		return;

	std::string reply;
	if (code == 0)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n scadaCall: <%s> connected", address.c_str());
		reply = "<?xml version='1.0'?><methodResponse><params><param><value><string>OK</string></value></param></params></methodResponse>";
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n scadaCall: <%s> error trying to connect <%d><%s>", address.c_str(), code, fault.c_str());
		reply = (boost::format("<?xml version=\"1.0\"?><methodResponse><fault><value><struct><member><name>faultCode</name><value><int>%s</int></value></member><member><name>faultString</name><value><string>%s</string></value></member></struct></value></fault></methodResponse>") % code % fault).str();
	}
	sendHttpResponse(ii->second.hRequest, ii->second.requestId, 200,
		"OK",
		(ULONG)reply.length(),
		reply.empty() ? nullptr : (PSTR)reply.c_str());

	m_incomingRequestMap.erase(ii);
}

void DevIOIEPeraxInterface::XmlRpcServer::timerHandler(const DevIOTimerEvent& event)
{
	DevIOScopedLock g(m_mutex);
	auto ii = m_incomingRequestMap.begin();
	while (ii != m_incomingRequestMap.end())
	{
		ii->second.counter -= 1;
		if (ii->second.counter == 0)
		{
			// timeout, le transmetteur n'existe pas
			//  à modifier
			std::string reply = "<?xml version=\"1.0\"?><methodResponse><fault><value><struct><member><name>faultCode</name><value><int>4</int></value></member><member><name>faultString</name><value><string>Unknown device or DevIO overloaded.</string></value></member></struct></value></fault></methodResponse>";
			DevIOScreenMsg(DEVIO_SCR_RED, "\n scadaCall: <%s> not in DevIO project", ii->first.c_str());

			sendHttpResponse(ii->second.hRequest, ii->second.requestId, 200,
				"OK",
				(ULONG)reply.length(),
				reply.empty() ? nullptr : (PSTR)reply.c_str());

			m_incomingRequestMap.erase(ii++);
		}
		else
			++ii;
	}
}
