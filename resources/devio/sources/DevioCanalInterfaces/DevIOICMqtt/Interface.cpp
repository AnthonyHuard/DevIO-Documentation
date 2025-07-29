//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "Interface.h"

namespace DevIO { namespace ICMqtt {

class InitError : public ServNT::ErrorMessage<InitError> {};
//-----------------------------------------------------------------------------
// class Interface
//-----------------------------------------------------------------------------
PCSTR Interface::m_szVersion = "V2.0";

DevIOParameterDescription Interface::m_parametersDescription[] =
{
	// Paramètres de la ligne de commande
	{ ParamIcServer,					"-SERVER"			},
	{ ParamIcName,						"-NAME"				},
	{ ParamIcHandle,					"-HANDLE"			},
	{ ParamIcBroker,					"-BROKER"			},
	{ ParamIcId,						"-ID"				},
	{ ParamIcTrustStore,				"-PEM"				},
	{ ParamIcKeyStore,					"-CPEM"				},
	{ ParamIcUser,						"-USER"				},
	{ ParamIcPwd,						"-PWD"				},
	{ ParamIcQos,						"-QOS"		,"Qos0" },
	{ ParamIcKeepAliveInterval,			"-KAI",				DEVIO_PARAMETER_NUMBER(0)			},
	{ ParamIcCleanSession,				"-CLNS",			DevIOParameterDescription::NoValue	},
	{ ParamIcWebSocket,					"-WS",				DevIOParameterDescription::NoValue	},
	{ ParamIcAck,						"-ACK",				DevIOParameterDescription::NoValue	},
	{ ParamIcTrace,						"-TRACE",			DevIOParameterDescription::NoValue  },
	{ ParamIcMinInterval,				"-MININT",			DEVIO_PARAMETER_NUMBER(60)			},
	{ ParamIcMaxInterval,				"-MAXINT",			DEVIO_PARAMETER_NUMBER(60)			},
	{ ParamIcLog,						 DEVIO_PREFIXE_LOG,	DevIOParameterDescription::NoValue	},

	// Paramètres de destination d'appel entrant
	{ ParamIcTopicsPath,				"-MQ"				},

	// Dernier paramètre
	{ ParamLast }
};

Interface * Interface::pInterface = 0;

Interface::Interface()
	: parameters( sizeof(m_parametersDescription) / sizeof(m_parametersDescription[0]), m_parametersDescription )
	, m_bLog(false)
	, m_cleanSession(false)
	, m_webSocket(false)
	, m_ack(false)
	, m_already(true)
{
}

VOID Interface::main(INT argc, CHAR *argv[])
{
	pInterface = this;
	try
	{
		if (!parameters[ParamIcServer].in(argc, argv).getValue(m_szServerName) || !parameters[ParamIcName].in(argc, argv).getValue(m_szInternalName) ||
			!parameters[ParamIcHandle].in(argc, argv).getValue(m_hHandle))
			throw InitError::create("Error: Bad parameters");

		unsigned short qos;
		parameters[ParamIcQos].in(argc, argv).getValue(qos);
		switch (qos)
		{
		case Qos0:	m_qualityOfService = Qos0; break;
		case Qos1:	m_qualityOfService = Qos1; break;
		case Qos2:	m_qualityOfService = Qos2; break;
		default:
			throw InitError::create("Error: Bad %s parameter") % parameters[ParamIcQos].key;
		}
		parameters[ParamIcId].in(argc, argv).getValue(m_clientId);
		parameters[ParamIcUser].in(argc, argv).getValue(m_user);
		parameters[ParamIcPwd].in(argc, argv).getValue(m_pwd);
		parameters[ParamIcKeepAliveInterval].in(argc, argv).getValue(m_keepaliveInterval);
		parameters[ParamIcTrustStore].in(argc, argv).getValue(m_trustStore);
		parameters[ParamIcKeyStore].in(argc, argv).getValue(m_keyStore);
		parameters[ParamIcMinInterval].in(argc, argv).getValue(m_minInterval);
		parameters[ParamIcMaxInterval].in(argc, argv).getValue(m_maxInterval);

		m_bLog = parameters[ParamIcLog].in(argc, argv).isSet();
		m_cleanSession = parameters[ParamIcCleanSession].in(argc, argv).isSet();
		m_webSocket = parameters[ParamIcWebSocket].in(argc, argv).isSet();
		m_ack = parameters[ParamIcAck].in(argc, argv).isSet();
		m_trace = parameters[ParamIcTrace].in(argc, argv).isSet();

		std::string addrStr;
		parameters[ParamIcBroker].in(argc, argv).getValue(addrStr);
		getBrokerAddress(addrStr);

		m_mqttClient = new mqtt::async_client(m_broker, m_clientId);
		Initializer initializer(m_szInternalName, m_szServerName);

		// Démarrer les threads
		DevIOTimerInit(TRUE);
		eventManager.startEventProcessing();

		DevIOAutoRequest<DEVIO_SRV_HEADER> stopRequest;
		e_DEVIO_Status usErreur;

		do
		{
			// on est déclaré dans le système DEVIO
			// on se place à l'écoute de demandes issues du serveur
			DevIOAutoRequest<DEVIO_SRV_HEADER> request = DevIOAutoRequestGeneric::waitForRequest(
			m_szInternalName.c_str(), m_szServerName.c_str(), usErreur, DEVIO_REQUEST_WAIT, false);

			if (usErreur == DEVIO_OK)
			{
				// on traite la demande.
				switch (request.rid())
				{
					case DEVIO_RID_CONNECTION:
					//case DEVIO_RID_EXTENDED_CONNECTION:
						request->sStatus.usChannel = DEVIO_CONNECTION;
						break;
					case DEVIO_RID_DISCONNECTION:
						request->sStatus.usChannel = DEVIO_DISCONNECTION;
						break;
					case DEVIO_RID_INIT_INTERFACE_CHANNEL:
						// Initialisation de l'interface canal
						initInterface(request);
						break;
					case DEVIO_RID_INCOMING_CALL_DESTINATION:
						// Initialisation de la table des appels entrants
						eventManager.pushEvent(new EventIncomingCallDestination(request));
						break;
					case DEVIO_RID_SEND_WITH_NO_ACK:
						// Emission de données
						request.dontSendAck();
						eventManager.pushEvent(new EventPublish(request));
						break;
					case DEVIO_RID_SEND_WITH_ACK:
						// Emission de données
						eventManager.pushEvent(new EventPublish(request));
						break;
					case DEVIO_RID_STOP:
						// arret de l'interface
						usErreur = DEVIO_WAIT_INIT;
						stopRequest = request;
						break;

					default:
						// la demande est inconnue : on signale l'erreur dans le statut
						request->sStatus.usChannelInterface = DEVIO_NOT_SUPPORTED;
						break;
				}
			}
		} while ((usErreur == DEVIO_OK) || (usErreur == DEVIO_NO_DATA));

		// Arrêter les threads
		eventManager.stopEventProcessing();
		mqttTopics.clear();

		DevIOTimerUninit();
	}
	catch (ServNT::Error & e)
	{
		std::cout << std::endl << " " << e << std::endl;
		Sleep(5000);
	}
}
void Interface::getBrokerAddress(std::string addrStr)
{
	if (size_t found = addrStr.find("://") != std::string::npos)
	{
		if (addrStr.find(URI_WS) != std::string::npos
			|| addrStr.find(URI_TCP) != std::string::npos
			|| addrStr.find(URI_WSS) != std::string::npos
			|| addrStr.find(URI_SSL) != std::string::npos)
		{
			m_broker = addrStr;
			addrStr.erase(0,found + sizeof("://"));
		}
		else
			throw InitError::create("Error: mqtt protocol not supported(%s)") % addrStr;
	}
	else if (m_trustStore.empty())
		m_broker = (m_webSocket ? URI_WS : URI_TCP) + addrStr;
	else
		m_broker = (m_webSocket ? URI_WSS : URI_SSL) + addrStr;
	

	if (addrStr.rfind(":") == std::string::npos)
	{
		if (isTLS())
			m_broker += (isWS() ? ":443/mqtt" : ":8883");
		else
			m_broker += (isWS() ? ":80/mqtt" : ":1883");
	}
}
bool Interface::isWS()
{
	if (m_broker.find(URI_WS) != std::string::npos
		|| m_broker.find(URI_WSS) != std::string::npos)
		return true;

	return false;
}
bool Interface::isTLS()
{
	if (m_broker.find(URI_SSL) != std::string::npos
		|| m_broker.find(URI_WSS) != std::string::npos)
		return true;

	return false;
}
void Interface::initInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest)
{
	PSZ logPath = DevIOSetGetLogPathFromDataBase(initInterfaceRequest->pszDataBase);
	DevIOAnalyserSetLogPath(logPath);

	if (initInterfaceRequest->sChannel.bScreen)
	{
		DevIOAnalyserSet(
			m_bLog ? DEVIO_ANALYSER_TXRX_LOG : DEVIO_ANALYSER_TXRX,
			DevIO::kit::FormatedString("%s %s %s") % initInterfaceRequest->sChannel.aucAddress % m_szInternalName % m_szVersion
		);

		DevIOAnalyserHexaAscii(DEVIO_ANALYSER_ASCII);
		DevIOAnalyserSetDataMode();
		DevIOAnalyserSetup(initInterfaceRequest->sChannelParameters);
	}
	else if (m_bLog)
	{
		DevIOAnalyserLogOpen(logPath, TRUE);
	}

	m_channel = initInterfaceRequest->sChannel;
	m_dataBasePath = initInterfaceRequest->pszDataBase;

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

	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n(c) TECHNILOG 1999-2018 IC MQTT %s" ) % m_szVersion;
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <%s> - Server DevIO Connection %s \n")
		% szInternalName % DevIOStatus2Text(usErreur);

	if ( usErreur != DEVIO_OK ) throw InitError::create("Error: Initialization error");
}

Interface::Initializer::~Initializer()
{
	DevIOClose();
}

}}