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
#ifndef _icmqtt_Topic_h_
#define _icmqtt_Topic_h_

#include "TopicId.h"
#include "Action.h"
#include "MqttCallback.h"

namespace DevIO { namespace ICMqtt {

	class Topic
	{

		public:
			typedef DevIOSharedPtr<Topic> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;
			typedef std::vector<std::string> topicsVect;

			Topic(const TopicId & aId);
			~Topic();

			void processEvent(const EventCbMessageArrived & event);
			void processEvent(const EventCbDeliveryComplete & event);
			void processEvent(const EventCbTopicListener & event);

			void startAction(Action * pAction);
			void traceData(int line, const char * topic, const char *callAddress, const char *data, USHORT nb,const std::string& msgid = "");
			bool isUnneeded() const;

			bool getQos(const std::string& qos, unsigned short& usQos);
			
			Action::Result sendData(const std::string& topic, const std::string& msgData);
			Action::Result subscribe(const std::string destination);
			void getData(const std::string& topic, const std::string& msgData, const std::string& qos, int msgid);
			void sendAck(const std::string &msgid, const std::string &qos, const std::string& ackMsg);

			const TopicId id;

		private:
			void startNextAction();
			ActionQueue m_actions;
			std::string m_equipmentInterfaceName;
			delivery_listener::Ptr m_cbPubListener;
			subscribe_listener::Ptr m_cbSubListener;
	};
}}

#endif // _icmqtt_Topic_h_
