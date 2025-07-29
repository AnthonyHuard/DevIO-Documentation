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

#ifndef _icmqtt_MqttClient_h_
#define _icmqtt_MqttClient_h_

#include "stdafx.h"
#include "ActionMqttClient.h"
#include "MqttCallback.h"

namespace DevIO { namespace ICMqtt {

	class MqttClient
	{
		public:

			typedef DevIOSharedPtr< MqttClient> Ptr;
			typedef std::queue<ActionMqttClient::Ptr> ActionQueue;

			MqttClient();
			~MqttClient();

			ActionMqttClient::Result Mqttconnect();
			ActionMqttClient::Result Mqttdisconnect();

			void processEvent(const EventCbConnected & event);
			void processEvent(const EventCbRcnxListener & event);
			void startAction(ActionMqttClient * pAction);

			ActionQueue getAction();

		private:
			static void trace_callback(enum MQTTASYNC_TRACE_LEVELS level, char* message);

			void startNextAction();
			bool fileExists(std::string& fileName);

			e_DEVIO_Status m_status;
			ActionQueue m_actions;
			mqtt::async_client* m_client;
			MqttCallback::Ptr m_cb;
			reconnection_listener::Ptr m_cbrcnxListener;
			mqtt::connect_options_ptr m_connOptsPtr;
			mqtt::ssl_options_ptr m_sslopts;
	};
}}
#endif // _icmqtt_MqttClient_h_

