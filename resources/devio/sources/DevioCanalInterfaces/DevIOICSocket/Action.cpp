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
#include "Socket.h"
#include "EventTimerSocket.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {


// class Action
LONG Action::m_nextActionId = 0;

Action::Action(Socket & socket)
	: m_socket( socket )
{
	m_actionId = InterlockedIncrement(&m_nextActionId);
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
		Socket::AnalyserMsg(boost::format("Socket(%s): Canceling %s (aid: %s)")
			% m_socket.id
			% traceName()
			% m_actionId);
}

void Action::traceStart() const
{
	if (trace())
		Socket::AnalyserMsg(boost::format("Socket(%s): Beginning %s (aid: %s)")
			% m_socket.id
			% traceName()
			% m_actionId);
}

void Action::traceEnd(Result result) const
{
	if ( result == Completed )
	{
		DevIOAnalyserClearError();
		if (trace())
			Socket::AnalyserMsg(boost::format("Socket(%s): Ending %s with success (aid: %s)")
				% m_socket.id
				% traceName()
				% m_actionId);
	}
	else // result == Failed
	{
		if (trace())
			Socket::AnalyserMsg(boost::format("Socket(%s): Ending %s with error (aid: %s)")
				% m_socket.id
				% traceName()
				% m_actionId);
	}
}

Action::Result Action::processEvent(const EventEndSubAction & event)
{
	return event.result;
}
/*
Action::Result Action::processEvent(const EventTimerSocket & event)
{
	Socket::AnalyserMsg(boost::format("Socket(%s): timer event %s => close")
		% m_socket.id
		% (event.kind == EventTimerSocket::Activity ? "Activity" : "Session") );

	m_socket.close();

	return Failed;
}
*/
bool Action::checkSocketConnected()
{
	if ( m_socket.connected() ) return true;

	Socket::AnalyserError(boost::format("Socket(%s) disconnected")
		% m_socket.id);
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
