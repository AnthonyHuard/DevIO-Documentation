//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 4800)
#endif

#include <winsock2.h> // must be included before windows.h
#include "Interface.h"
#include "EventConnect.h"
#include "EventReadWriteData.h"
#include "EventReadWriteFile.h"

#include "EventRpc.h"

#include "RpcHost.h"
#include <DevIOKitTrace.h>
#include <DevIoKitValue.h>
#include <DevIOKitScrambleText.h>
#include <ServRegistry.h>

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

namespace DevIO { namespace Sincom {

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },

	// Paramètres de l'interface équipement
	{ ParamIeConnectTO,					"-CTO" },

	// Paramètres de l'interface équipement, ou des équipements
	{ ParamIeEqHostName,				"-HOST" },
	{ ParamIePort,						"-PORT",			DEVIO_PARAMETER_NUMBER(3010) },
	{ ParamIeFtpMaxConnects,			"-FMC",				DEVIO_PARAMETER_NUMBER(-1) },
	{ ParamIeSSKPubKey,					"-PUBK",			""},
	{ ParamIeSSKPrvKey,					"-PRVK",			""},
	{ ParamIeEqPutDirectory,			"-PD",				"" },
	{ ParamIeEqGetDirectory,			"-GD",				"" },

	// Paramètres de l'équipement
	{ ParamEqVersion,					"-VERSION",			DEVIO_PARAMETER_NUMBER(3) },
	{ ParamEqRequestPendingAlarms,		"-RPA",				DevIOParameterDescription::NoValue },
	{ ParamEqFailoverHost,				"-FOH",				"" },
	{ ParamEqPathAlarms,				"-ALRM",			"" },

	// Adresses des données

	// Paramètres des données
	{ ParamBlocMode,					"-M" },
	{ ParamBlocHost,					"-H" },
	{ ParamDataDescription,				"-D" },

	// Adresses des données historiques

	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_connectTimeout( 0UL )
	, m_hostInAddress( false )
	, m_mainServer( true )
	, m_ftpActif ( false )
	, m_ftpMaxConnects (-1)
	, m_ftpOk(false)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
	
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2017 SINCOM %s" ) % m_szVersion;

		setupBinPath();

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		parameters[ ParamIeEqPutDirectory ].in( argc, argv ).getValue( m_putDirectory );
		parameters[ ParamIeEqGetDirectory ].in( argc, argv ).getValue( m_getDirectory );
		parameters[ ParamIeSSKPubKey ].in( argc, argv ).getValue( m_PubKey );
		parameters[ ParamIeSSKPrvKey ].in( argc, argv ).getValue( m_PrvKey );
		parameters[ ParamIeFtpMaxConnects].in( argc, argv ).getValue( m_ftpMaxConnects );
	

		Initializer initializer(m_szInternalName, m_szServerName);

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();

		DevIO::kit::ConstValue::arrayDelimiters("", ",", "");

		// Démarrer les threads
		DevIOTimerInit(FALSE); // Pb de deadlock entre les timers et modbus ip sinon
		eventManager.startEventProcessing();

		if(m_putDirectory.find("ftp")<= 1)
			initFtp();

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
						break;

					case DEVIO_RID_FILE:
						// lecture/écriture de fichier
						eventManager.pushEvent( new EventReadWriteFile( request ) );//CopyFile
						break;

					case DEVIO_RID_DISCOVERY:
						// auto-découverte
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

		equipments.clear();

		DevIOTimerUninit();

		RpcHost::host.uninitialize();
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
		throw InitError::create("Error: Can't open HKLM\\Software\\TECHNILOG\\DevIOParameters");
	}

	DWORD size = 0;
	rc = RegQueryValueEx( hKey, "PATH_BIN", 0, 0, 0, &size );

	if ( rc != ERROR_SUCCESS && rc != ERROR_MORE_DATA )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
		RegCloseKey(hKey);
		throw InitError::create("Error: Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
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
		throw InitError::create("Error: Can't query value HKLM\\Software\\TECHNILOG\\DevIOParameters\\PATH_BIN");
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

	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	DevIOParameter connectTimeoutParam = parameters[ Interface::ParamIeConnectTO ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments );
	if ( connectTimeoutParam.isSet() )
		connectTimeoutParam.getValue( m_connectTimeout );

	DevIOParameter nameParam;
	if ((nameParam = parameters[ ParamIeEqHostName ].in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )).isSet())
		nameParam.getValue( m_hostName );

	parameters[ ParamIePort ].in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments ).getValue( m_hostPort );
	m_mainServer = ( setupRequest->cRedundancy == 'C' );
	if (m_mainServer)
	{
		ServNT::Registry::Key devioParameters = ServNT::Registry::Key::HKLM.openSubKey( "SOFTWARE\\TECHNILOG\\DEVIOParameters" );
		ServNT::Registry::Key devioParametersServer = devioParameters.openSubKey( m_szServerName );
		try
		{
			m_mainServer = !devioParametersServer.queryValueDWORD( "SincomUseFailoverHost" );
		}
		catch ( ServNT::Registry::ErrorSystem & /* e */ )
		{
			// Rien si la clé n'existe pas ou si elle n'est pas du bon type
			//DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, e.why().c_str());
		}
	}

	if (m_hostName.empty())
	{
		char buffer[ 256 ];
		if ( gethostname( buffer, sizeof(buffer) ) != 0 )
		{
			int error = WSAGetLastError();
			throw RpcHost::RpcError::create( DevIO::kit::FormatedString("Erreur: gethostname()=%s") % error );
		}

		m_hostName = buffer;
	}

	try {
		RpcHost::host.initialize();
	}
	catch (ServNT::Error &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing setup request\n %s")
			% e;

		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_NO_OK;
		return;
	}

		setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
}

USHORT Interface::initFtp()
{	
	if (!m_ftpActif)
	{
		CURLcode err = curl_global_init(CURL_GLOBAL_ALL);
		if (CURLE_OK != err)
		{
			m_ftpOk = false;
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Unable to initialize the FTP layer !!" );
			return DEVIO_NO_OK;
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\n FTP layer initialized" );
			m_ftpTransfer.reset( new SincomFtpTransfer() );
			m_ftpTransfer->startFtpTransferProcessing();
			m_ftpActif = true;
			m_ftpOk = true;
		}
	}
	return DEVIO_OK;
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
			eventManager.pushEvent( new EventConnect(connectRequest));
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


//---------------------------------------------------------------------------------------------------------------------
//												class Initializer
//---------------------------------------------------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	WORD wVersionVoulue = MAKEWORD( 2, 2 );

	WSADATA	data;
	WSAStartup( wVersionVoulue, &data );

	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2014 SINCOM %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);
		
	if ( usErreur != DEVIO_OK ) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

VOID Interface::pushFtpTransferEnded(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest, CURLcode result) volatile
{
	EquipmentId equipmentId(
		fileRequest->aucEquipmentAddress,
		fileRequest->aucEquipmentCallAddress );

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	DevIOScreenMsg(DEVIO_SCR_YELLOW, "\n  transferEnded result <%d> \n", result);
	eventManager.pushEvent(new EventRpc(equipment->hostname(), (PSZ)fileRequest->aucEquipmentAddress, equipment->nextOrderNumber(), result != 0));
}

} }
