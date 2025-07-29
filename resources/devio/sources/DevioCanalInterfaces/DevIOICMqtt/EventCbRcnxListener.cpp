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

#include "EventCbRcnxListener.h"

namespace DevIO { namespace ICMqtt {

//-----------------------------------------------------------------------------
// class EventCbRcnxListener
//-----------------------------------------------------------------------------

EventCbRcnxListener::EventCbRcnxListener(MqttClient & mqttClient, bool result)
: m_mqttClient(mqttClient)
, m_result(result)
{
}

void EventCbRcnxListener::clean()
{
}

void EventCbRcnxListener::process()
{
	m_mqttClient.processEvent(*this);
}

}}