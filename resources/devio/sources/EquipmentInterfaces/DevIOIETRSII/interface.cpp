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
   #pragma warning( disable : 4786 4275 4503 4251 26444)
#endif

#include <winsock2.h> // must be included before windows.h

#include "Interface.h"
#include "EventManager.h"
#include "EventChannel.h"
#include "EventConnect.h"
#include "EventReadWriteData.h"
#include "EventDiscovery.h"
#include "EventReadHistorical.h"
#include "EventReadWriteDayTime.h"
#include "EventReadWriteFile.h"
#include "EventIncomingCall.h"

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
//#include <boost/regex.hpp>

namespace DevIO { namespace TrsIIIE {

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
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue },
	{ ParamIeDiscoWithDesc,				"-DESC",			DevIOParameterDescription::NoValue },

	// Paramètres de l'interface équipement, ou des équipements

	// Paramètres de l'équipement
	{ ParamTypeEquip,					"-TEQUI"},
	{ ParamSepar,						"-SEPAR"},
	{ ParamFinTrame,					"-FINTRAME",		"ETX" },
	{ ParamCheckSum,					"-CHECKSUM",		DevIOParameterDescription::NoValue },
	{ ParamTime,						"-STIME",			DevIOParameterDescription::NoValue}, // Mettre a jour la date et l'heure de l'équipement lors de la connexion
	{ ParamConnect,						"-FASTC",			DevIOParameterDescription::NoValue}, // Connexion Rapide s'il y a pas d'appels entrants
	{ ParamDirection,					"-DIR",				DEVIO_PARAMETER_NUMBER( 0 )},
	{ ParamWit,							"-WIT",				DevIOParameterDescription::NoValue},// Decodage des adresses Witnet (Ancien)
	{ ParamAckJ,						"-ACKJ",			"D12345" },
	{ ParamMaxR,						"-MAXR",			DEVIO_PARAMETER_NUMBER(1000) },
	{ ParamMaxT,						"-MAXT",			DEVIO_PARAMETER_NUMBER(1000) },
	{ ParamAlarmHistoryBool,			"-AHB",				DevIOParameterDescription::NoValue},// Alarme _AH de type BOOL
	{ ParamIeCallback,					"-CB",				DevIOParameterDescription::NoValue},// rappeler en appel entrant (à la Sofrel)
	{ ParamEqNbrTraces,					"-NBTR",			DEVIO_PARAMETER_NUMBER(0)},// nombre de traces (0 = valeur "usine" en fonction du type d'eq)
	{ ParamIeEqKeepAlivePeriod,			"-KAP",				DEVIO_PARAMETER_NUMBER(5) },
	{ ParamIeEqKeepAliveMax,			"-KAM",				DEVIO_PARAMETER_NUMBER(12) },
	{ ParamIeSimulConnect,			"-SC",				DevIOParameterDescription::NoValue },
	// Adresses des données

	// Paramètres des données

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
	, m_stopChannelProcessing( false )
	, m_bWit(false)
	, m_bAlarmHistoryBool(false)
	, m_callback(false)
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

		if ( exe == "DevioIEWitNet.exe" )
		{
			m_bWit = true;
		}

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2024 %s %s" ) % ( m_bWit ? "WitNet" : "TRSII" ) % m_szVersion;

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError("Error: Bad parameters");
		}

		Initializer initializer(m_szInternalName, m_szServerName, m_bWit);

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();

		parameters[ ParamDirection ].in(argc, argv).getValue(m_directionNumber);
		//m_bWit= parameters[ ParamWit ].in(argc, argv).isSet();
		m_bAlarmHistoryBool = parameters[ ParamAlarmHistoryBool ].in(argc, argv).isSet();
		m_callback = parameters[ ParamIeCallback ].in(argc, argv).isSet();
		m_simulConnect = parameters[Interface::ParamIeSimulConnect].in(argc, argv).isSet();

		parameters[ParamAckJ].in(argc, argv).getValue(m_AckJ);

		// Démarrer les threads
		DevIOTimerInit(TRUE);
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
						eventManager.pushEvent( new EventReadWriteDayTime( request ) );						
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

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_dataBasePath = setupRequest->pszDataBase;

	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	m_Ihdc = parameters[ Interface::ParamIeIhdc ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_useDesc = parameters[ Interface::ParamIeDiscoWithDesc ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_bWit = m_bWit || parameters[ Interface::ParamWit ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	m_bAlarmHistoryBool = m_bAlarmHistoryBool || parameters[ Interface::ParamAlarmHistoryBool ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	parameters[Interface::ParamIeEqKeepAlivePeriod]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.getValue(m_keepAlivePeriod);

	parameters[Interface::ParamIeEqKeepAliveMax]
		.in((PCSTR)setupRequest->sEquipmentInterface.aucArguments)
		.getValue(m_keepAliveMax);


	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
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
			try 
			{
				switch ( channelData->sStatus.usChannel )
				{
				case DEVIO_OK:
				case DEVIO_DISCONNECTION:
					eventManager.pushEvent( new EventChannel(channelData) );
					break;
				case DEVIO_INCOMING_CALL:
					eventManager.pushEvent( new EventIncomingCall(channelData) );
					break;
				default:
					DevIOScreenMsg( DEVIO_SCR_BLACK,"\n sStatus.usChannel %u", channelData->sStatus.usChannel );
					break;
				}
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

//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName, bool bWit)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2014 %s %s" ) %( bWit ? "WitNet" : "TRSII" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

} }
