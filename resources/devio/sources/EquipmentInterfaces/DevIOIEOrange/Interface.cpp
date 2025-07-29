//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "EventReadWriteData.h"
#include "EventReadHistorical.h"
#include "EventDiscovery.h"
#include "EventConnect.h"
#include "EventIncomingCall.h"

namespace DevIO { namespace OrangeIE {

class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER"																},
	{ ParamIeName,						"-NAME"																	},
	{ ParamIeIhdc,						"-IHDC",			DevIOParameterDescription::NoValue					},
	{ ParamIePayLoad,					"-PL",				DevIOParameterDescription::NoValue					},
	{ ParamIeBaseUrl,					"-BASEURL",			"https://liveobjects.orange-business.com/api/"		},
	{ ParamIePrefixTag,					"-PTAG"																	},
	{ ParamIeTag,						"-TAG"																	},
	{ ParamIeVerbose,					"-VERBOSE",			DevIOParameterDescription::NoValue					},
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue					},
	{ ParamIeApiKey,					"-APIKEY"																},
	{ ParamIeDiscoveryLimit,			"-DL",				DEVIO_PARAMETER_NUMBER(100)							},
	{ ParamIeEqInactivityTimeout,		"-IT",				DEVIO_PARAMETER_NUMBER( 60 )						},

	{ ParamEqOrange,					"-ORANGE"																},	// chemin complet du fichier d'import
	{ ParamEqFr,						"-FR",				DevIOParameterDescription::NoValue					},	// description en français 
	{ ParamIeEqOneDevice,				"-ONE",				DevIOParameterDescription::NoValue					},	// un device par équipement	
	{ ParamIeEqForceOneDevice,			"-FORCEONE",		DevIOParameterDescription::NoValue					},	// un device par équipement même si fichier valide
	{ ParamIeDownlink,					"-DOWNLINK",		DevIOParameterDescription::NoValue					},
	{ ParamEqType,						"-ETYPE"																},	// type d'équipement
	{ ParamEqPort,						"-PORT",			DEVIO_PARAMETER_NUMBER(1)							},  // Port utile pour le downink des sondes LoRa
	
	{ ParamMaxDay,						"-MAXD",			DEVIO_PARAMETER_NUMBER(0)							},
	{ ParamBlocModel,					"-M",				""													},
	// Dernier paramètre
	{ ParamLast }
};

Interface * DevIO::OrangeIE::Interface::pInterface = 0;

//*************************************************************************************************************
Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_defaultTimeout( 5000 )
	, m_defaultMaxRetry( 3 )
	, m_defaultMaxDay(0)
	, m_bLog(false)
	, m_verbose(false)
	, m_stopChannelProcessing( false )
	, m_oneDevice(false)
	, m_Ihdc(false)
	, m_payLoad(false)
	, m_downlink(false)
	, decoderFactory("orange")
	, EncoderFactory("orange")
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2018 %s %s" ) % "ORANGE" % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szServerName)) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_szInternalName)) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}


		if( !parameters[ Interface::ParamIeApiKey ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_apiKey)) ||
			!parameters[ Interface::ParamIeBaseUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_baseUrl)))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters apiKey");
			throw InitError::create("Error: Bad parameters apiKey");
		}

		m_bLog  = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_verbose  = parameters[Interface::ParamIeVerbose].in(argc, argv).isSet();
		m_oneDevice = parameters[Interface::ParamIeEqOneDevice].in(argc, argv).isSet();
		m_forceOneDevice = parameters[Interface::ParamIeEqForceOneDevice].in(argc, argv).isSet();
		m_downlink = parameters[Interface::ParamIeDownlink].in(argc, argv).isSet();
		m_payLoad = parameters[Interface::ParamIePayLoad].in(argc, argv).isSet();

		parameters[ Interface::ParamIeBaseUrl ].in(argc, argv).getValue(DevIOParameter::vc8ToVc6(m_baseUrl));
		parameters[Interface::ParamMaxDay].in(argc, argv).getValue(m_defaultMaxDay);
		parameters[Interface::ParamIePrefixTag].in(argc, argv).getValue(m_ptag);
		parameters[Interface::ParamIeTag].in(argc, argv).getValue(m_tag);
		parameters[ Interface::ParamIeEqInactivityTimeout ].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[Interface::ParamIeDiscoveryLimit].in(argc, argv).getValue(m_discoveryLimit);

		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

		DevIOTimerInitializer timerInitializer( TRUE );
		EquipmentsInitializer equipmentsInitializer(equipments);
		EventManagerStarter eventManagerStarter(eventManager);
		ChannelInitializer channelInitialize(m_channelProcessingThread);

		std::auto_ptr<HttpClient> pHttpClient(new HttpClient(m_baseUrl,m_apiKey));
		m_pHttpClient = pHttpClient.get();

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

					case DEVIO_RID_HISTORICAL:
						// lecture d'historique
						eventManager.pushEvent( new EventReadHistorical( request ) );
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
	}
	catch (const ServNT::Error &e)
	{
		// en erreur de lancement !!
		std::cout << std::endl << " " << e << std::endl;
		Beep(1000,1000);
		Sleep(5000);
	}
	catch (const std::exception &e)
	{
		std::cout << std::endl << " " << e.what() << std::endl;
		Beep(1000,1000);
		Sleep(5000);
	}
}

