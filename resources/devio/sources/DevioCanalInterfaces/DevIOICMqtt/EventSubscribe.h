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

#ifndef _icmqtt_EventSubscribe_h
#define _icmqtt_EventSubscribe_h

#include "Event.h"
#include "MqttClient.h"

namespace DevIO { namespace ICMqtt {

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de souscription aux topics
	class EventSubscribe : public Event
	{
		public:
			EventSubscribe(const EventIncomingCallDestination::topicInfoList& topicInfoList, bool subscribe = false);
			virtual void clean();

		protected:
			virtual void process();

		private:
			EventIncomingCallDestination::topicInfoList m_topicInfoList;
			bool m_subscribe;
	};

}}
#endif // _icmqtt_EventSubscribe_h
