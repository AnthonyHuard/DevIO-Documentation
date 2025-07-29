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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIEModbusInterface.h"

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

#include <curl/curl.h>

//-----------------------------------------------------------------------------
// class DevIOIEModbusInterface
//-----------------------------------------------------------------------------
PCSTR DevIOIEModbusInterface::m_szVersion		= "V1.0";
PCSTR DevIOIEModbusInterface::m_szVariantType	= "33";

DevIOParameterDescription DevIOIEModbusInterface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeHandle,					"-HANDLE" },
	{ ParamIeNumber,					"-NUMBER" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },

	// Paramètres de l'interface équipement
	{ ParamIeModbusDll,					"-DLL",				"TCPIP" },
	{ ParamIeHasFTP,					"-HASFTP",			DevIOParameterDescription::NoValue },
	{ ParamIeUseAddress,				"-USEADR",			DevIOParameterDescription::NoValue },
	{ ParamIECallback,					"-CB",				DevIOParameterDescription::NoValue },
	{ ParamIESingle,					"-1",				DevIOParameterDescription::NoValue },
	{ ParamIEFtpForbidReuse,			"-FFR",				DevIOParameterDescription::NoValue },
	{ ParamIEFtpUseFreshAlways,			"-FUFA",			DevIOParameterDescription::NoValue },
	{ ParamIEFtpUseFreshOnFirst,		"-FUFF",			DevIOParameterDescription::NoValue },
	{ ParamIEFtpMaxConnects,			"-FMC",				DEVIO_PARAMETER_NUMBER( -1 ) },

	// Paramètres des équipements
	{ ParamEquipmentModbusAddress,		"-MOD",				DEVIO_PARAMETER_NUMBER( 255 ) },
	{ ParamEquipmentFTPNetwork,			"-NET" },
	{ ParamEquipmentFTPAddress,			"-ADDR" },

	{ ParamEquipmentBaseOne,			"-ONE",				DevIOParameterDescription::NoValue },
	{ ParamEquipmentNoDisconnectOnError,"-NDE",				DevIOParameterDescription::NoValue },

	// Paramètres des historiques
	{ ParamHistoAlarms,					DEVIO_PARAMETER_ALARMS, DevIOParameterDescription::NoValue },
	{ ParamHistoDoPostDele,				"-DEL",				DevIOParameterDescription::NoValue },
	{ ParamHistoSeparator,				"-SEP",				"," },
	{ ParamHistoDecimal,				"-DEC",				"." },
	{ ParamHistoHasHeader,				"-HEAD",			DevIOParameterDescription::NoValue },
	{ ParamHistoRenameTo,				"-RNT" },

	// Dernier paramètre
	{ ParamLast }
};

PCSTR DevIOIEModbusInterface::m_modbusDllPrefix = "DevIOIEDLLModbus";

DevIOIEModbusInterface * DevIOIEModbusInterface::pModbusInterface = 0;

DevIOIEModbusInterface::DevIOIEModbusInterface()
: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
, m_hasFTP( false )
, m_doCallback( false )
, m_multi( true )
, m_ftpForbidReuse( false )
, m_ftpUseFreshAlways( false )
, m_ftpUseFreshOnFirst( false )
, m_ftpMaxConnects( -1 )
{
}

