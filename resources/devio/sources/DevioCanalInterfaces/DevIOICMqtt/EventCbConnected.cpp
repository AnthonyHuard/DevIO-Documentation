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

#include "EventCbConnected.h"

namespace DevIO { namespace ICMqtt {

//-----------------------------------------------------------------------------
// class EventCbConnected
//-----------------------------------------------------------------------------

EventCbConnected::EventCbConnected(MqttClient & mqttClient, bool codeResult)
	: m_mqttClient(mqttClient)
	, m_codeResult(codeResult)
{
}

void EventCbConnected::clean()
{
}

void EventCbConnected::process()
{
	m_mqttClient.processEvent(*this);
}
}}
