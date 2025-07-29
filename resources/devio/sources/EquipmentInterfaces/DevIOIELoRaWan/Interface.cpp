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
#include "CommonMessage.h"

#include <DevIOKitBase64.h>

namespace DevIO { namespace LoRaWANIE {

class InitError : public ServNT::ErrorMessage<InitError> {};

//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR  Interface::m_szVersion = "V1.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIeServer,					"-SERVER"	},
	{ ParamIeName,						"-NAME"		},
	{ ParamIeBaseUrl,					"-BASEURL"	},
	{ ParamIeUser,						"-USER"	},
	{ ParamIePwd,						"-PWD"	},
	{ ParamIeTag,						"-TAG"	},
	{ ParamIeVerbose,					"-VERBOSE",			DevIOParameterDescription::NoValue				},
	{ ParamIeLogPretty,					"-LP",				DevIOParameterDescription::NoValue				},
	{ ParamIeLog,						DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue				},
	{ ParamIeEqInactivityTimeout,		"-IT",				DEVIO_PARAMETER_NUMBER( 60 )					},
	{ ParamIeIOCTRL,					"-IOC",				DEVIO_PARAMETER_NUMBER( DEVIO_READ_ALL_ALARMS_HISTORICALS )	},
	{ ParamIeDownTopic,					"-DT",				"in/${ea}"										},

	{ ParamEqFr,						"-FR",				DevIOParameterDescription::NoValue				},	//description en français 
	{ ParamIeEqOneDevice,				"-ONE",				DevIOParameterDescription::NoValue				},	// un device par équipement		
	{ ParamIeEqForceOneDevice,			"-FORCEONE",		DevIOParameterDescription::NoValue				},
	{ ParamIeDownlink,					"-DOWNLINK",		DevIOParameterDescription::NoValue				},
	{ ParamIeEqType,					"-ETYPE"															},	// type d'équipement
	{ ParamEqPort,						"-PORT",			DEVIO_PARAMETER_NUMBER(1)						},  // Port utile pour le downlink des sondes LoRa
	{ ParamEqQos,						"-QOS",				DEVIO_PARAMETER_NUMBER(1)						},
	
	{ ParamMaxDay,						"-MAXD",			DEVIO_PARAMETER_NUMBER(0)						},
	{ ParamEqRxWindow,					"-RXWND",			DEVIO_PARAMETER_NUMBER(0)						},
	{ ParamEqAckRetries,				"-ACKRETRY",		DEVIO_PARAMETER_NUMBER(0)						},
	{ ParamEqNoAck,						"-NOACK",			DevIOParameterDescription::NoValue				},

	{ ParamDiscoWMC,					"-WMC"	},
	{ ParamDiscoLW,						"-LW"	},	// chemin complet du fichier d'import

	{ ParamBlocModel,					"-M",				"" },

	// Dernier paramètre
	{ ParamLast }
};

Interface * DevIO::LoRaWANIE::Interface::pInterface = 0;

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
	, m_downlink(false)
	, decoderFactory("LoRaWan")
	, encoderFactory("LoRaWan")
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;

	try
	{
		DevIOScreenSet(TRUE); // à l'init on force l'affichage

		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "(c) TECHNILOG 1999-2018 %s %s" ) % "LORAWAN" % m_szVersion;

		if (!parameters[Interface::ParamIeServer].in(argc, argv).getValue(m_szServerName) ||
			!parameters[Interface::ParamIeName].in(argc, argv).getValue(m_szInternalName) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bad parameters");
			throw InitError::create("Error: Bad parameters");
		}

		m_bLog  = parameters[Interface::ParamIeLog].in(argc, argv).isSet();
		m_bLogPretty  = parameters[Interface::ParamIeLogPretty].in(argc, argv).isSet();
		m_verbose  = parameters[Interface::ParamIeVerbose].in(argc, argv).isSet();
		m_oneDevice = parameters[Interface::ParamIeEqOneDevice].in(argc, argv).isSet();
		m_forceOneDevice = parameters[Interface::ParamIeEqForceOneDevice].in(argc, argv).isSet();
		m_downlink = parameters[Interface::ParamIeDownlink].in(argc, argv).isSet();

