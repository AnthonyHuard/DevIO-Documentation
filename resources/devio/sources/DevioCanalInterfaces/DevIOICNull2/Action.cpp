//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifdef _MSC_VER
#pragma warning( disable : 4275 4251 4786 4503)
#endif


#include "Action.h"
#include "SocketNull.h"
#include "EventTimerSocketNull.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICNull2 {


// class Action

Action::Action(SocketNull & socket)
	: m_socket( socket )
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
		DevIOAnalyserMsg( DevIO::kit::FormatedString("SocketNull(%s): Canceling %s")
			% m_socket.id
			% traceName());
}

void Action::traceStart() const
{
	if (trace())
		DevIOAnalyserMsg( DevIO::kit::FormatedString("SocketNull(%s): Beginning %s")
			% m_socket.id
			% traceName());
}

void Action::traceEnd(Result result) const
{
	if ( result == Completed )
	{
		DevIOAnalyserClearError();
		if (trace())
			DevIOAnalyserMsg( DevIO::kit::FormatedString("SocketNull(%s): Ending %s with success")
				% m_socket.id
				% traceName());
	}
	else // result == Failed
	{
		if (trace())
			DevIOAnalyserMsg( DevIO::kit::FormatedString("SocketNull(%s): Ending %s with error")
				% m_socket.id
				% traceName());
	}
}

Action::Result Action::processEvent(const EventEndSubAction & event)
{
	return event.result;
}

Action::Result Action::processEvent(const EventTimerSocketNull & event)
{
	/*DevIOAnalyserMsg( DevIO::kit::FormatedString("Socket(%s): timer event %s => close")
		% m_socket.id
		% (event.kind == EventTimerChannel::Activity ? "Activity" : "Session") );

	m_socket.close();*/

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
