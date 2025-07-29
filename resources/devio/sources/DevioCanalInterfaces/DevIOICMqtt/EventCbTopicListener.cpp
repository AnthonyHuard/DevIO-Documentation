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
#include "EventCbTopicListener.h"

namespace DevIO { namespace ICMqtt {

//-----------------------------------------------------------------------------
// class EventCbTopicListener
//-----------------------------------------------------------------------------
EventCbTopicListener::EventCbTopicListener(Topic& topic,bool OnSuccess)
	: m_topic(topic)
	, onsuccess(OnSuccess)
{
}

void EventCbTopicListener::clean()
{
}

void EventCbTopicListener::process()
{
	m_topic.processEvent(*this);
}

}}