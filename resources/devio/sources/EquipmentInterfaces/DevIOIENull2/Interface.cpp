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
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include <winsock2.h> // must be included before windows.h
#include "Interface.h"
#include "EventManager.h"
#include "EventChannel.h"
#include "EventConnect.h"
#include "EventReadWriteData.h"
#include "EventReadHistorical.h"
#include "DevIOKitTrace.h"
#include "Error.h"
#include "DevIOKitTrace.h"
#include <stdlib.H>
#include <stdio.H>
#include <string.H>
#include <io.h>
#include <time.h> 
#include <conio.h>
#include <boost/tokenizer.hpp>
#include <sys\types.h>
#include <sys\stat.h>
#include <vector>
#include <set>

#include <memory>
//#include <boost/regex.hpp>

namespace DevIO { namespace IENull {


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

	{ ParamIeSamplingPeriod,			"-SP"},  // periode d'échantillonage

	// -SF temps simulé pour lire <B> échantillons en <A> ms 
	{ ParamIeSpeedFactor1,				"-SF1"	, DEVIO_PARAMETER_NUMBER( 0 )},		//	:: <A>
	{ ParamIeSpeedFactor2,				"-SF2"	, DEVIO_PARAMETER_NUMBER( 0 )},		//	:: <B>
	{ ParamIeSpeedConnection,			"-SC"	, DEVIO_PARAMETER_NUMBER( 0 )},		//  :: Vitesse de la connexion
	{ ParamIeMaxSamples,				"-MS"	, DEVIO_PARAMETER_NUMBER( 1000 )},	// :: nombre max d'échantillons
	{ ParamIeIncomingCall,				"-INCAL", DevIOParameterDescription::NoValue},	// :: Simulation appels entrants
	{ ParamBlocUpdateRate,				"-UR"},	// :: Simulation OPC
	{ ParamIeOpcChangeProb,				"-OPB",   DEVIO_PARAMETER_NUMBER( 10 )},	//  :: Probabilité de changement
	{ ParamIeSendBlocs,					"-SB",	DevIOParameterDescription::NoValue},	//  :: Probabilité de changement
	{ ParamDtMinimum,					"-MIN", DEVIO_PARAMETER_NUMBER(0)},
	{ ParamDtMaximum,					"-MAX", DEVIO_PARAMETER_NUMBER(0)},
	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_connectTimeout( 0UL )
	, m_stopChannelProcessing( false )
	, m_samplingPeriod(10)
	, m_speedConnection(0)
	, m_speedFactor1(0)
	, m_speedFactor2(0)
	, m_maxSamples(1000)
	, m_timer(0)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2013 %s %s" ) % ( "NULL" ) % m_szVersion;

		if (!parameters[ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[ParamIeName].in(argc, argv).getValue(m_szInternalName) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError("Error: Bad parameters");
		}

		time(&m_startRecordTime);

		Initializer initializer(m_szInternalName, m_szServerName);

		m_bLog  = parameters[ParamIeLog].in(argc, argv).isSet();

		m_iCall = parameters[ParamIeIncomingCall].in(argc, argv).isSet();
		
		time (&m_timeStart); // Temps début
		// Démarrer les threads
		
		DevIOTimerInit(TRUE);

		m_timer = std::auto_ptr<DevIOTimer>(new DevIOTimer);
		m_timer->setCallBack(this, &Interface::timerTimeout);

		eventManager.startEventProcessing();
		m_channelProcessingThread.start(this, &Interface::channelProcessing);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		e_DEVIO_Status usErreur;

		parameters[ ParamIeSamplingPeriod ].in(argc, argv).getValue(m_samplingPeriod);
		parameters[ ParamIeSpeedConnection ].in(argc, argv).getValue(m_speedConnection);
		parameters[ ParamIeMaxSamples ].in(argc, argv).getValue(m_maxSamples);
		parameters[ ParamIeSpeedFactor1 ].in(argc, argv).getValue(m_speedFactor1);
		parameters[ ParamIeSpeedFactor2 ].in(argc, argv).getValue(m_speedFactor2);
		parameters[ ParamIeOpcChangeProb ].in(argc, argv).getValue(m_changeProbability);
		m_sendBlocs = parameters[ParamIeSendBlocs].in(argc, argv).isSet();
	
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


					case DEVIO_RID_HISTORICAL:
						// lecture d'historique
						eventManager.pushEvent( new EventReadHistorical( request ) );
						break;

					case DEVIO_RID_FILE:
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
		m_timer->stop();
		m_timer.release();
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

	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

	if(Interface::global().iCall()) // Parametre appels entrants
	{
		readFileIncomingCall();
		startTimer(10);
	}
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
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2010 %s" ) % m_szVersion;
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
	this->eventManager.pushEvent( new EventTimerInterface(event) );	
}

void Interface::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Waiting for Incoming Call %d ms in INTERFACE")
		% delay;

