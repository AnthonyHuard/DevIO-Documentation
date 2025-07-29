//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include <winsock2.h> // must be included before windows.h
#include "Interface.h"
#include "EventIncomingCallDestination.h"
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

namespace DevIO { namespace ICSocket {

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::m_szVersion = "V3.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIcServer,					"-SERVER"	},
	{ ParamIcName,						"-NAME"		},
	{ ParamIcHandle,					"-HANDLE"	},
	{ ParamIcLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIcAnalyserInAscii,			"-ASCII",			DevIOParameterDescription::NoValue },
	{ ParamIcIncomingMode,				"-IN_DEVIO",		DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamIcMaxSockets,				"-NBCNX",			DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamIcKeepAliveTime,				"-KAT",				DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamIcKeepAliveInterval,			"-KAI",				DEVIO_PARAMETER_NUMBER( 0 ) },
	{ ParamIcQuiet,						"-Q",				DevIOParameterDescription::NoValue },
	{ ParamIcReallyQuiet,				"-QQ",				DevIOParameterDescription::NoValue },
	{ ParamIcResolve,					"-R",				DevIOParameterDescription::NoValue },
	{ ParamIcResolveLong,				"-RD",				DevIOParameterDescription::NoValue },
	{ ParamIcCert,						"-CERT"		},		// Nom de certificat de sécurité
	{ ParamIcMode,						"-MODE"		},
	{ ParamIcNoCRL,						"-NOCRL",			DevIOParameterDescription::NoValue },
	{ ParamIcDynamicCRL,				"-DCRL",			DevIOParameterDescription::NoValue },
	{ ParamIcLocalMachine,				"-LM",				DevIOParameterDescription::NoValue },
	{ ParamIcManualCredValidation,		"-MCV",				DevIOParameterDescription::NoValue },
	{ ParamIcNoOverlap,					"-NOV",				DevIOParameterDescription::NoValue },
	{ ParamIcNoIOCPLog,					"-NOL",				DevIOParameterDescription::NoValue },
	{ ParamIcAcceptNum,					"-NBA",				DEVIO_PARAMETER_NUMBER( 1 ) },
	{ ParamIcWorkerThreads,				"-WT",				DEVIO_PARAMETER_NUMBER( -1 ) },
	{ ParamIcIgnoredCallers,			"-IGN"				},
	{ ParamIcMirrorIgnoredCallers,		"-MIR",				DevIOParameterDescription::NoValue },

	// Paramètres de destination d'appel entrant (sockets en écoute )
	{ ParamIcdTcp,						"-TCP" },
	{ ParamIcdUdp,						"-UDP" },
	{ ParamIcdTls,						"-TLS" },

	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_pSocketManager(NULL)
	, m_ignoredCallerAddress(0)
	, m_ignoredCallerMask(0)
	, m_mirror(false)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		unsigned short incomingMode;

		if (!parameters[ParamIcServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIcName].in(argc, argv).getValue(m_szInternalName) ||
			!parameters[ParamIcHandle].in(argc, argv).getValue(m_hHandle) ||
			!parameters[ParamIcIncomingMode].in(argc, argv).getValue(incomingMode) )
		{
			throw InitError("Error: Bad parameters");
		}

		switch ( incomingMode )
		{
			case IncomingModeIE:				m_incomingMode = IncomingModeIE; break;
			case IncomingModeDevioAndIE:		m_incomingMode = IncomingModeDevioAndIE; break;
			case IncomingModeDevio:				m_incomingMode = IncomingModeDevio; break;
			case IncomingModeDevioIfCallIdOrIE:	m_incomingMode = IncomingModeDevioIfCallIdOrIE; break;

			default:
				throw InitError("Error: Bad %s parameter") % parameters[ParamIcIncomingMode].key;
		}

