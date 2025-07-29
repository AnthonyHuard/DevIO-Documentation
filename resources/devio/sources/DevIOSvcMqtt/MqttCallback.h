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
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _svcm_MqttCallback_h
#define _svcm_MqttCallback_h

#include <memory>

//PAHO-MQTT
#include <mqtt/async_client.h>

namespace DevIO { namespace SvcMqtt {

		class MqttCallback : public virtual mqtt::callback,
			public virtual mqtt::iaction_listener
		{
			public:
				typedef std::shared_ptr<MqttCallback> Ptr;
				MqttCallback();

				bool connected() const { return m_connected; }
				bool connectionFailure() const { return m_failure; }
				static std::string mqttCodeToCodeResponse(int code);

			protected:
				// Callback for when the connection is lost.
				void connection_lost(const std::string& cause) override;

				// Callback for when delevery complete.
				void delivery_complete(mqtt::delivery_token_ptr token) override;

				// Callback for when the client is connected
				void connected(const std::string& cause) override;

				//This method is invoked when an action fails.
				void on_failure(const mqtt::token& ActionToken) override;

				//This method is invoked when an action has completed successfully.
				void on_success(const mqtt::token& ActionToken) {};

			private:
				bool m_connected;
				bool m_failure;
		};

		class delivery_listener : public virtual mqtt::iaction_listener
		{
			public:
				typedef std::shared_ptr<delivery_listener> Ptr;
				delivery_listener();

				bool deliveryFailure() const { return m_failure; }

			protected:
				//This method is invoked when an action fails.
				void on_failure(const mqtt::token& ActionToken) override;

				//This method is invoked when an action has completed successfully.
				void on_success(const mqtt::token& ActionToken) {};

			private:
				bool m_failure;
		};
	}
}
#endif // _svcm_MqttCallback_h

