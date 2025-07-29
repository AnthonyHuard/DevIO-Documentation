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

#ifndef _icmqtt_MqttCallback_h
#define _icmqtt_MqttCallback_h

#include "Event.h"

namespace DevIO { namespace ICMqtt {

		class MqttClient;
		class Topic;
		class MqttCallback : public virtual mqtt::callback, 
			public virtual mqtt::iaction_listener
		{
			public:
				typedef boost::shared_ptr<MqttCallback> Ptr;

				MqttCallback(MqttClient & mqttClient);
				virtual void clean();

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

				std::string mqttCodeToCodeResponse(int code);
				std::string s_qos(int qos);

				bool connectionLost() { return m_connectionLost; }
				void connectionLost(bool lost) { m_connectionLost = lost; }

			private:
				MqttClient & m_mqttClient;
				bool m_connectionLost;
		};

		class delivery_listener : public virtual mqtt::iaction_listener
		{
			public:
				typedef boost::shared_ptr<delivery_listener> Ptr;

				delivery_listener(Topic & topic);
				virtual void clean();

			protected:
				//This method is invoked when an action fails.
				void on_failure(const mqtt::token& ActionToken) override;

				//This method is invoked when an action has completed successfully.
				void on_success(const mqtt::token& ActionToken) {};

			private:
				Topic & m_topic;

		};

		class subscribe_listener : public virtual mqtt::iaction_listener
		{
			public:
				typedef boost::shared_ptr<subscribe_listener> Ptr;

				subscribe_listener(Topic & topic);
				virtual void clean();

			protected:
				//This method is invoked when an action fails.
				void on_failure(const mqtt::token& ActionToken) override;

				//This method is invoked when an action has completed successfully.
				void on_success(const mqtt::token& ActionToken) override;

			private:
				Topic & m_topic;
		};

		class reconnection_listener : public virtual mqtt::iaction_listener
		{
		public:
			typedef boost::shared_ptr<reconnection_listener> Ptr;

			reconnection_listener(MqttClient & mqttClient);
			virtual void clean();

		protected:
			//This method is invoked when an action fails.
			void on_failure(const mqtt::token& ActionToken) override;

			//This method is invoked when an action has completed successfully.
			void on_success(const mqtt::token& ActionToken) override;

		private:
			MqttClient & m_mqttClient;
		};
	}
}
#endif // _icmqtt_MqttCallback_h
