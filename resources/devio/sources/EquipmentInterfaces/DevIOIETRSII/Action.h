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

#ifndef _trsiiie_Action_h_
#define _trsiiie_Action_h_

#include "DevIoKitMemory.h"
#include <string>
#include "Eventchannel.h"
#include "EventRetry.h"

namespace DevIO { namespace TrsIIIE
{
	
	class Equipment;
	class EventTimerEquipment;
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

			void cleanSubAction();
			//Result test_test();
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

			virtual void keepAlive();

		protected:
			Action(Equipment & equipment);

			virtual std::string traceName() const = 0;
			virtual void clean() {};
			virtual Result start() = 0;
			virtual Result processEvent(const EventEndSubAction & event);
			virtual Result processEvent(const EventChannel & event) {return Completed;}
			virtual Result processEvent(const EventTimerEquipment & event){ return Completed;}
			virtual Result processEvent(const EventRetry & event){ return Completed;}

			bool checkEquipmentConnected();

			Result startSubAction(Action * pAction);
			Result startSubAction(Action::Ptr action);
			
			Equipment & m_equipment;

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

#endif // _trsiiie_Action_h_