		parameters[ Interface::ParamIeUser ].in(argc, argv).getValue(m_user);
		parameters[ Interface::ParamIePwd ].in(argc, argv).getValue(m_pwd);
		parameters[ Interface::ParamIeBaseUrl ].in(argc, argv).getValue(m_baseUrl);
		parameters[ Interface::ParamIeEqType ].in(argc, argv).getValue(m_type);
		parameters[ Interface::ParamMaxDay ].in(argc, argv).getValue(m_defaultMaxDay);
		parameters[ Interface::ParamIeTag ].in(argc, argv).getValue(m_tag);
		parameters[ Interface::ParamIeEqInactivityTimeout ].in(argc, argv).getValue(m_inactivityTimeout);
		parameters[ Interface::ParamIeIOCTRL ].in(argc, argv).getValue(m_ioctrl);
		parameters[ Interface::ParamIeDownTopic ].in(argc, argv).getValue(m_downTopic);
		if (m_ioctrl < DEVIO_READ_ALL_HISTORICALS_DATA || m_ioctrl > DEVIO_READ_REALTIME_DATA_GROUP_9)
			m_ioctrl = DEVIO_READ_ALL_ALARMS_HISTORICALS;
		else if (m_ioctrl > DEVIO_READ_ALL_REALTIME_AND_NOT_HISTORICAL_ALARMS && m_ioctrl < DEVIO_READ_REALTIME_DATA_GROUP_0)
			m_ioctrl = DEVIO_READ_ALL_ALARMS_HISTORICALS;

		while (m_baseUrl.length() > 1 && m_baseUrl[m_baseUrl.length()-1] == '/')
			m_baseUrl.erase(m_baseUrl.length()-1);

		// Démarrer les threads
		Initializer initializer(m_szInternalName, m_szServerName);

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;

		DevIOTimerInitializer timerInitializer( TRUE );
		EquipmentsInitializer equipmentsInitializer(equipments);
		EventManagerStarter eventManagerStarter(eventManager);
		ChannelInitializer channelInitialize(m_channelProcessingThread);

