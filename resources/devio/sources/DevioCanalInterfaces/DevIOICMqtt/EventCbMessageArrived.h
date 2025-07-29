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
#ifndef _icmqtt_EventCbMessageArrived_h
#define _icmqtt_EventCbMessageArrived_h

#include "Event.h"
#include "TopicId.h"
#include "Topic.h"

namespace DevIO { namespace ICMqtt {

	class EventCbMessageArrived : public Event
	{
	public:

		EventCbMessageArrived(const std::string& topicName, const std::string& data, const std::string& qos, int msgid);
		virtual void clean();

		std::string m_topicName;
		std::string m_data;
		std::string m_qos;
		int m_msgid;
	protected:
		virtual void process();

	};

}}
#endif // _icmqtt_EventCbMessageArrived_h