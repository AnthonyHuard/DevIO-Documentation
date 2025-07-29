//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4786 4275 4503 )
#endif
#include "Interface.h"
#include "Action.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "DevIoKitMemory.h"
#include "EventTimerEquipment.h"

namespace DevIO { namespace IESQL {


// class Action

Action::Action(Equipment & equipment)
	: m_equipment( equipment )
{
}

Action::~Action()
{
}

Action::Result Action::doStart()
{
	traceStart();
	return start();
}

void Action::cleanSubAction()
{
	if ( m_subAction.get() )
	{
		m_subAction->cleanSubAction();
	}

	clean();

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): Canceling %s")
		% m_equipment.id
		% traceName();
}

void Action::traceStart() const
{
	m_equipment.stopInactivityTimer();
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): Beginning %s")
		% m_equipment.id
		% traceName();
}

void Action::traceEnd(Result result) const
{
	if ( result == Completed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): Ending %s with success")
			% m_equipment.id
			% traceName();
	}
	else // result == Failed
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Ending %s with error")
			% m_equipment.id
			% traceName();
	}
	m_equipment.startInactivityTimer();
}

Action::Result Action::processEvent(const EventEndSubAction & event)
{
	return event.result;
}


Action::Result Action::processEvent(const EventTimerEquipment & event) 
{
	return Completed; 
}

bool Action::checkEquipmentConnected()
{
	if ( m_equipment.connected() ) return true;

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) disconnected")
		% m_equipment.id;
	return false;
}

Action::Result Action::startSubAction(Action * pAction)
{
	Action::Ptr action(pAction);
	return startSubAction( action );
}

Action::Result Action::startSubAction(Action::Ptr action)
{
	if ( m_subAction.get() )
	{
		// La sous-action ne s'est pas terminée. On la nettoie avant de la remplacer.
		m_subAction->cleanSubAction();
	}

	m_subAction = action;

	// Démarrer la sous-action
	Result result = m_subAction->doStart();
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


// class EventEndSubAction

EventEndSubAction::EventEndSubAction(Action::Result aResult)
	: result( aResult )
{
}

} }
