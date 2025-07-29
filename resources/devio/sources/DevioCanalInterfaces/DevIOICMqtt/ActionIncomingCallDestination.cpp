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

#include "ActionIncomingCallDestination.h"
#include "EventCbConnected.h"
#include "EventSubscribe.h"

namespace DevIO { namespace ICMqtt {

ActionIncomingCallDestination::ActionIncomingCallDestination(MqttClient & mqttClient, const EventIncomingCallDestination::topicInfoList& topicInfoList)
	: ActionMqttClient(mqttClient)
	, m_topicInfoList(topicInfoList)
{
}

std::string ActionIncomingCallDestination::traceName() const
{
	return "incoming call destination";
}

void ActionIncomingCallDestination::clean()
{
}

ActionMqttClient::Result ActionIncomingCallDestination::start()
{
	ActionMqttClient::Result result = m_mqttClient.Mqttconnect();

	if (result == ActionMqttClient::Failed)
		return Failed;

	return StillActive;
}

ActionMqttClient::Result ActionIncomingCallDestination::processEvent(const EventCbConnected & event)
{
	if (Interface::global().getTopics().empty())
		Interface::global().setTopics(m_topicInfoList);

	if (event.m_codeResult)
	{
		DevIOAnalyserMsg(DevIO::kit::FormatedString("The client connection to the broker(%s) succeed") % Interface::global().brokerAddress());
		Interface::global().eventManager.pushEvent(new EventSubscribe(m_topicInfoList));
		return Completed;
	}
	else
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("The client connection to the broker(%s) failed") % Interface::global().brokerAddress());
		Interface::global().subscribed(false);
	}
					
	return Failed;
}
}}