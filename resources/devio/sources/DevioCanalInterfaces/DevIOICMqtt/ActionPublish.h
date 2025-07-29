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

#ifndef _icmqtt_ActionPublish_h_
#define _icmqtt_ActionPublish_h_

#include "Action.h"
namespace DevIO { namespace ICMqtt {

	class ActionPublish : public Action
	{
		public:
			ActionPublish(Topic & topic, const std::string & topicName, const std::string & data);

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			virtual Result processEvent(const EventCbDeliveryComplete & event);
			virtual Result processEvent(const EventCbTopicListener & event);

		private:
			std::string m_topicName;
			std::string	m_data;
	};
}}

#endif // _icmqtt_ActionPublish_h_

