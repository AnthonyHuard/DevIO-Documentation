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

#include "ActionSubscribe.h"
#include "Interface.h"
#include "EventCbTopicListener.h"

namespace DevIO { namespace ICMqtt {

ActionSubscribe::ActionSubscribe( Topic & topic, const std::string & equipmentInterfaceName)
	: Action(topic)
	, m_equipmentInterfaceName(equipmentInterfaceName)
{
}
std::string ActionSubscribe::traceName() const
{
	return "subscribe";
}
void ActionSubscribe::clean()
{
}
Action::Result ActionSubscribe::start()
{
	Action::Result result = m_topic.subscribe(m_equipmentInterfaceName);
	if(result == Failed)
		DevIOAnalyserError(DevIO::kit::FormatedString("Topic (%s) : failed subscription") % m_topic.id);

	return result;
}
Action::Result ActionSubscribe::processEvent(const EventCbTopicListener & event)
{
	if (event.onsuccess)
	{
		DevIOAnalyserMsg(DevIO::kit::FormatedString("Topic (%s) : successful subscription")% m_topic.id );
	}
	else
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("Topic (%s) : failed subscription")% m_topic.id );
		return Failed;
	}

	return Completed;
}
}}