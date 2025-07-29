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

#ifndef _mopcs_MqttCallback_h
#define _mopcs_MqttCallback_h

#include "Event.h"


//PAHO-MQTT
#include <mqtt/async_client.h>

namespace DevIO { namespace MqttServer {

	class MqttCallback : public virtual mqtt::callback,
		public virtual mqtt::iaction_listener
	{
		public:
			typedef std::shared_ptr<MqttCallback> Ptr;

			MqttCallback();
			virtual void clean();

			bool connected() const { return m_connected;  }

			static std::string mqttCodeToCodeResponse(int code);

		protected:
			// Callback for when the connection is lost.
			void connection_lost(const std::string& cause) override;

			// Callback for when a message arrives.
			void message_arrived(mqtt::const_message_ptr msg) override;

			// Callback for when delevery complete.
			void delivery_complete(mqtt::delivery_token_ptr token) override;

			// Callback for when the client is connected
			void connected(const std::string& cause) override;

			//This method is invoked when an action fails.
			void on_failure(const mqtt::token& ActionToken) override;

			//This method is invoked when an action has completed successfully.
			void on_success(const mqtt::token& ActionToken) {};

		private:
			bool m_cnxLost;
			bool m_connected;
	};

	class subscribe_listener : public virtual mqtt::iaction_listener
	{
		public:
			typedef std::shared_ptr<subscribe_listener> Ptr;

			subscribe_listener();
			virtual void clean();

		protected:
			//This method is invoked when an action fails.
			void on_failure(const mqtt::token& ActionToken) override;

			//This method is invoked when an action has completed successfully.
			void on_success(const mqtt::token& ActionToken) override;
	};
}}
#endif // _mopcs_MqttCallback_h
