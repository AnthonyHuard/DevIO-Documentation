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
#include "EventCbDeliveryComplete.h"

namespace DevIO { namespace ICMqtt {

//-----------------------------------------------------------------------------
// class EventCbDeliveryComplete
//-----------------------------------------------------------------------------
EventCbDeliveryComplete::EventCbDeliveryComplete( mqtt::delivery_token_ptr token)
	: m_token(token)
{
}
void EventCbDeliveryComplete::clean()
{
}
void EventCbDeliveryComplete::process()
{
	mqtt::string_collection strCol= *m_token->get_topics().get();
	for (size_t i = 0; i < strCol.size(); i++)
	{
		TopicAutoErasePtr topic = Interface::global().mqttTopics.find(strCol[i],"Publish");
		if (!topic)
		{
			DevIOAnalyserError(DevIO::kit::FormatedString("EventCbDeliveryComplete : Topic(%s) not found") % strCol[i]);
			return;
		}

		topic->processEvent(*this);
	}
}

}}