		m_analyserInAscii = parameters[ParamIcAnalyserInAscii].in(argc, argv).isSet();
		parameters[ParamIcCert].in(argc, argv).getValue(m_certChaine);
		parameters[ParamIcMode].in(argc, argv).getValue(m_mode);
		parameters[ParamIcMaxSockets].in(argc, argv).getValue(m_maxSockets);
		parameters[ParamIcKeepAliveTime].in(argc, argv).getValue(m_keepaliveTime);
		parameters[ParamIcKeepAliveInterval].in(argc, argv).getValue(m_keepaliveInterval);
		parameters[ParamIcAcceptNum].in(argc, argv).getValue(m_acceptNumber);
		if (m_acceptNumber == 0)
			m_acceptNumber = 1;
		parameters[ParamIcWorkerThreads].in(argc, argv).getValue(m_nbWorkerThreads);
		if (m_nbWorkerThreads == 0)
			m_nbWorkerThreads = -1;
		std::string ignored;
		parameters[ParamIcIgnoredCallers].in(argc, argv).getValue(ignored);
		ignoredCallers(ignored);

		Initializer initializer(m_szInternalName, m_szServerName);

		m_bLog = parameters[ParamIcLog].in(argc, argv).isSet();
		m_reallyQuiet = parameters[ParamIcReallyQuiet].in(argc, argv).isSet();
		m_quiet = m_reallyQuiet || parameters[ParamIcQuiet].in(argc, argv).isSet();
		m_resolve = parameters[ParamIcResolve].in(argc, argv).isSet();
		m_resolveLong = parameters[ParamIcResolveLong].in(argc, argv).isSet();
		m_noCRL = parameters[ParamIcNoCRL].in(argc, argv).isSet();
		m_localMachine = parameters[ParamIcLocalMachine].in(argc, argv).isSet();
		m_dynamicCRL = parameters[ParamIcDynamicCRL].in(argc, argv).isSet();
		m_manualCV = parameters[ParamIcManualCredValidation].in(argc, argv).isSet();
		m_noOverlap = parameters[ParamIcNoOverlap].in(argc, argv).isSet();
		m_noIOCPLog = parameters[ParamIcNoIOCPLog].in(argc, argv).isSet();
		m_mirror = parameters[ParamIcMirrorIgnoredCallers].in(argc, argv).isSet();

		// Démarrer les threads
		DevIOTimerInit(TRUE);

		std::auto_ptr<SocketManager> pSocketManager(NULL);
		eventManager.startEventProcessing();
		dnsManager.startEventProcessing();


		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		e_DEVIO_Status usErreur;

		do
		{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_szInternalName.c_str(), m_szServerName.c_str(), usErreur, DEVIO_REQUEST_WAIT, false );

			if ( usErreur == DEVIO_OK )
			{
				// on traite la demande.
				switch ( request.rid() )
				{
					case DEVIO_RID_INIT_INTERFACE_CHANNEL:
						// Initialisation de l'interface canal
						initInterface( request, pSocketManager);
						break;

					case DEVIO_RID_INCOMING_CALL_DESTINATION:
						// Initialisation de la table des appels entrants
						eventManager.pushEvent( new EventIncomingCallDestination( request ) );
						break;

					case DEVIO_RID_CONNECTION:
						// Connexion du canal
						eventManager.pushEvent( new EventConnection( request ) );
						break;
					
					case DEVIO_RID_EXTENDED_CONNECTION:
						request.dontSendAck();
						eventManager.pushEvent( new EventExtendSession( request ) );
						break;

					case DEVIO_RID_DISCONNECTION:
						// Déconnexion du canal
						eventManager.pushEvent( new EventDisconnection( request ) );
						break;

					case DEVIO_RID_SEND_WITH_NO_ACK:
						// Emission de données
						request.dontSendAck();
						eventManager.pushEvent( new EventSend( request ) );
						break;

					case DEVIO_RID_SEND_WITH_ACK:
						// Emission de données
						eventManager.pushEvent( new EventSend( request ) );
						break;

					case DEVIO_RID_STOP :
						// arret de l'interface
						usErreur = DEVIO_WAIT_INIT; 
						stopRequest = request;
						break;

					default :
						// la demande est inconnue : on signale l'erreur dans le statut
						request->sStatus.usChannelInterface = DEVIO_NOT_SUPPORTED;
						break;
				}
			}
		}
		while( (usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA) );