VOID DevIOIEModbusInterface::main(INT argc, CHAR *argv[])
{
	pModbusInterface = this;

	e_DEVIO_Status usErreur = DEVIO_BAD_PARAMETERS; // par défaut : simul pas d'arguments

	DevIOScreenSet(TRUE); // à l'init on force l'affichage

	if ( !setupBinPath() ) return;

	if (parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) &&
		parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) &&
		parameters[ParamIeHandle].in(argc, argv).getValue(m_hHandle) &&
		parameters[ParamIeNumber].in(argc, argv).getValue(m_usNumber) )
	{
		// Il faut s'enregistre dans DEVIO.
		usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)m_szInternalName.c_str(), (PUCHAR)m_szServerName.c_str() );
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
	}

	m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();

	DevIOScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2007 MODBUS %s",
					m_szVersion );
	DevIOScreenMsg( DEVIO_SCR_RED, "\n <%s> - H(%lu) Server DevIO Connection %s \n",
					m_szInternalName.c_str(),
					m_hHandle,
					DevIOStatus2Text(usErreur) );

	if ( usErreur )
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(5000);
		return;
	}

	DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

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
					m_connectedEquipments.pushConnectDisconnectEvent(request);
					break;

				case DEVIO_RID_READ:
				case DEVIO_RID_WRITE:
					// lecture/écriture de données
					m_connectedEquipments.pushReadWriteDataEvent(request);
					break;

				case DEVIO_RID_HISTORICAL:
					// lecture d'historique
					m_connectedEquipments.pushHistoricalEvent(request);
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

	m_connectedEquipments.stopEventProcessing();

	if (m_ftpTransfer.get() != 0)
		m_ftpTransfer->stopFtpTransferProcessing();
	m_ftpTransfer.reset();

	// Acquitter l'événement d'arrêt
	stopRequest.clear();

	// on se désenregistre de DEVIO.
	DevIOClose();
}

BOOL DevIOIEModbusInterface::setupBinPath()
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
		return FALSE;
	}

	DWORD size = 0;
	rc = RegQueryValueEx( hKey, "PATH_BIN", 0, 0, 0, &size );

	if ( rc != ERROR_SUCCESS && rc != ERROR_MORE_DATA )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		return FALSE;
	}

	char *buffer = new char[ size ];

	rc = RegQueryValueEx(   hKey,
							"PATH_BIN",
							0,
							0,
							reinterpret_cast<BYTE *>( buffer ),
							&size );

	if ( (rc != ERROR_SUCCESS) || (size < 1) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		return FALSE;
	}

	m_binPath = std::string(buffer, size - 1);

	if ( !m_binPath.empty() && *m_binPath.rbegin() != '\\' )
	{
		m_binPath += '\\';
	}

	delete [] buffer;

	RegCloseKey(hKey);

	return TRUE;
}

VOID DevIOIEModbusInterface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	// mémoriser le chemin pour les affichages des "descriptions" en mode trace
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen); // à l'init on force l'affichage

	m_bScreen = setupRequest->sEquipmentInterface.bScreen;

	m_bUseAddress = parameters[ParamIeUseAddress]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_dataBasePath = setupRequest->pszDataBase;

	m_connectedEquipments.startEventProcessing();

	// normalement, dans les arguments, on doit trouver -DLL <xxxx> avec xxxx précisant la couche
	// liaison (Modbus maître RTU, Modbus TCPIP Client) inférieure
	// par défaut c'est le maître Modbus RTU
	parameters[ParamIeModbusDll]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_modbusDll );

	std::string modbusDllFullName = m_modbusDllPrefix + m_modbusDll + ".dll";

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n MODBUS layer     :  <%s> ", modbusDllFullName.c_str());
	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Use address      :  <%s> ", (m_bUseAddress ? "Yes" : "No"));

