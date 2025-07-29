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

#ifndef _icmqtt_EventCbTopicListener_h
#define _icmqtt_EventCbTopicListener_h

#include "Event.h"
#include "TopicId.h"
#include "Topic.h"
namespace DevIO { namespace ICMqtt {

	class EventCbTopicListener : public Event
	{
		public:
			EventCbTopicListener(Topic& topic, bool OnSuccess);
			virtual void clean();

			bool onsuccess;
		protected:
			virtual void process();

		private:
			Topic & m_topic;
		};
	}
}
#endif // _icmqtt_EventCbTopicListener_h
