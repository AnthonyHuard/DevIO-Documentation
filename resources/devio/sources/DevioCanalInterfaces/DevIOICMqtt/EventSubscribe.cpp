// ---------------------------------------------------------------------------|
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

#include "Interface.h"
#include "EventSubscribe.h"
#include "ActionSubscribe.h"

namespace DevIO { namespace ICMqtt {

//-----------------------------------------------------------------------------
// class EventSubscribe
//-----------------------------------------------------------------------------
EventSubscribe::EventSubscribe(const EventIncomingCallDestination::topicInfoList& topicInfoList, bool subscribe)
	: m_topicInfoList(topicInfoList)
	, m_subscribe(subscribe)
{
}

void EventSubscribe::clean()
{
}

void EventSubscribe::process()
{
	DevIOAnalyserMsg(DevIO::kit::FormatedString("process EventSubscribe"));

	if (!m_topicInfoList.empty())
	{
		for(EventIncomingCallDestination::topicInfoList::iterator it = m_topicInfoList.begin();it!= m_topicInfoList.end();it++)
		{
			TopicId topicId(it->callAddress, it->name, "Subscribe",it->qos);
			TopicAutoErasePtr topic = Interface::global().mqttTopics.find(topicId);
			if (topic && (Interface::global().cleanSession() || m_subscribe))
			{
				topic->startAction(new ActionSubscribe(*topic, it->ieName));
			}
			else if (!topic)
			{
				topic = Interface::global().mqttTopics.findOrCreate(topicId);
				if (!topic)
				{
					DevIOAnalyserError(DevIO::kit::FormatedString("topic(%s): Error") % topicId);
					return;
				}

				topic->startAction(new ActionSubscribe(*topic, it->ieName));
			}
		}
	}
	else
		DevIOAnalyserError(DevIO::kit::FormatedString("topics list empty"));
}
}}