	m_timer->start(delay);
}

void Interface::stopTimer()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Stop Timer ms in INTERFACE");

	m_timer->stop();
}
//******************* Lecture fichier des Appels Entrants *************************
void Interface::readFileIncomingCall()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n READ file for Incoming Calls" );
	int count(1);bool quit;
	FILE  *file=NULL;
	std::string pathFile;
	char line[1000];
	std::string sep="\t";
	InfoIncomingCall infos;

	typedef boost::tokenizer<boost::char_separator<char> > my_tok;
	boost::char_separator<char> sepB( sep.c_str(), 0, boost::keep_empty_tokens );

	pathFile = Interface::global().dataBasePath();
	pathFile += "\\IncomingCall.txt";

	if( (file = fopen( pathFile.c_str(), "r" )) == NULL )
	{
		DevIOAnalyserInformations(0,"Erreur lors de l'ouverture du fichier %s", pathFile);
		return;
	}
	else
	{
		if( fseek( file, 0, SEEK_SET) != 0 )
		{
			return;
		}
		else
		{
			do
			{
				if( fgets(line, sizeof(line), file) != 0 )
				{
					if( (ftell(file)) == -1 )
					{	
						quit=TRUE;
						return;
					}
					else
					{
						quit=FALSE; // Lire plusieurs lignes de sms

						std::string data2 = std::string(line);
						my_tok tok( data2, sepB );
						my_tok::const_iterator i = tok.begin();
						std::string ss;
						if( i != tok.end() )
						{
							ss = (*i);
							infos.typeLiaison = ss.substr(ss.find_first_of("'")+1, ss.find_last_of("'")-1);
							++i;

							if( i != tok.end() )
							{
								ss = (*i);
								infos.channelAdress = ss.substr(ss.find_first_of("'")+1, ss.find_last_of("'")-1);
	
								++i;
								if( i != tok.end() )
								{
									ss = (*i);
									infos.ChannelInterface = ss.substr(ss.find_first_of("'")+1, ss.find_last_of("'")-1);

									++i;
									if( i != tok.end() )
									{
										ss = (*i);
										infos.EquipmentAdress = ss.substr(ss.find_first_of("'")+1, ss.find_last_of("'")-1);

										++i;
										if( i!= tok.end() )
										{
											ss = (*i);
											ss = ss.substr(ss.find_first_of("'")+1, ss.find_last_of("'")-1);
											std::istringstream iss(ss); int periode; 
											iss >> periode;
											infos.Periode = periode;

											++i;
											if( i != tok.end() )
											{
												ss = (*i);
												ss = ss.substr(ss.find_first_of("'")+1, ss.find_last_of("'")-1);
												DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Gamme = %s" ) %ss;
												std::istringstream iss(ss);
												iss >> infos.Gamme;
												
												++i;
												if( i != tok.end() )
												{
													ss = (*i);
													ss = ss.substr(ss.find_first_of("'")+1, ss.find_last_of("'")-1);
													DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n MinGamme = %s" ) %ss;
													std::istringstream iss(ss);
													iss >> infos.MinGamme;
													time_t i= rand()%infos.Gamme +infos.MinGamme  ;
													m_mapIncomingcall.insert(std::pair<time_t, class InfoIncomingCall>(Interface::global().getTimeStrart()+ i, infos));
													count++;
												}
											}
										}
									}
								}
							}
						}
					}
				}
				else
				{
					quit=TRUE;
				}

			}while(!quit);
		}
		fclose(file);
	}
	
}
} }
