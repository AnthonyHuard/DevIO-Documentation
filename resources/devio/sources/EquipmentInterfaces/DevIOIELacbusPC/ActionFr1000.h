//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _LacbusPC_ActionFr1000_h_
#define _LacbusPC_ActionFr1000_h_

#include <string>

namespace DevIO { namespace LacbusPCIE
{

	class DevIOFR1000;
	class EventEndSubAction;
	class EventTimer;
	class EventOnConnected;
	class EventOnChannelCreated;
	class EventReceived;

	class ActionFr1000
	{
		public:
			typedef DevIOSharedPtr<ActionFr1000> Ptr;

			enum Result
			{
				StillActive,
				Completed,
				Failed
			};

			virtual ~ActionFr1000();

			Result doStart();

			void cleanSubAction();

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
			ActionFr1000(DevIOFR1000 & fr1000);

			virtual std::string traceName() const = 0;
			virtual void clean() {};
			virtual Result start() = 0;
			virtual Result processEvent(const EventEndSubAction & event);
			virtual Result processEvent(const EventTimer & event) { return Completed; };
			virtual Result processEvent(const EventOnConnected & event) { return Completed; };
			virtual Result processEvent(const EventOnChannelCreated & event) { return Completed; };
			virtual Result processEvent(const EventReceived & event) { return Completed; };
			bool checkEquipmentConnected();
			Result startSubAction(ActionFr1000 * pAction);
			Result startSubAction(ActionFr1000::Ptr action);

			DevIOFR1000 & m_fr1000;

		private:
			ActionFr1000::Ptr m_subAction;
	};

	class EventEndSubAction
	{
		public:
			EventEndSubAction(ActionFr1000::Result aResult);

			const ActionFr1000::Result result;
	};

} }

#endif // _Lsw_Action_h_