VOID Interface::setup(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_EQ> setupRequest)
{
	DevIOSetDataBasePath(setupRequest->pszDataBase);
	DevIOScreenMsgLog(m_bLog, (PSZ)m_szInternalName.c_str(), DEVIO_DEFAULT_LOG_SIZE);
	DevIOScreenSet(setupRequest->sEquipmentInterface.bScreen);

	m_defaultTimeout = setupRequest->sEquipmentInterface.ulTimeOut;
	m_defaultMaxRetry = setupRequest->sEquipmentInterface.usMaxRetry;

	m_dataBasePath = setupRequest->pszDataBase;

	m_Ihdc = parameters[ Interface::ParamIeIhdc ]
		.in( (PCSTR) setupRequest->sEquipmentInterface.aucArguments )
		.isSet();

	initSQLiteDataBase();
	setupRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
}

void Interface::initSQLiteDataBase()
{
	std::string path = m_dataBasePath +"\\SQLite_" + m_szInternalName + ".db";
	m_pDataBase.reset(new DataBase(path));
	m_pDataBase->ConnectDB();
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
//-----------------------------------------------------------------------------
// class Initializer
//-----------------------------------------------------------------------------
Interface::Initializer::Initializer(const std::string & szInternalName, const std::string & szServerName)
{
	e_DEVIO_Status usErreur = (e_DEVIO_Status) DevIOOpen( (PUCHAR)szInternalName.c_str(), (PUCHAR)szServerName.c_str() );

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2018 ORANGE %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}
//-----------------------------------------------------------------------------
// class ChannelInitializer
//-----------------------------------------------------------------------------
Interface::ChannelInitializer::ChannelInitializer(volatile DevIO::kit::Thread& channelProcessingThread)
	: m_channelProcessingThread( channelProcessingThread )
	, m_stopChannelProcessing(false)
{
	m_channelProcessingThread.start(this, &ChannelInitializer::channelProcessing);
}

Interface::ChannelInitializer::~ChannelInitializer()
{
	DEVIO_SRV_SEND req = {0};
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) Interface::global().internalName().c_str() );
	DevIOReqSendL(	nameMbxEvent, DEVIO_RID_STOP, &req, sizeof req, 0 );

	m_stopChannelProcessing = true;
	m_channelProcessingThread.wait();
}

