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

#ifndef _icmqtt_ActionSubscribe_h_
#define _icmqtt_ActionSubscribe_h_

#include "Action.h"
#include "MqttClient.h"

namespace DevIO { namespace ICMqtt {

	class ActionSubscribe : public Action
	{
		public:
			ActionSubscribe(Topic & topic, const std::string & equipmentInterfaceName);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			virtual Result processEvent(const EventCbTopicListener & event);

		private:
			std::string m_equipmentInterfaceName;
	};
}}

#endif // _icmqtt_ActionSubscribe_h_
