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
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "EventReconnection.h"
#include "Interface.h"
#include "MqttClient.h"
#include "ActionIncomingCallDestination.h"

namespace DevIO { namespace ICMqtt {

//-----------------------------------------------------------------------------
// class EventReconnection
//-----------------------------------------------------------------------------
EventReconnection::EventReconnection()
{
}

void EventReconnection::clean()
{
}

void EventReconnection::process()
{
	Interface::global().mqttclients.startAction(new ActionIncomingCallDestination(Interface::global().mqttclients, Interface::global().getTopics()));
}

}}