DWORD Interface::ChannelInitializer::channelProcessing(LPVOID unused)
{
	char * nameMbxEvent = DevIOGetNameMbxEvent( (PSZ) Interface::global().internalName().c_str() );
	e_DEVIO_Status usErreur;
	
	do {
		DevIOAutoRequest<DEVIO_SRV_SEND> channelData = DevIOAutoRequestGeneric::waitForRequest(
			nameMbxEvent, "", usErreur, DEVIO_REQUEST_WAIT );
		
		if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_EVENT_CHANNEL )
		{
			try 
			{
				USHORT as = channelData->sStatus.usChannel;
				switch ( channelData->sStatus.usChannel )
				{
					case DEVIO_OK:
					case DEVIO_DISCONNECTION:
						break;
					case DEVIO_INCOMING_CALL:
						Interface::global().eventManager.pushEvent( new EventIncomingCall(channelData) );
						break;
					default:
						DevIOScreenMsg( DEVIO_SCR_BLACK,"\n sStatus.usChannel %u", channelData->sStatus.usChannel );
						break;
				}
			}
			catch ( ServNT::Error &e )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing channel event from %s\n %s")
					% channelData.source()
					% e;
			}
		}
		else if ( usErreur == DEVIO_OK && channelData.rid() == DEVIO_RID_STOP )
		{
			break;
		}
	}
	while ( !m_stopChannelProcessing );

	return 0;
}
//-----------------------------------------------------------------------------
// class EquipmentsInitializer
//-----------------------------------------------------------------------------
Interface::EquipmentsInitializer::EquipmentsInitializer(Equipments& equipments)
	: m_equipments(equipments)
{
}

Interface::EquipmentsInitializer::~EquipmentsInitializer()
{
	m_equipments.clear();
}

bool Interface::PrepareDecode(json_spirit::mObject& obj,DevIO::IoT::IDecoder *pDecoder,DevIO::IoT::CommonMsg & commonMsg)
{
	///Payload_cleartext && TimeStamp && StreamId
	json_spirit::mObject::iterator it1 = obj.find("timestamp");
	json_spirit::mObject::iterator it2 = obj.find("value");

	if (it1 != obj.end() && it2 != obj.end())
	{
		std::string payload_cleartext;
		time_t timestamp = DevIO::IoT::DecodeTools::getTimeStampInDateTime3(it1->second.get_str());

		json_spirit::mObject::iterator it3 = it2->second.get_obj().find("payload");
		if (it3 != it2->second.get_obj().end())
			payload_cleartext = it3->second.get_str();

		// SNR && RSSI && SignalLevel && FCNT
		json_spirit::mObject::iterator it4 = obj.find("metadata");
		if (it4 != obj.end())
		{
			json_spirit::mObject::iterator it5 = it4->second.get_obj().find("network");
			if (it5 != it4->second.get_obj().end())
			{
				json_spirit::mObject::iterator it6 = it5->second.get_obj().find("lora");
				if (it6 != it5->second.get_obj().end())
				{
					json_spirit::mObject::iterator it7 = it6->second.get_obj().find("snr");
					if (it7 != it6->second.get_obj().end())
					{
						double snrValue = (double)it7->second.get_real();
						commonMsg.setSnr( snrValue,static_cast<unsigned long>(timestamp));
					}

					it7 = it6->second.get_obj().find("rssi");
					if (it7 != it6->second.get_obj().end())
					{
						double rssiValue = (double)it7->second.get_real();
						commonMsg.setRssi( rssiValue,static_cast<unsigned long>(timestamp));
					}

					it7 = it6->second.get_obj().find("signalLevel");
					if (it7 != it6->second.get_obj().end())
					{
						byte signalValue = (byte)it7->second.get_int();
						commonMsg.setSignalLevel( signalValue,static_cast<unsigned long>(timestamp));
					}

					it7 = it6->second.get_obj().find("fcnt");
					if (it7 != it6->second.get_obj().end())
					{
						unsigned int fcntValue = (unsigned int)it7->second.get_int();
						commonMsg.setFcnt( fcntValue,static_cast<unsigned long>(timestamp));
					}

					// Port -- Pour l'instant, le port servira pour le décodage des trames SENSUS(DecoderSENSUS).
					it7 = it6->second.get_obj().find("port");
					if (it7 != it6->second.get_obj().end())
					{
						unsigned int port = (unsigned int)it7->second.get_int();
						commonMsg.setPort( port,static_cast<unsigned long>(timestamp));	
					}
				}
			}
		}

		//Decode Data
		if(!pDecoder->DecodeOneMessage("uplink",payload_cleartext,timestamp,commonMsg))
			return false;
	}
	return true;
}
} }
