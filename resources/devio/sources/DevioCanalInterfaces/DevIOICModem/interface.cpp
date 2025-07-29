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
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "interface.h"
#include "EventInitInterface.h"
#include "EventIncomingCallDestination.h"
#include "EventConnection.h"
#include "EventExtendedSession.h"
#include "EventDisconnection.h"
#include "EventSend.h"
#include "DevIOKitFormat.h"
#include "ServError.h"
#include "ServRegistry.h"
#include <iostream>

namespace DevIO { namespace ICModem {


class InitError : public ServNT::ErrorMessage<InitError> {};


// class Interface

PCSTR Interface::m_szVersion = "ICModem - V2.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeHandle,					"-HANDLE" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeAnalyserInAscii,			"-ASCII",			DevIOParameterDescription::NoValue },
	{ ParamIeAnalyserMode,				"-D",				DEVIO_ANALYSER_TXRX },
	{ ParamIeRefreshUserInterface,		"-RUI",				DEVIO_PARAMETER_NUMBER( 1000 ) },
	{ ParamIeIncomingMode,				"-IN_DEVIO",		DEVIO_PARAMETER_NUMBER( 0 ) },

	// Paramètres privés du canal
	{ ParamChCallAddressPrefix,			"-PREFIXE" },
	{ ParamChNoModemDetection,			"-NMD",				DevIOParameterDescription::NoValue },
	{ ParamChDontUseDtrToHangUp,		"-DUD",				DevIOParameterDescription::NoValue },
	{ ParamChHangUpTryNumber,			"-HTN",				DEVIO_PARAMETER_NUMBER( 3 ) },
	{ ParamChComErrorTimeout,			"-CET",				DEVIO_PARAMETER_NUMBER( 10000 ) },
	{ ParamChModemResponseTimeout,		"-MRT",				DEVIO_PARAMETER_NUMBER( 5000 ) },
	{ ParamChFirstCheckSmsTimeout,		"-FST",				DEVIO_PARAMETER_NUMBER( 10000 ) },
	{ ParamChCheckModemTimeout,			"-CMT",				DEVIO_PARAMETER_NUMBER( 60000 ) },
	{ ParamChModemEscapeCommand,		"-MEC",				"+++" },
	{ ParamChModemEscapeGuardTimeout,	"-MET",				DEVIO_PARAMETER_NUMBER( 100 ) },
	{ ParamChModemInterRingTimeout,		"-MIT",				DEVIO_PARAMETER_NUMBER( 6000 ) },

	// Paramètres de la call address de l'équipement
	{ ParamEqCallAddress,				"-PSTN" },

	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_channel( 0 )
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		setupBinPath();

		unsigned short incomingMode;

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_serverName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_internalName) ||
			!parameters[ParamIeHandle].in(argc, argv).getValue(m_handle) ||
			!parameters[ParamIeAnalyserMode].in(argc, argv).getValue(m_analyserMode) ||
			!parameters[ParamIeRefreshUserInterface].in(argc, argv).getValue(m_refreshUserInterfaceTimeout) ||
			!parameters[ParamIeIncomingMode].in(argc, argv).getValue(incomingMode) )
		{
			throw InitError::create("Bad parameters");
		}

		switch ( incomingMode )
		{
			case IncomingModeIE:				m_incomingMode = IncomingModeIE; break;
			case IncomingModeDevioAndIE:		m_incomingMode = IncomingModeDevioAndIE; break;
			case IncomingModeDevio:				m_incomingMode = IncomingModeDevio; break;
			case IncomingModeDevioIfCallIdOrIE:	m_incomingMode = IncomingModeDevioIfCallIdOrIE; break;

			default:
				throw InitError::create("Bad %s parameter") % parameters[ParamIeIncomingMode].key;
		}

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();
		m_analyserInAscii = parameters[ParamIeAnalyserInAscii].in(argc, argv).isSet();

		if ( m_analyserMode == DEVIO_ANALYSER_TXRX )
		{
			if ( m_bLog ) m_analyserMode = DEVIO_ANALYSER_TXRX_LOG;
		}
		else if ( m_analyserMode == DEVIO_ANALYSER_TXRXSIG )
		{
			if ( m_bLog ) m_analyserMode = DEVIO_ANALYSER_TXRXSIG_LOG;
		}
		else if ( m_analyserMode == DEVIO_ANALYSER_TXRX_LOG )
		{
			m_bLog = true;
		}
		else if ( m_analyserMode == DEVIO_ANALYSER_TXRXSIG_LOG )
		{
			m_bLog = true;
		}
		else
		{
			throw InitError::create("Bad parameters");
		}

		DevIOInitializer devIOInitializer(m_internalName, m_serverName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> lastAcquittedRequest;

		// Démarrer les threads
		DevIOTimerInitializer timerInitializer( TRUE );
		ChannelInitializer channelInitializer( m_channel );
		OverlappedManagerStarter overlappedManagerStarter( overlappedManager );
		EventManagerStarter eventManagerStarter( eventManager );

		e_DEVIO_Status usErreur;

		do
		{
			// On se place à l'écoute de demandes issues du serveur DevIO
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
				m_internalName.c_str(), m_serverName.c_str(), usErreur, DEVIO_REQUEST_WAIT, false );

			if ( usErreur == DEVIO_OK )
			{
				switch ( request.rid() )
				{
					case DEVIO_RID_INIT_INTERFACE_CHANNEL:
						// Initialisation de l'interface canal
						initInterface( request );
						eventManager.pushEvent( new EventInitInterface( request ) );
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
						eventManager.pushEvent( new EventExtendedSession( request ) );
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
						// Arret de l'interface
						usErreur = DEVIO_WAIT_INIT; 
						lastAcquittedRequest = request; // Pour acquitter cette requête après l'arret des threads
						break;

					default :
						// la demande est inconnue : on signale l'erreur dans le statut
						request->sStatus.usChannelInterface = DEVIO_NOT_SUPPORTED;
						break;
				}
			}
		}
		while( (usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA) );
	}
	catch ( ServNT::Error & e )
	{
		std::cout << std::endl << " " << e << std::endl;
		Sleep(5000);
	}
}