typedef BOOL (*CheckFileSecurity) ( PSZ pszSourceFile );
CheckFileSecurity checkFileSecurity;

	checkFileSecurity = (CheckFileSecurity)GetProcAddress( GetModuleHandle( "devioapi.dll" ), "DevIOCheckFileSecurity" );

	std::string dll = m_binPath + modbusDllFullName;

	if (!checkFileSecurity((PSZ)dll.c_str()))
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n: Modbus layer <%s> not signed or invalid certificate !! ", dll.c_str() );
		return;
	}

	// on charge dynamiquement la dll liaison réseau
	m_modbusDllHandle = LoadLibrary( modbusDllFullName.c_str() );
	if ( m_modbusDllHandle == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n: Modbus layer not found !! " );
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_ERROR_LOAD;
		return;
	}

	// rechercher les points d'entrées sur les fonction d'init, d'émission...
	m_modbusDllFctInit = (CALLBACKDEVIOIEDLLINIT)GetProcAddress(m_modbusDllHandle,
																"DevIOIEDLLInitialisation");
	if ( m_modbusDllFctInit == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer: DevIOIEDLLInitialisation not found !! " );
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_ERROR_LOAD;
		return;
	}

	m_modbusDllFctCnxDcnx = (CALLBACKDEVIOIEDLLCNX)GetProcAddress(	m_modbusDllHandle,
																	"DevIOIEDLLEquipmentConnectionDeconnexion");
	if ( m_modbusDllFctCnxDcnx == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer: DevIOIEDLLEquipmentConnectionDeconnexion not found !! " );
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_ERROR_LOAD;
		return;
	}

	m_modbusDllFctSend = (CALLBACKDEVIOIEDLLSEND)GetProcAddress(m_modbusDllHandle,
																"DevIOIEDLLSend");
	if ( m_modbusDllFctSend == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer: DevIOIEDLLSend not found !! " );
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_ERROR_LOAD;
		return;
	}

	m_modbusDllFctIoCtrl = (CALLBACKDEVIOIEDLLIOCTRL)GetProcAddress(m_modbusDllHandle,
																	"DevIOIEDLLIoCtrl");
	if ( m_modbusDllFctIoCtrl == NULL )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, ": Modbus layer: DevIOIEDLLIoCtrl not found !! " );
		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_ERROR_LOAD;
		return;
	}

	// on initialise la couche MODBUS inférieure
	DEVIOIEDLLINIT sDllLayerInit;
	memset( &sDllLayerInit, 0, sizeof(sDllLayerInit) );

	m_szServerName.copy( (PSZ) sDllLayerInit.aucServerName, DEVIO_LEN_OBJECT_NAME );
	m_szInternalName.copy( (PSZ) sDllLayerInit.aucInternalName, DEVIO_LEN_OBJECT_NAME );
	sDllLayerInit.psInitialisation = setupRequest.data();
	sDllLayerInit.CallBackReceive = modbusDllCallBackReceive;
	sDllLayerInit.bModbusProcessUnsollicitedData = TRUE;

	setupRequest->sHeader.sStatus.usEquipmentInterface = m_modbusDllFctInit(&sDllLayerInit);


	m_doCallback = parameters[ ParamIECallback ]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_multi = !parameters[ ParamIESingle ]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_ftpForbidReuse = parameters[ ParamIEFtpForbidReuse ]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_ftpUseFreshAlways = parameters[ ParamIEFtpUseFreshAlways ]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_ftpUseFreshOnFirst = parameters[ ParamIEFtpUseFreshOnFirst ]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_baseOne = parameters[ ParamEquipmentBaseOne ]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.isSet();
	m_noDisconnectOnError = parameters[ ParamEquipmentNoDisconnectOnError ]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	parameters[ ParamIEFtpMaxConnects ]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.getValue( m_ftpMaxConnects );


	m_hasFTP = parameters[ParamIeHasFTP]
		.in( (PCSTR)setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	if (m_hasFTP)
	{
		CURLcode err = curl_global_init(CURL_GLOBAL_ALL);
		if (CURLE_OK != err)
		{
			m_hasFTP = false;
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Unable to initialize the FTP layer !!" );
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\n the FTP layer initialized" );

			m_ftpTransfer.reset( new DevIOIEModbusFtpTransfer() );
			m_ftpTransfer->startFtpTransferProcessing();
		}
	}
}

USHORT DevIOIEModbusInterface::modbusDllCallBackReceive(PDEVIOIEDLLSENDRECEIVE psReceive)
{
	switch ( psReceive->sStatus.usChannel )
	{
		case DEVIO_OK:
		case DEVIO_DISCONNECTION:
		case DEVIO_INCOMING_CALL:
			DevIOIEModbusInterface::global().m_connectedEquipments.pushModbusEvent(psReceive);
			break;
	}

	return DEVIO_OK;
}

VOID DevIOIEModbusInterface::pushFtpTransferEnded(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, CURLcode result) volatile
{
	m_connectedEquipments.pushFtpTransferEnded(historicalRequest, result);
}
