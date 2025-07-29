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

#ifndef _icmqtt_EventCbDeliveryComplete_h
#define _icmqtt_EventCbDeliveryComplete_h

#include "Event.h"
#include "TopicId.h"
#include "Topic.h"
namespace DevIO { namespace ICMqtt {

	class EventCbDeliveryComplete : public Event
	{
		public:
			EventCbDeliveryComplete( mqtt::delivery_token_ptr token);
			virtual void clean();

			mqtt::delivery_token_ptr m_token;
		protected:
			virtual void process();
	};

}}
#endif // _icmqtt_EventCbDeliveryComplete_h