		std::auto_ptr<HttpClient> pHttpClient;
		if (m_type == "WMC")
			pHttpClient = std::auto_ptr<HttpClient>(new HttpClientWMC(m_baseUrl, m_user, m_pwd));
		else
			pHttpClient = std::auto_ptr<HttpClient>(new HttpClient(m_baseUrl, m_user, m_pwd));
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

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2018 LORAWAN %s" ) % m_szVersion;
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

bool Interface::PrepareDecode(json_spirit::mObject& obj, DevIO::IoT::IDecoder *pDecoder, DevIO::IoT::CommonMsg & commonMsg)
{
	// Type && Payload_cleartext && Time
	json_spirit::mObject::iterator it2 = (m_type != "WMC" ? obj.find("data") : obj.find("payload"));
	json_spirit::mObject::iterator it3 = (m_type != "WMC" ? obj.find("datetime") : obj.find("recvTime"));
	if (it3 == obj.end())
		it3 = obj.find("time");
	if (it2 != obj.end() && it3 != obj.end())
	{
		std::string data = it2->second.get_str(),
					payload_cleartext;

		if (m_type != "MTECH")
			payload_cleartext = data;
		else if ( DevIO::kit::Base64Mime::decode(data.begin(), data.end(), std::inserter(payload_cleartext, payload_cleartext.end())) == DevIO::kit::Base64Mime::Complete)
		{
			std::ostringstream oss;
			for (std::string::iterator ii = payload_cleartext.begin(); ii != payload_cleartext.end(); ++ii)
				oss << std::setw(2) << std::setfill('0') << std::uppercase << std::hex << (unsigned int)(unsigned char)(*ii);
			payload_cleartext = oss.str();
		}
		else
			return false;

		time_t timestamp;
		if (it3->second.type() == json_spirit::int_type)
			timestamp = it3->second.get_int64() / 1000;
		else
			timestamp = DevIO::IoT::DecodeTools::getTimeStampInDateTime3(it3->second.get_str());
		
		// Port -- Pour l'instant, le port servira pour le décodage des trames ASCOEL/SENSUS.
		json_spirit::mObject::iterator it = obj.find("port");
		if (it != obj.end())
		{
			unsigned int port = (unsigned int)it->second.get_int();
			commonMsg.setPort( port,static_cast<unsigned long>(timestamp));
		}

		//Decode Data
		if(!pDecoder->DecodeOneMessage("uplink", payload_cleartext, timestamp, commonMsg))
			return false;

		// RSSI
		it = obj.find("rssi");
		if (it != obj.end())
		{
			double rssiValue = (double)it->second.get_real();
			commonMsg.setRssi( rssiValue,static_cast<unsigned long>(timestamp));
		}
		// SNR
		it = obj.find("lsnr");
		if (it != obj.end())
		{
			double snrValue = (double)it->second.get_real();
			commonMsg.setSnr( snrValue,static_cast<unsigned long>(timestamp));
		}
		// (WMC)
		it = obj.find("gwInfo");
		if (it != obj.end())
		{
			json_spirit::mArray gwInfo = it->second.get_array();
			it = obj.find("gwCnt");
			if (it != obj.end())
			{
				double rssi = -1000000.0;
				double snr = 0.0;
				int gwCnt = it->second.get_int();
				for (int i = 0; i < gwCnt; ++i)
				{
					double snrValue = gwInfo[i].get_obj()["snr"].get_real();
					if (snrValue > snr) snr = snrValue;
					double rssiValue = gwInfo[i].get_obj()["rssi"].get_real();
					if (rssiValue > rssi) rssi = rssiValue;
				}
				commonMsg.setSnr(snr, static_cast<unsigned long>(timestamp));
				commonMsg.setRssi(rssi, static_cast<unsigned long>(timestamp));
			}
		}
		// FCnt
		it = obj.find("fcnt");
		if (it != obj.end())
		{
			unsigned int fcnt = (unsigned int)it->second.get_int();
			commonMsg.setFcnt( fcnt,static_cast<unsigned long>(timestamp));
		}
		// FCnt (WMC)
		it = obj.find("fCntUp");
		if (it != obj.end())
		{
			unsigned int fcnt = (unsigned int)it->second.get_int();
			commonMsg.setFcnt( fcnt,static_cast<unsigned long>(timestamp));
		}
	}
	return true;
}

std::string Interface::expandTopic(Equipment& equipment, const std::string& devEui) const
{
	std::string topic = m_downTopic;
	boost::regex re("(\\$\\{[^}]*\\})");
	boost::smatch m;

	while (boost::regex_search(topic, m, re))
	{
		if (m.str(1) == "${ea}")
			topic.replace(m.position(1), m.length(1), devEui);
		else if (m.str(1).find("${ep") == 0)
		{
			std::string parameter = m.str(1).substr(4, m.length(1)-5);
			DevIOParameterDescription descs[] = {
				{ 0, parameter.c_str() },
				{ 1 }
			};
			DevIOParameters params( sizeof(descs) / sizeof(descs[0]), descs );
			std::string value;
			params[0].in(equipment.getParameters().c_str()).getValue(value);
			topic.replace(m.position(1), m.length(1), value);
		}
		else if (m.str(1) == "${u}")
			topic.replace(m.position(1), m.length(1), m_user);
		else
			topic.erase(m.position(1), m.length(1));
	}
	return topic;
}

} }
