//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251 4503 )
#endif

#include <winsock2.h> // must be included before windows.h
#include "Interface.h"
#include "EventConnect.h"
#include "EventModbus.h"
#include "EventReadWriteData.h"
#include "EventReadHistorical.h"
#include "EventReadWriteFile.h"
#include "EventDiscovery.h"
#include "DevIOKitTrace.h"

#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h> 
#include <conio.h>

#include <sys\types.h>
#include <sys\stat.h>

#include <vector>
#include <set>

#include <memory>
#include <boost/regex.hpp>

namespace DevIO { namespace LacbusIE {

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::m_szVersion = "V2.1";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },

	// Paramètres de l'interface équipement
	{ ParamIeDLL,						"-DLL" },
	{ ParamIeConnectTO,					"-CTO" },
	{ ParamIeAddressIsSN,				"-ASN",				DevIOParameterDescription::NoValue },
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue },
	{ ParamIeNoLock,					"-NOLOCK",			DevIOParameterDescription::NoValue },

	// Paramètres de l'interface équipement, ou des équipements
	{ ParamIeEqPCNumber,				"-PC" },
	{ ParamIeEqSofbusPL,				"-SOFBUS",			DevIOParameterDescription::NoValue },
	{ ParamIeSlaveAddress,				"-SA",				DEVIO_PARAMETER_NUMBER(0) },
	{ ParamIeEqKeepAlivePeriod,			"-KAP",				DEVIO_PARAMETER_NUMBER(5) },
	{ ParamIeEqKeepAliveMax,			"-KAM",				DEVIO_PARAMETER_NUMBER(12) },
	{ ParamMaxDay,						"-MAXD",			DEVIO_PARAMETER_NUMBER(0) },

	// Paramètres de l'équipement
	{ ParamEqUpdateTime,				"-UPDTIME",			DevIOParameterDescription::NoValue },
	{ ParamEqFullHisto,					"-FULLHISTO",		DevIOParameterDescription::NoValue },
	{ ParamEqAcqAlarms,					"-ACQALARM",		DevIOParameterDescription::NoValue },
	{ ParamEqDiscoverTC,				"-DTC",				DevIOParameterDescription::NoValue },
	{ ParamEqEquipmentType,				"-EQPT" },
	{ ParamEqLacbusRTU,					"-LACBUS",			DevIOParameterDescription::NoValue },

	// Adresses des données
	{ ParamAdrMod,						"-MOD" },
	{ ParamAdrId1,						"-ID1" },
	{ ParamAdrId2,						"-ID2" },

	// Paramètres des données

	// Adresses des données historiques

	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_stopChannelProcessing( false )
	, m_sofbusPL( false )
	, m_sofbusPLForced( false )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_connectTimeout( 0UL )
	, m_useSerialNumber(false)
	, m_defaultMaxDay(0)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		std::string exe = argv[0];
		size_t p = exe.rfind( '\\' );
		if ( p != std::string::npos )
			exe.erase( 0, p + 1 );

		if ( exe == "DevIOIESofbusPL.exe" )
		{
			m_sofbusPL = true;
			m_sofbusPLForced = true;
		}

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2010 %s %s" ) % ( m_sofbusPL ? "SOFBUS-PL" : "LACBUS-RTU" ) % m_szVersion;

		setupBinPath();

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError("Error: Bad parameters");
		}

		Initializer initializer(m_szInternalName, m_szServerName, m_sofbusPL);

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();

		// Démarrer les threads
		DevIOTimerInit(FALSE); // Pb de deadlock entre les timers et modbus ip sinon
		eventManager.startEventProcessing();
		m_channelProcessingThread.start(this, &Interface::channelProcessing);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		e_DEVIO_Status usErreur;

		do
		{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur );

			if ( usErreur == DEVIO_OK )
			{
				// on traite la demande.
				switch ( request.rid() )
				{
					case DEVIO_RID_INIT_INTERFACE_EQUIPMENT :
						// initialisation de l'interface equipement
						setup(request);
						break;

					case DEVIO_RID_EQUIPMENT:
						// commande de connexion/déconnexion logique équipement
						connectOrDisconnect( request );
						break;

					case DEVIO_RID_READ:
					case DEVIO_RID_WRITE:
						// lecture/écriture de données
						eventManager.pushEvent( new EventReadWriteData( request ) );
						break;

					case DEVIO_RID_READ_DAYTIME:
					case DEVIO_RID_WRITE_DAYTIME:
						request->sStatus.usBoard = DEVIO_OK;
						request->sStatus.usEquipmentInterface = DEVIO_OK;
						break;

					case DEVIO_RID_HISTORICAL:
						// lecture d'historique
						eventManager.pushEvent( new EventReadHistorical( request ) );
						break;

					case DEVIO_RID_FILE:
						// lecture/écriture de fichier
						eventManager.pushEvent( new EventReadWriteFile( request ) );
						break;

					case DEVIO_RID_DISCOVERY:
						// auto-découverte
						eventManager.pushEvent( new EventDiscovery( request ) );
						break;

					case DEVIO_RID_STOP :
						// arret de l'interface
						usErreur = DEVIO_WAIT_INIT; 
						stopRequest = request;
						break;

					default :
						// la demande est inconnue : on signale l'erreur dans le statut
						request->sStatus.usEquipmentInterface = DEVIO_NOT_SUPPORTED;
				}

				if ( request->sStatus.usEquipmentInterface != DEVIO_OK )
				{
					// arret de l'interface
					usErreur = DEVIO_WAIT_INIT;
				}
			}
		}
		while( (usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA) );

		// Arrêter les threads
		eventManager.stopEventProcessing();
		m_stopChannelProcessing = true;
		m_channelProcessingThread.wait();

		equipments.clear();

		DevIOTimerUninit();
	}
	catch (const InitError &)
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(5000);
	}
}

