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

#ifndef _icmqtt_Action_h_
#define _icmqtt_Action_h_

#include "stdafx.h"

namespace DevIO { namespace ICMqtt
{

	class EventEndSubAction;
	class Topic;
	class EventCbMessageArrived;
	class EventCbDeliveryComplete;
	class EventCbTopicListener;

	class Action
	{
		public:
			typedef DevIOSharedPtr<Action> Ptr;

			enum Result
			{
				StillActive,
				Completed,
				Failed
			};

			virtual ~Action();

			Result doStart();

			void cleanRecursively();

			void traceStart() const;
			void traceEnd(Result result) const;

			template<class Event>
			Result processEventBySubAction(const Event & event)
			{
				if ( !m_subAction.get() )
				{
					// Pas de sous-action en cours. L'action traite l'événement.
					return processEvent( event );
				}

				// Poursuivre la sous-action
				Result result = m_subAction->processEventBySubAction( event );
				if ( result == StillActive )
				{
					// La sous-action se poursuivra à la réception du prochain évenement
					return StillActive;
				}

				// La sous-action est terminée.
				m_subAction->traceEnd( result );
				m_subAction.reset();

				EventEndSubAction endSubAction( result );
				return processEvent( endSubAction );
			}

		protected:

			Action(Topic & topic);

			virtual std::string traceName() const = 0;
			virtual bool trace() const { return true; }
			virtual void clean() {};
			virtual Result start() = 0;
			virtual Result processEvent(const EventEndSubAction & event);
			virtual Result processEvent(const EventCbMessageArrived & event) { return Failed;  }
			virtual Result processEvent(const EventCbDeliveryComplete & event) { return Failed;}
			virtual Result processEvent(const EventCbTopicListener & event) { return Failed; }

			Result startSubAction(Action * pAction);
			Result startSubAction(Action::Ptr action);

			Topic & m_topic;

		private:
			Action::Ptr m_subAction;
	};

	class EventEndSubAction
	{
		public:
			EventEndSubAction(Action::Result aResult);

			const Action::Result result;
	};
}}

#endif