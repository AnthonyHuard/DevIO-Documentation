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

#include "Interface.h"
#include "MqttClient.h"
#include "EventCbConnected.h"
#include "EventCbRcnxListener.h"

namespace DevIO { namespace ICMqtt {

typedef void (MqttClient::*StartNextAction)();

template<class Event>
void processEventForMqttClient(const Event & event, MqttClient & mqttClient, MqttClient::ActionQueue & m_actions, StartNextAction startNextAction)
{
	if (m_actions.empty())
	{
		// Reception d'un évenement inattendu
		DevIOAnalyserLinesError(DevIO::kit::FormatedString(" Unexpected event for Mqtt Client"));
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		ActionMqttClient::Result result = m_actions.front()->processEventBySubAction(event);
		if (result == ActionMqttClient::StillActive)
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd(result);
	}
	catch (const ServNT::Error & e)
	{
		DevIOAnalyserLinesError(DevIO::kit::FormatedString(" Error while processing event for Mqtt Client\n %s")
			% e);

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(mqttClient.*startNextAction)();
}

MqttClient::MqttClient()
{
}

MqttClient::~MqttClient()
{
	while (!m_actions.empty())
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}

	if (Interface::global().connected() && m_client!= NULL)
		m_client->disconnect();
}
ActionMqttClient::Result MqttClient::Mqttconnect()
{
	if(Interface::global().trace())
		MQTTAsync_setTraceCallback(trace_callback);

	m_connOptsPtr.reset(new mqtt::connect_options());
	// activer ou désactiver clean session
	// définit si le serveur doit mémoriser l'état du client via les reconnexions.
	m_connOptsPtr->set_clean_session(Interface::global().cleanSession() != FALSE ? true : false);

	// Activer ou désactiver les reconnexions automatiques
	m_connOptsPtr->set_automatic_reconnect((int)Interface::global().minInterval(), (int)Interface::global().maxInterval());

	//Activer ou désactiver l'ack automatique
	m_connOptsPtr->set_automatic_ack(Interface::global().ack());

	if (Interface::global().keepaliveInterval() != 0)
		m_connOptsPtr->set_keep_alive_interval((int)Interface::global().keepaliveInterval());

	std::string BrokerAddress = Interface::global().brokerAddress();
	if (BrokerAddress.find(URI_SSL) != std::string::npos || BrokerAddress.find(URI_WSS) != std::string::npos)
	{
		if (Interface::global().trustStore().empty())
		{
			DevIOAnalyserError(DevIO::kit::FormatedString("CA certificate file name not found"));
			return ActionMqttClient::Failed;
		}

		std::string caCertFileName = Interface::global().trustStore();
		if (!fileExists(caCertFileName))
		{
			DevIOAnalyserError(DevIO::kit::FormatedString("CA certificate file(%s) not found")% caCertFileName);
			return ActionMqttClient::Failed;
		}

		m_sslopts.reset(new mqtt::ssl_options());
		std::string pathCACertFile = Interface::global().dataBasePath() + "\\" + caCertFileName;
		m_sslopts->set_trust_store(pathCACertFile);
		
		if (!Interface::global().keyStore().empty())
		{
			std::string clientCertFileName = Interface::global().keyStore();
			if (!fileExists(clientCertFileName))
			{
				DevIOAnalyserError(DevIO::kit::FormatedString("Client certificate file(%s) not found")% clientCertFileName);
				return ActionMqttClient::Failed;
			}
			std::string pathClientCertFile = Interface::global().dataBasePath() + "\\" + clientCertFileName;
			m_sslopts->set_key_store(pathClientCertFile);
		}
		
		m_connOptsPtr->set_ssl(*m_sslopts.get());
	}

	if (!Interface::global().user().empty())
		m_connOptsPtr->set_user_name(Interface::global().user());

	if (!Interface::global().pwd().empty())
		m_connOptsPtr->set_password(Interface::global().pwd());

	m_client = Interface::global().mqttClient();
	m_cb.reset(new MqttCallback(*this));
	m_client->set_callback(*m_cb.get());

	try
	{
		mqtt::token_ptr conntok = m_client->connect(*m_connOptsPtr.get(), nullptr, *m_cb.get());
	}
	catch (const mqtt::exception& exc)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("%s") % exc.what());
		return ActionMqttClient::Failed;
	}

	return ActionMqttClient::StillActive;
}
ActionMqttClient::Result MqttClient::Mqttdisconnect()
{
	try
	{
		m_cbrcnxListener.reset(new reconnection_listener(*this));
		m_client->disconnect(0, nullptr, *m_cbrcnxListener.get());
	}
	catch (const mqtt::exception& exc)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("%s") % exc.what());
		return ActionMqttClient::Failed;
	}

	return ActionMqttClient::StillActive;
}
void MqttClient::trace_callback(enum MQTTASYNC_TRACE_LEVELS level, char* message)
{
	const char *levels[] = { "", "TRACE_MAXIMUM ","TRACE_MEDIUM","TRACE_MINIMUM","TRACE_PROTOCOL","LOG_ERROR","LOG_SEVERE","LOG_FATAL" };

	DevIOAnalyserMsg(DevIO::kit::FormatedString("%s : %s") % levels[level] %message);
}
void MqttClient::startAction(ActionMqttClient * pAction)
{
	ActionMqttClient::Ptr action(pAction);

	// Empiler l'action
	m_actions.push(action);

	if (m_actions.size() == 1)
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}
void MqttClient::startNextAction()
{
	while (!m_actions.empty())
	{
		try
		{
			// Démarrer la 1ere action de la file
			ActionMqttClient::Result result = m_actions.front()->doStart();
			if (result == ActionMqttClient::StillActive)
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd(result);
		}
		catch (...)
		{
			/*DevIOAnalyserLinesError( DevIO::kit::FormatedString( "\n Error while processing event for Mqtt Client(%s)\n %s")
			% id
			% e );*/

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}
MqttClient::ActionQueue MqttClient::getAction()
{
	return m_actions;
}
void MqttClient::processEvent(const EventCbConnected & event)
{
	processEventForMqttClient(event, *this, m_actions, &MqttClient::startNextAction);
}
void MqttClient::processEvent(const EventCbRcnxListener & event)
{
	processEventForMqttClient(event, *this, m_actions, &MqttClient::startNextAction);
}

bool MqttClient::fileExists(std::string& fileName) 
{
	bool withExtension = true;
	std::string path = Interface::global().dataBasePath() + "\\" + fileName;
	if (fileName.find('.') == std::string::npos)
	{
		withExtension = false;
		path += ".*";
	}

	WIN32_FIND_DATA File;
	std::wstring search(path.length(), L' ');
	std::copy(path.begin(), path.end(), search.begin());
	HANDLE hFind = FindFirstFile(search.c_str(), &File);
	if (hFind == INVALID_HANDLE_VALUE)
		return false;

	if (!withExtension)
	{
		int len = ::WideCharToMultiByte(CP_ACP, NULL, File.cFileName, wcslen(File.cFileName), NULL, 0, NULL, NULL);
		auto fileNameWithExtension = std::make_unique<char[]>(len + 1);
		::WideCharToMultiByte(CP_ACP, 0, File.cFileName, -1, fileNameWithExtension.get(), len + 1, NULL, NULL);
		fileNameWithExtension[len] = '\0';
		fileName = std::string(fileNameWithExtension.get());
	}

	return true;
}
}}