		// Arrêter les threads
		dnsManager.stopEventProcessing();
		eventManager.stopEventProcessing();

		m_pSocketManager->stop();
		sockets.clear();

		DevIOTimerUninit();

		DevIOAnalyserMsg( "Interface stopped" );
	}
	catch (const InitError &)
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(5000);
	}
}

void Interface::ignoredCallers(std::string const& opt)
{
	m_ignoredCallerMask = (UINT32)-1;
	std::string mask, address;
	std::string::size_type p = opt.find('/');
	if (p == std::string::npos)
	{
		address = opt;
	}
	else
	{
		// Adresse et mask en format réseau (Big endian)
		mask = opt.substr(p + 1);
		UINT32 m = atoi(mask.c_str());
		char buffer[10];
		if (mask != std::string(_itoa(m, buffer, 10)))
			return;
		if (m > 32) m = 32;
		m_ignoredCallerMask = m_ignoredCallerMask << (32 - m);

		address = opt.substr(0, p);
	}

	m_ignoredCallerMask = htonl(m_ignoredCallerMask);
	m_ignoredCallerAddress = inet_addr(address.c_str()) & m_ignoredCallerMask;
}

void Interface::initInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest, std::auto_ptr<SocketManager> &pSocketManager)
{
	PSZ logPath = DevIOSetGetLogPathFromDataBase( initInterfaceRequest->pszDataBase );
	DevIOAnalyserSetLogPath( logPath );

	if ( initInterfaceRequest->sChannel.bScreen )
	{
		DevIOAnalyserSet(
			m_bLog ? DEVIO_ANALYSER_TXRX_LOG : DEVIO_ANALYSER_TXRX,
			(PSZ)(boost::format("%s %s %s") % initInterfaceRequest->sChannel.aucAddress % m_szInternalName % m_szVersion).str().c_str()
			);

		if (m_analyserInAscii)
			DevIOAnalyserHexaAscii( DEVIO_ANALYSER_ASCII );
		else
			DevIOAnalyserHexaAscii( DEVIO_ANALYSER_HEXA );
		DevIOAnalyserSetDataMode();
		DevIOAnalyserSetup(initInterfaceRequest->sChannelParameters);
	}
	else if ( m_bLog )
	{
		DevIOAnalyserLogOpen( logPath, TRUE );
	}

	m_channelInterface = initInterfaceRequest->sChannelInterface;
	m_channel = initInterfaceRequest->sChannel;
	m_defaultChannelParameters = initInterfaceRequest->sChannelParameters;

	WORD wVersionVoulue = MAKEWORD( 2, 2 );

	WSADATA	data;
	int erreur = WSAStartup( wVersionVoulue, &data );

	initInterfaceRequest->sHeader.sStatus.usBoard = DEVIO_OK;
	if (erreur)
	{
		erreur = WSAGetLastError();
		DevIOAnalyserMsg( "TCP/IP initialisation error %d", erreur );

		initInterfaceRequest->sHeader.sStatus.usChannel = DEVIO_SYSTEM_ERROR;
		initInterfaceRequest->sHeader.sStatus.usChannelInterface = DEVIO_SYSTEM_ERROR;
	}
	else
	{
		std::auto_ptr<SocketManager> pTemp(new SocketManager());
		pSocketManager =  pTemp;
		m_pSocketManager = pSocketManager.get();
		m_pSocketManager->start();
		initInterfaceRequest->sHeader.sStatus.usChannel = DEVIO_OK;
		initInterfaceRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	}
}


//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2018 IC Socket %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

} }