VOID Interface::setupBinPath()
{
	HKEY hKey;
	LONG rc = RegOpenKeyEx( HKEY_LOCAL_MACHINE,
		"Software\\TECHNILOG\\DevIOParameters",
		0,
		KEY_QUERY_VALUE,
		&hKey );

	if ( rc != ERROR_SUCCESS )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Can't open HKLM\\Software\\TECHNILOG\\DevIOParameters");
		throw InitError("Error: Can't open HKLM\\Software\\TECHNILOG\\DevIOParameters");
	}

	DWORD size = 0;
	rc = RegQueryValueEx( hKey, "PATH_BIN", 0, 0, 0, &size );

	if ( rc != ERROR_SUCCESS && rc != ERROR_MORE_DATA )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError("Error: Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
	}

	std::auto_ptr<char> buffer( new char[ size ] );

	rc = RegQueryValueEx(   hKey,
							"PATH_BIN",
							0,
							0,
							reinterpret_cast<BYTE *>( buffer.get() ),
							&size );

	if ( (rc != ERROR_SUCCESS) || (size < 1) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError("Error: Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
	}

	m_binPath = std::string(buffer.get(), size - 1);

	if ( !m_binPath.empty() && *m_binPath.rbegin() != '\\' )
	{
		m_binPath += '\\';
	}

	RegCloseKey(hKey);
}

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;

	std::string dllString;
	if ( !parameters[ ParamIeDLL ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.getValue( dllString ) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameter");
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_PARAMETERS;
		return;
	}

	parameters[ParamIeSlaveAddress].in((PCSTR)setupRequest->sEquipmentInterface.aucArguments).getValue(m_slaveAddress);

	std::set<std::string> dllSet;

	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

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

	m_centralStation = 1;
	DevIOParameter centralStationParam = parameters[ Interface::ParamIeEqPCNumber ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments );
	if ( centralStationParam.isSet() )
		centralStationParam.getValue( m_centralStation );

	m_Ihdc = parameters[ Interface::ParamIeIhdc ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_noLock = parameters[ Interface::ParamIeNoLock ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_sofbusPL = m_sofbusPL || parameters[ Interface::ParamIeEqSofbusPL ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	parameters[Interface::ParamIeEqKeepAlivePeriod]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.getValue(m_keepAlivePeriod);

	parameters[Interface::ParamIeEqKeepAliveMax]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.getValue(m_keepAliveMax);

	m_useSerialNumber = parameters[ Interface::ParamIeAddressIsSN ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	DevIOParameter connectTimeoutParam = parameters[ Interface::ParamIeConnectTO ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments );
	if ( connectTimeoutParam.isSet() )
		connectTimeoutParam.getValue( m_connectTimeout );

	parameters[Interface::ParamMaxDay].in((PCSTR)setupRequest->sEquipmentInterface.aucArguments).getValue(m_defaultMaxDay);

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
}

bool Interface::loadEntry( DllEntry &e, DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest, bool init )
{
	typedef BOOL (*CheckFileSecurity) ( PSZ pszSourceFile );
	CheckFileSecurity checkFileSecurity;
 
	checkFileSecurity = (CheckFileSecurity)GetProcAddress( GetModuleHandle( "devioapi.dll" ), "DevIOCheckFileSecurity" );

	std::string dll = m_binPath + "DevIOIEDLLModbus" + e.dll + ".dll";

	if (!checkFileSecurity((PSZ)dll.c_str()))
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer <%s> not signed or invalid certificate !! ", dll.c_str() );
		return false;
	}

	e.modbusDllHandle = LoadLibrary( dll.c_str() );
	if ( e.modbusDllHandle == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer not found !! " );
		return false;
	}

	// rechercher les points d'entrées sur les fonction d'init, d'émission...
	e.modbusDllFctInit = (CALLBACKDEVIOIEDLLINIT)GetProcAddress(e.modbusDllHandle,
																"DevIOIEDLLInitialisation");
	if ( e.modbusDllFctInit == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer: DevIOIEDLLInitialisation not found !! " );
		return false;
	}

	e.modbusDllFctCnxDcnx = (CALLBACKDEVIOIEDLLCNX)GetProcAddress(	e.modbusDllHandle,
																	"DevIOIEDLLEquipmentConnectionDeconnexion");
	if ( e.modbusDllFctCnxDcnx == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer: DevIOIEDLLEquipmentConnectionDeconnexion not found !! " );
		return false;
	}

	e.modbusDllFctSend = (CALLBACKDEVIOIEDLLSEND)GetProcAddress(e.modbusDllHandle,
																"DevIOIEDLLSend");
	if ( e.modbusDllFctSend == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer: DevIOIEDLLSend not found !! " );
		return false;
	}
	e.modbusDllFctReceive = (CALLBACKDEVIOIEDLLRECEIVE)GetProcAddress(e.modbusDllHandle,
																"DevIOIEDLLReceive");
	if ( e.modbusDllFctReceive == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer: DevIOIEDLLReceive not found !! " );
		return false;
	}

	e.modbusDllFctIoCtrl = (CALLBACKDEVIOIEDLLIOCTRL)GetProcAddress(e.modbusDllHandle,
																	"DevIOIEDLLIoCtrl");
	if ( e.modbusDllFctIoCtrl == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer: DevIOIEDLLIoCtrl not found !! " );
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

void Interface::connectOrDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	if ( connectRequest->usNumberOfEquipment != 1 )
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n No equipment to connect or disconnect");
		return;
	}

	switch ( connectRequest->sIoCtrl.usClass )
	{
		case DEVIO_CNX:
		{
			eventManager.pushEvent( new EventConnect(connectRequest) );
			break;
		}

		case DEVIO_DISCNX:
		{
			eventManager.pushEvent( new EventDisconnect(connectRequest) );
			break;
		}

		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unsupported request");
			connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
	}
}

DWORD Interface::channelProcessing(LPVOID unused)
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

USHORT Interface::modbusDllCallBackReceive(PDEVIOIEDLLSENDRECEIVE psReceive)
{
	switch ( psReceive->sStatus.usChannel )
	{
		case DEVIO_OK:
		case DEVIO_DISCONNECTION:
		case DEVIO_INCOMING_CALL:
			Interface::global().eventManager.pushEvent( new EventModbus( psReceive ) );
			break;
	}

	return DEVIO_OK;
}

const Interface::DllEntry& Interface::getModbusDll( std::string channel ) const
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
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName, bool sofbus)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2010 %s %s" ) % ( sofbus ? "SOFBUS-PL" : "LACBUS-RTU" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

} }
