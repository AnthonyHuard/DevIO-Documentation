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

#ifndef _icmqtt_ActionIncomingCallDestination_h_
#define _icmqtt_ActionIncomingCallDestination_h_

#include "stdafx.h"
#include "Interface.h"
#include "ActionMqttClient.h"

namespace DevIO { namespace ICMqtt{

	class ActionIncomingCallDestination : public ActionMqttClient
	{
		public:
			ActionIncomingCallDestination(MqttClient & mqttClient, const EventIncomingCallDestination::topicInfoList& topicInfoList);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventCbConnected & event);

		private:
			EventIncomingCallDestination::topicInfoList m_topicInfoList;
	};

}}
#endif // _icmqtt_ActionIncomingCallDestination_h_