void Interface::setAnalyserInCommandMode()
{
	if ( !m_analyserInAscii )
		DevIOAnalyserHexaAscii( DEVIO_ANALYSER_ASCII );

	DevIOAnalyserSetCommandMode();
}

void Interface::setAnalyserInDataMode()
{
	if ( !m_analyserInAscii )
		DevIOAnalyserHexaAscii( DEVIO_ANALYSER_HEXA );

	DevIOAnalyserSetDataMode();
}

VOID Interface::setupBinPath()
{
	m_binPath = ServNT::Registry::Key::HKLM
		.openSubKey("Software\\TECHNILOG\\DevIOParameters", KEY_QUERY_VALUE)
		.queryValueString("PATH_BIN");

	if ( !m_binPath.empty() && *m_binPath.rbegin() != '\\' )
	{
		m_binPath += '\\';
	}
}

VOID Interface::initInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest)
{
	m_dataBasePath = initInterfaceRequest->pszDataBase;

	PSZ logPath = DevIOSetGetLogPathFromDataBase( initInterfaceRequest->pszDataBase );
	DevIOAnalyserSetLogPath( logPath );

	if ( initInterfaceRequest->sChannel.bScreen )
	{
		DevIOAnalyserSet(
			const_cast<char*>( m_analyserMode.c_str() ),
			DevIO::kit::FormatedString("%s %s %s") % initInterfaceRequest->sChannel.aucAddress % m_internalName % m_szVersion
			);

		DevIOAnalyserHexaAscii( DEVIO_ANALYSER_ASCII );
		DevIOAnalyserSetCommandMode();
	}
	else if ( m_bLog )
	{
		DevIOAnalyserLogOpen( logPath, TRUE );
	}

	m_channel->traceState();
	m_channel->traceStatus();

	initInterfaceRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	initInterfaceRequest->sHeader.sStatus.usChannel = m_channel->status();
}


//-----------------------------------------------------------------------------
// class DevIOInitializer
//-----------------------------------------------------------------------------
Interface::DevIOInitializer::DevIOInitializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	if ( usErreur != DEVIO_OK )
	{
		throw InitError::create("Error while connecting to DevIO server.\n DevIOOpen(%s, %s) returned %s")
			% szInternalName % szServerName % DevIOStatus2Text(usErreur);
	}
}

Interface::DevIOInitializer::~DevIOInitializer()
{
	DevIOClose();
}


//-----------------------------------------------------------------------------
// class ChannelInitializer
//-----------------------------------------------------------------------------
Interface::ChannelInitializer::ChannelInitializer(Channel * & channel)
	: m_channel( channel )
{
	m_channel = new Channel;
	m_channel->init();
}

Interface::ChannelInitializer::~ChannelInitializer()
{
	delete m_channel;
	m_channel = 0;
}


} }
