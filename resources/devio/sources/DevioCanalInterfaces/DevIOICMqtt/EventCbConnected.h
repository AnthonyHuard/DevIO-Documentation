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

#ifndef _icmqtt_EventCbConnected_h
#define _icmqtt_EventCbConnected_h

#include "Event.h"
#include "MqttClient.h"

namespace DevIO { namespace ICMqtt {

	class EventCbConnected : public Event
	{
		public:
			EventCbConnected(MqttClient & mqttClient,bool codeResult);
			virtual void clean();

			bool m_codeResult;
		protected:
			virtual void process();

		private:
			MqttClient & m_mqttClient;
	};

}}
#endif // _icmqtt_EventCbConnected_h

