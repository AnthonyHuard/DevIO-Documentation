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
#include "MqttCallback.h"
#include "EventCbConnected.h"
#include "EventCbMessageArrived.h"
#include "EventCbDeliveryComplete.h"
#include "EventCbTopicListener.h"
#include "EventSubscribe.h"
#include "EventCbRcnxListener.h"

namespace DevIO { namespace ICMqtt {

///class MqttCallback
MqttCallback::MqttCallback(MqttClient & mqttClient)
	: m_mqttClient(mqttClient)
	, m_connectionLost(false)
{
}
void MqttCallback::clean()
{
}

void MqttCallback::connection_lost(const std::string& cause)
{
	// called when the connection to the server is lost
	DevIOAnalyserError(DevIO::kit::FormatedString(cause.empty() ? "MqttCallback::connection_lost":"MqttCallback::connection_lost[%s]") % cause);
	connectionLost(true);
}

void MqttCallback::message_arrived(mqtt::const_message_ptr msg)
{
	// called when a message arrives from the server
	std::string topic = msg->get_topic();
	std::string data = msg->get_payload();
	std::string qos = s_qos(msg->get_qos());
	int msgid = msg->get_msgId();

	Interface::global().eventManager.pushEvent(new EventCbMessageArrived(topic, data, qos, msgid));
}

void MqttCallback::delivery_complete(mqtt::delivery_token_ptr token)
{
	// called when delivery for a message has been completed, and all
	// acknowledgments have been received.
	Interface::global().eventManager.pushEvent(new EventCbDeliveryComplete(token));
}

void MqttCallback::connected(const std::string& cause)
{
	if (!connectionLost() && !m_mqttClient.getAction().empty())
	{
		Interface::global().eventManager.pushEvent(new EventCbConnected(m_mqttClient, true));
		return;
	}

	DevIOAnalyserMsg(DevIO::kit::FormatedString("MqttCallback::connected"));
	bool subscribe = false;
	if (connectionLost())
		connectionLost(false);
	else if (!Interface::global().alreadySubscribed()) // if no subscription : set subscribe variable to true
		Interface::global().subscribed(true);
	else // session cleaned (the server does not store subscriptions even with clear session=false) : force subscription
		subscribe = true;

	Interface::global().eventManager.pushEvent(new EventSubscribe(Interface::global().getTopics(), subscribe));
}
void MqttCallback::on_failure(const mqtt::token& token)
{
	DevIOAnalyserError(DevIO::kit::FormatedString("%s")% mqttCodeToCodeResponse(token.get_return_code()));

	if (!connectionLost() && !m_mqttClient.getAction().empty())
	{
		Interface::global().eventManager.pushEvent(new EventCbConnected(m_mqttClient, false));
		return;
	}	
}
std::string MqttCallback::mqttCodeToCodeResponse(int code)
{
	std::string codeResponse;
	switch (code)
	{
		case 0:
			codeResponse = "Connection Accepted";
			break;
		case 1:
			codeResponse = "Connection Refused, unacceptable protocol version";
			break;
		case 2:
			codeResponse = "Connection Refused, identifier rejected";
			break;
		case 3:
			codeResponse = "Connection Refused, Server unavailable";
			break;
		case 4:
			codeResponse = "Connection Refused, bad user name or password";
			break;
		case 5:
			codeResponse = "Connection Refused, not authorized";
			break;
		default:
			codeResponse = "Connection Refused, MQTT error["+std::to_string(code)+"]";
			break;		
	}	
	return codeResponse;
}
std::string MqttCallback::s_qos(int qos)
{
	std::string strQos;
	switch (qos)
	{
		case 0: strQos = "Qos0"; break;
		case 1: strQos = "Qos1"; break;
		case 2: strQos = "Qos2"; break;
		default:
			break;
	}
	return strQos;
}
///delivery_listener
delivery_listener::delivery_listener(Topic & topic)
	: m_topic(topic)
{
}
void delivery_listener::clean()
{
}
void delivery_listener::on_failure(const mqtt::token& token)
{
	Interface::global().eventManager.pushEvent(new EventCbTopicListener(m_topic, false));
}
///subscribe_listener
subscribe_listener::subscribe_listener(Topic & topic)
	: m_topic(topic)
{
}
void subscribe_listener::clean()
{
}
void subscribe_listener::on_failure(const mqtt::token& token)
{
	Interface::global().eventManager.pushEvent(new EventCbTopicListener(m_topic, false));
}
void subscribe_listener::on_success(const mqtt::token& token)
{
	Interface::global().eventManager.pushEvent(new EventCbTopicListener(m_topic, true));
}
///reconnection_listener
reconnection_listener::reconnection_listener(MqttClient & mqttClient)
	: m_mqttClient(mqttClient)
{
}
void reconnection_listener::clean()
{
}
void reconnection_listener::on_failure(const mqtt::token& token)
{
	Interface::global().eventManager.pushEvent(new EventCbRcnxListener(m_mqttClient, false));
}
void reconnection_listener::on_success(const mqtt::token& token)
{
	Interface::global().eventManager.pushEvent(new EventCbRcnxListener(m_mqttClient, true));
}
}}