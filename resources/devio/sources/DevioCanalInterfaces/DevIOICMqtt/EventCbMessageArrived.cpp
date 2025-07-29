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
#include "EventCbMessageArrived.h"

namespace DevIO { namespace ICMqtt {

//-----------------------------------------------------------------------------
// class EventCbMessageArrived
//-----------------------------------------------------------------------------
EventCbMessageArrived::EventCbMessageArrived(const std::string& topicName, const std::string& data, const std::string& qos, int msgid)
	: m_topicName(topicName)
	, m_data(data)
	, m_msgid(msgid)
	, m_qos(qos)
{
}
void EventCbMessageArrived::clean()
{
}
void EventCbMessageArrived::process()
{
	TopicAutoErasePtr topic = Interface::global().mqttTopics.find(m_topicName,"Subscribe");
	if (!topic)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("EventCbMessageArrived : Topic(%s) not found") % m_topicName);
		return;
	}

	topic->getData(m_topicName, m_data, m_qos, m_msgid);
}

}}