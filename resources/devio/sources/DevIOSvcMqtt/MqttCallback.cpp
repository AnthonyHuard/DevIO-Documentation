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
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning (disable: 4275)

#include "MqttCallback.h"
#include "SvcMqtt.h"

namespace DevIO { namespace SvcMqtt {

///class MqttCallback
MqttCallback::MqttCallback()
	: m_connected(false)
	, m_failure(false)
{
}

void MqttCallback::connection_lost(const std::string& cause)
{
	m_connected = false;
	std::string msg_cause = cause.empty() ? "" : "<" + cause + ">";
	SvcMqtt::global().logMessage((boost::format("MqttCallback : connection_lost %1%") % msg_cause.c_str()).str());
}

void MqttCallback::delivery_complete(mqtt::delivery_token_ptr token)
{
	mqtt::const_message_ptr msg = token->get_message();
	//SvcMqtt::global().logMessage((boost::format("MqttCallback : delivery_complete<msg-%1%>")
	//	% msg->get_payload().c_str()).str());
}

void MqttCallback::connected(const std::string& cause)
{
	if (m_failure) { m_failure = false; }
	m_connected = true;
	SvcMqtt::global().logMessage((boost::format("MqttCallback : the client connection to the broker(%1%) succeed")
		% SvcMqtt::global().hostName()).str());
}

void MqttCallback::on_failure(const mqtt::token& token)
{
	m_failure = true;
	std::string s_error = MqttCallback::mqttCodeToCodeResponse(token.get_return_code());
	SvcMqtt::global().logMessage((boost::format("MqttCallback : the client connection to the broker(%1%) failed <error-%2%>")
		% SvcMqtt::global().hostName()
		% s_error.c_str()).str());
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
///delivery_listener
delivery_listener::delivery_listener()
	: m_failure(false)
{
}
void delivery_listener::on_failure(const mqtt::token& token)
{
	m_failure = true;
	SvcMqtt::global().logMessage((boost::format("MqttCallback : delivery_failed")
		% SvcMqtt::global().hostName()).str());
}
}}