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

#include "MqttCallback.h"
#include "MqttServer.h"
#include "EventWriteVar.h"

namespace DevIO { namespace MqttServer {

///class MqttCallback
MqttCallback::MqttCallback()
	: m_cnxLost(false)
	, m_connected(false)
{
}
void MqttCallback::clean()
{
}

void MqttCallback::connection_lost(const std::string& cause)
{
	m_cnxLost = true;
	m_connected = false;
	MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("MqttCallback : connection_lost<cause-%1%>") %
		cause.c_str()).str());	
}

void MqttCallback::message_arrived(mqtt::const_message_ptr msg)
{
	std::string topic = msg->get_topic();
	std::string data = msg->get_payload();
	int qos = msg->get_qos();
	int msgid = msg->get_msgId();

	std::stringstream sQos;
	sQos << qos;

	std::stringstream sMsgid;
	sMsgid << msgid;
	MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("MqttCallback : message_arrived<msgid-%1%><msg-%2%><topic-%3%><qos-%4%>")
		% sMsgid.str().c_str()
		% data.c_str()
		% topic.c_str()
		% sQos.str().c_str()).str());

	MqttServer::global().arrivedMessage(data, topic, msgid, qos);
}

void MqttCallback::delivery_complete(mqtt::delivery_token_ptr token)
{
	mqtt::const_message_ptr msg = token->get_message();
	MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("MqttCallback : delivery_complete<msg-%1%>")
		% msg->get_payload().c_str()).str());
}

void MqttCallback::connected(const std::string& cause)
{
	m_connected = true;

	MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("MqttCallback : The client connection to the broker(%1%) succeed")
		% MqttServer::global().brokerAddress()).str());

	if (m_cnxLost)
	{
		m_cnxLost = false;
		if(!MqttServer::global().cleanSession())
			return;
	}

	//get all topics
	MqttServer::global().callSubTopics() = MqttServer::global().subTopics();
	//subscribe to topics
	if (!MqttServer::global().callSubTopics().empty())
		MqttServer::global().subscribe();

	ModelConfig::Ptr model = MqttServer::global().connectedModel();
	if (model.get() != nullptr)
	{
		Event::Ptr evnt(new EventWriteVar(model, Equipment::Ptr()));
		MqttServer::global().queueDelayedPublish(evnt);
	}
}

void MqttCallback::on_failure(const mqtt::token& token)
{
	MqttServer::global().onMqttFailure(token);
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
		codeResponse = "Connection Refused, MQTT error[" + std::to_string(code) + "]";
		break;
	}
	return codeResponse;
}

///subscribe_listener
subscribe_listener::subscribe_listener()
{
}

void subscribe_listener::clean()
{
}

void subscribe_listener::on_failure(const mqtt::token& token)
{
	// subscribe_listener::on_failure
	std::ostringstream sError;
	sError << token.get_return_code();
	MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("subscribe_listener : on_failure<%1%>")
		% sError.str().c_str()).str());
}

void subscribe_listener::on_success(const mqtt::token& token)
{
	// subscribe_listener::on_success
	MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), "subscribe_listener : on_success");

	if (!MqttServer::global().callSubTopics().empty())
		MqttServer::global().subscribe();
}
}}