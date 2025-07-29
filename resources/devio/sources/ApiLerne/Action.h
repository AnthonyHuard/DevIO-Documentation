//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _Lerne_Action_h_
#define _Lerne_Action_h_

#include "DevIoKitMemory.h"
#include <string>



class Equipment;
class EventEndFunction;
class EventCnx;
class EventNotCnx;
class EventDcnx;
class EventIoCtrlState;
class EventTimerRetry;
class EventTimerRafraichis;
class EventTimerRadio;
class EventTimerCnxRadio;
class EventTimerStayALive;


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
		Action(Equipment & equipment);

		virtual std::string traceName() const = 0;
		virtual void clean() {};
		virtual Result start() = 0;
		virtual Result processEvent(const EventEndSubAction & event);
		virtual Result processEvent(const EventEndFunction & event) { return Completed; };
		virtual Result processEvent(const EventCnx & event) { return Completed; };
		virtual Result processEvent(const EventNotCnx & event) { return Completed; };
		virtual Result processEvent(const EventDcnx & event) { return Completed; };
		virtual Result processEvent(const EventIoCtrlState & event) { return Completed; };
		virtual Result processEvent(const EventTimerRetry & event) { return Completed; };
		virtual Result processEvent(const EventTimerRafraichis & event) { return Completed; };
		virtual Result processEvent(const EventTimerRadio & event) { return Completed; };
		virtual Result processEvent(const EventTimerCnxRadio & event) { return StillActive; };
		virtual Result processEvent(const EventTimerStayALive & event) { return Completed; };
		
		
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


#endif // _Lerne_Action_h_
