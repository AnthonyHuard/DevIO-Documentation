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

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h" 
#include "ActionFr1000.h"
#include "Fr1000.h"

namespace DevIO { namespace LacbusPCIE {


// class ActionFr1000

ActionFr1000::ActionFr1000(DevIOFR1000 & fr1000 )
	: m_fr1000( fr1000 )
{
}

ActionFr1000::~ActionFr1000()
{
}

ActionFr1000::Result ActionFr1000::doStart()
{
	traceStart();
	return start();
}

void ActionFr1000::cleanSubAction()
{
	if ( m_subAction.get() )
	{
		m_subAction->cleanSubAction();
	}

	clean();

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n FR1000(%d): Canceling %s")
		% m_fr1000.m_numFR1000
		% traceName();
}

void ActionFr1000::traceStart() const
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n FR1000(%d): Beginning %s")
		% m_fr1000.m_numFR1000
		% traceName();
}

void ActionFr1000::traceEnd(Result result) const
{
	if ( result == Completed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n FR1000(%d): Ending %s with success")
			% m_fr1000.m_numFR1000
			% traceName();
	}
	else // result == Failed
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n FR1000(%d): Ending %s with error")
			% m_fr1000.m_numFR1000
			% traceName();
	}
}

ActionFr1000::Result ActionFr1000::processEvent(const EventEndSubAction & event)
{
	return event.result;
}

bool ActionFr1000::checkEquipmentConnected()
{
	if ( vortex_connection_is_ok(m_fr1000.connection, axl_false) ) return true;

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n FR1000(%d): disconnected")
		% m_fr1000.m_numFR1000;
	return false;
}

ActionFr1000::Result ActionFr1000::startSubAction(ActionFr1000 * pAction)
{
	ActionFr1000::Ptr action(pAction);
	return startSubAction( action );
}

ActionFr1000::Result ActionFr1000::startSubAction(ActionFr1000::Ptr action)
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

EventEndSubAction::EventEndSubAction(ActionFr1000::Result aResult)
	: result( aResult )
{
}

} }
