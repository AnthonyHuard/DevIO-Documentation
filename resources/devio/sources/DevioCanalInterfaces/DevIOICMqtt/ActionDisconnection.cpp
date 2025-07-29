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

#include "ActionDisconnection.h"
#include "EventCbRcnxListener.h"
#include "EventReconnection.h"

namespace DevIO { namespace ICMqtt {

ActionDisconnection::ActionDisconnection(MqttClient & mqttClient)
: ActionMqttClient(mqttClient)
{
}

std::string ActionDisconnection::traceName() const
{
	return "ActionDisconnection";
}

void ActionDisconnection::clean()
{
}

ActionMqttClient::Result ActionDisconnection::start()
{
	ActionMqttClient::Result result = m_mqttClient.Mqttdisconnect();

	if (result == ActionMqttClient::Failed)
		return Failed;

	return StillActive;
}
ActionMqttClient::Result ActionDisconnection::processEvent(const EventCbRcnxListener & event)
{
	if(!event.m_result)
		DevIOAnalyserError(DevIO::kit::FormatedString("The client disconnection from the broker(%s) failed") % Interface::global().brokerAddress());
	else
	{
		DevIOAnalyserMsg(DevIO::kit::FormatedString("The client disconnection from the broker(%s) succeed") % Interface::global().brokerAddress());

		Interface::global().eventManager.pushEvent(new EventReconnection());

		return Completed;
	}

	return Failed;
}

}}