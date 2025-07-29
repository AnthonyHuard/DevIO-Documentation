//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "Action.h"
#include "WebDrv.h"
#include "EventTimerWebDrv.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICWebd {


// class Action

Action::Action(Webdavdrv & webdrv)
	: m_webdrv( webdrv )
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

void Action::cleanRecursively()
{
	if ( m_subAction.get() )
	{
		m_subAction->cleanRecursively();
	}

	clean();

	if (trace())
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -->WebDav drv (%s): Canceling %s") % m_webdrv.id % traceName();
}

void Action::traceStart() const
{
	if (trace())
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -->WebDav drv (%s): Begining %s") % m_webdrv.id % traceName();
}

void Action::traceEnd(Result result) const
{
	if ( result == Completed )
	{
		DevIOAnalyserClearError();
		if (trace())
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -->WebDav drv (%s): ending %s with success") % m_webdrv.id % traceName();
	}
	else // result == Failed
	{
		if (trace())
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n -->WebDav drv (%s): ending %s with error") % m_webdrv.id % traceName();
	}
}

Action::Result Action::processEvent(const EventEndSubAction & event)
{
	return event.result;
}

Action::Result Action::processEvent(const EventTimerWebDrv & event)
{
	/*DevIOAnalyserMsg( DevIO::kit::FormatedString("Socket(%s): timer event %s => close")
		% m_webdrv.id
		% (event.kind == EventTimerChannel::Activity ? "Activity" : "Session") );

	m_webdrv.close();*/

	return Completed;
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
		m_subAction->cleanRecursively();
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
