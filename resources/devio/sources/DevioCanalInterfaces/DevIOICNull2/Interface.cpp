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
#include "EventIncomingCall.h"
#include "EventIncomingCallDestination.h"
#include "DevIOKitTrace.h"
#include "DevIOKit.h"
#include "EventReceive.h"
#include "EventDeconnect.h"
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h> 
#include <conio.h>
#include <fstream>
#include <iostream>

#include <sys\types.h>
#include <sys\stat.h>

#include <vector>
#include <set>

#include <memory>
#include <boost/regex.hpp>

namespace DevIO { namespace ICNull2 {

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::m_szVersion = "V2.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER" },
	{ ParamIeName,						"-NAME" },
	{ ParamIeHandle,					"-HANDLE" },
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue },
	{ ParamIeAnalyserInAscii,			"-ASCII",			DevIOParameterDescription::NoValue },
	{ ParamIeSMS,						"-SMS",				DevIOParameterDescription::NoValue },
	{ ParamIeConnectDelayConstant,		"-CDC",				DEVIO_PARAMETER_NUMBER(0) },
	{ ParamIeConnectDelayRandom,		"-CDR",				DEVIO_PARAMETER_NUMBER(0) },
	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_timeToReceiveCaract(0)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) ||
			!parameters[ParamIeHandle].in(argc, argv).getValue(m_hHandle))
		{
			throw InitError("Error: Bad parameters");
		}
		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();
		m_analyserInAscii = parameters[ParamIeAnalyserInAscii].in(argc, argv).isSet();
		m_smsSimulation = parameters[ParamIeSMS].in(argc, argv).isSet();
		
		parameters[ParamIeConnectDelayConstant].in(argc, argv).getValue(m_fixedDelay);
		parameters[ParamIeConnectDelayRandom].in(argc, argv).getValue(m_variableDelay);



		Initializer initializer(m_szInternalName, m_szServerName);

		m_bLog = parameters[ParamIeLog].in(argc, argv).isSet();

		m_timer = std::auto_ptr<DevIOTimer>(new DevIOTimer);
		m_timer->setCallBack(this, &Interface::timerTimeout);

		// Démarrer les threads
		DevIOTimerInit(TRUE);
		
		eventManager.startEventProcessing();
		keyboardManager.startKeyboardProcessing();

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
						initInterface( request );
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
						//eventManager.pushEvent( new EventExtendSession( request ) );
						break;

					case DEVIO_RID_DISCONNECTION:
					// Déconnexion du canal
						eventManager.pushEvent( new EventDeconnect( request ) );
						break;

					case DEVIO_RID_SEND_WITH_NO_ACK:
						// Emission de données
						//request.dontSendAck();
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


		m_timer->stop();
		m_timer.release();
		// Arrêter les threads
		keyboardManager.stopKeyboardProcessing();
		eventManager.stopEventProcessing();
		sockets.clear();
		DevIOTimerUninit();
	}
	catch (const InitError &)
	{
		// en erreur de lancement !!
		Beep(1000,1000);
		Sleep(20000);
	}
}

void Interface::initInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest)
{
	std::string parameterTime = PRAM_TIME;
	PSZ logPath = DevIOSetGetLogPathFromDataBase( initInterfaceRequest->pszDataBase );
	DevIOAnalyserSetLogPath(logPath );
	m_logPath = std::string(initInterfaceRequest->pszDataBase);

	if ( initInterfaceRequest->sChannel.bScreen )
	{
		DevIOAnalyserSet(
			m_bLog ? DEVIO_ANALYSER_TXRX_LOG : DEVIO_ANALYSER_TXRX,
			DevIO::kit::FormatedString("%s %s %s") % initInterfaceRequest->sChannel.aucAddress % m_szInternalName % m_szVersion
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
	std::string aucParameters( reinterpret_cast<char*>(m_defaultChannelParameters.aucParameters));

	if( aucParameters.find(parameterTime) != std::string::npos )
	{
		aucParameters = aucParameters.substr( aucParameters.find(parameterTime) );
		aucParameters = aucParameters.substr ( parameterTime.size()+1 );

		while( aucParameters.find("-") != std::string::npos )
		{
			aucParameters= aucParameters.substr(0, aucParameters.find("-"));
		}

		if( aucParameters.find_first_not_of("0123456789") != std::string::npos )
		{
			m_timeToReceiveCaract = 0;
		}
		else
		{
			m_timeToReceiveCaract = atoi(aucParameters.c_str());
		}
	}

	initInterfaceRequest->sHeader.sStatus.usBoard = DEVIO_OK;
	initInterfaceRequest->sHeader.sStatus.usChannel = DEVIO_OK;
	initInterfaceRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
}


//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2014 IC Socket %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

//***********************************************************
void Interface::timerTimeout(const DevIOTimerEvent & event)
{
	this->eventManager.pushEvent( new EventReceive(Interface::global().getRequest(), 5 ) );
}

void Interface::startTimer(unsigned long delay)
{
	DevIOAnalyserMsg( DevIO::kit::FormatedString( " WAIT: %i secondes") % (delay/1000));
	m_timer->start(delay);
}

void Interface::stopTimer()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Stop Timer s in INTERFACE");
	m_timer->stop();
}

std::string Interface::getTrameToReceive(std::string &trameSent)
{
	bool bTrouve(false);
	std::string path;
	path = Interface::global().dataBasePath();
	path += "\\mySimulation.txt";
	std::ifstream importFile( path.c_str() );
	std::ostringstream oss;
	oss << "SEND:" << trameSent;
	while ( importFile.good() )
	{
		std::string line;
		std::getline(importFile, line);

		if (!importFile.good())
			return "";
		else if( strstr(line.c_str(), oss.str().c_str()) )
		{
			bTrouve = true;
		}
		else if( strstr(line.c_str(), "RECEIVE:") && bTrouve )
		{
			bTrouve = false;
			importFile.close();
			return (line.substr(line.find_first_of(":")+1));
		}
	}
	importFile.close();
	return "";
}


} }
