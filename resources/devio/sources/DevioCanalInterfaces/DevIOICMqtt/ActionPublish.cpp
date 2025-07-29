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

#include "ActionPublish.h"
#include "EventCbTopicListener.h"

namespace DevIO { namespace ICMqtt {

ActionPublish::ActionPublish(Topic & topic, const std::string & topicName, const std::string & data)
	: Action(topic)
	, m_topicName(topicName)
	, m_data(data)
{
}

std::string ActionPublish::traceName() const
{
	return "publish";
}

void ActionPublish::clean()
{
}

Action::Result ActionPublish::start()
{
	Action::Result result = m_topic.sendData(m_topicName,m_data);
	if (result == Completed)
	{
		DevIOAnalyserMsg(DevIO::kit::FormatedString("Message delivered successfully to topic (%s)")% m_topic.id );

		m_topic.traceData(DEVIO_ANALYSER_SEND, m_topicName.c_str(), m_topic.id.callAddress.c_str(), m_data.c_str(), static_cast<USHORT>(m_data.size()));
	}
	else if (result == Failed)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("Message not delivered to topic (%s)") % m_topic.id);
	}

	return result;
}
Action::Result ActionPublish::processEvent(const EventCbDeliveryComplete & event)
{
	DevIOAnalyserMsg(DevIO::kit::FormatedString("Message delivered successfully to topic (%s)")% m_topic.id);
	
	m_topic.traceData(DEVIO_ANALYSER_SEND, m_topicName.c_str(), m_topic.id.callAddress.c_str(), m_data.c_str(), static_cast<USHORT>(m_data.size()));

	return Completed;
}
Action::Result ActionPublish::processEvent(const EventCbTopicListener & event)
{
	DevIOAnalyserError(DevIO::kit::FormatedString("Message not delivered to topic (%s)") % m_topic.id );

	return Failed;
}

}}