//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_Action_h_
#define _icnull2_Action_h_

#include <DevIoKitMemory.h>
#include <string>

namespace DevIO { namespace ICNull2
{


	class SocketNull;
	class EventTimerSocketNull;
	class EventSocketNull;

	class EventEndSubAction;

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
			Action(SocketNull & socket);

			virtual std::string traceName() const = 0;
			virtual bool trace() const { return true; }
			virtual void clean() {};
			virtual Result start() = 0;
			virtual Result processEvent(const EventEndSubAction & event);
			virtual Result processEvent(const EventSocketNull & event) { return Failed; }
			virtual Result processEvent(const EventTimerSocketNull & event);

			Result startSubAction(Action * pAction);
			Result startSubAction(Action::Ptr action);

			SocketNull & m_socket;


		private:
			Action::Ptr m_subAction;
	};

	class EventEndSubAction
	{
		public:
			EventEndSubAction(Action::Result aResult);

			const Action::Result result;
	};

} }

#endif // _icsocket_Action_h_
