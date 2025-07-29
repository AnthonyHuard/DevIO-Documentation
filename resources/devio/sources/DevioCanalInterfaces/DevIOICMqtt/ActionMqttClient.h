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

#ifndef _icmqtt_ActionMqttClient_h_
#define _icmqtt_ActionMqttClient_h_

#include "stdafx.h"

namespace DevIO { namespace ICMqtt {

	class EventEndSubActionMqttClient;
	class MqttClient;
	class EventCbConnected;
	class EventCbRcnxListener;
		
	class ActionMqttClient
	{
		public:
			typedef DevIOSharedPtr<ActionMqttClient> Ptr;

			enum Result
			{
				StillActive,
				Completed,
				Failed
			};

			virtual ~ActionMqttClient();

			Result doStart();

			void cleanRecursively();

			void traceStart() const;
			void traceEnd(Result result) const;

			template<class Event>
			Result processEventBySubAction(const Event & event)
			{
				if (!m_subAction.get())
				{
					// Pas de sous-action en cours. L'action traite l'événement.
					return processEvent(event);
				}

				// Poursuivre la sous-action
				Result result = m_subAction->processEventBySubAction(event);
				if (result == StillActive)
				{
					// La sous-action se poursuivra à la réception du prochain évenement
					return StillActive;
				}

				// La sous-action est terminée.
				m_subAction->traceEnd(result);
				m_subAction.reset();

				EventEndSubActionMqttClient endSubAction(result);
				return processEvent(endSubAction);
			}

		protected:

			ActionMqttClient(MqttClient & mqttClient);

			virtual std::string traceName() const = 0;
			virtual bool trace() const { return true; }
			virtual void clean() {};
			virtual Result start() = 0;
			virtual Result processEvent(const EventEndSubActionMqttClient & event);
			virtual Result processEvent(const EventCbConnected & event) { return Failed; }
			virtual Result processEvent(const EventCbRcnxListener & event) { return Failed; }

			Result startSubAction(ActionMqttClient * pAction);
			Result startSubAction(ActionMqttClient::Ptr action);

			MqttClient & m_mqttClient;

		private:
			ActionMqttClient::Ptr m_subAction;
	};

	class EventEndSubActionMqttClient
	{
		public:
			EventEndSubActionMqttClient(ActionMqttClient::Result aResult);
			const ActionMqttClient::Result result;
	};
}}
#endif
