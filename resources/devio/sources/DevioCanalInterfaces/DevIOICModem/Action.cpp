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
   #pragma warning( disable : 4275 4251 )
#endif

#include "Action.h"
#include "interface.h"
#include "Event.h"
#include "EventInitInterface.h"
#include "EventIncomingCallDestination.h"
#include "EventWaitCommEventResult.h"
#include "EventReadResult.h"
#include "EventWriteResult.h"
#include "EventComError.h"
#include "EventModemResponse.h"
#include "EventModemData.h"
#include "EventRestartModemResponseEcho.h"
#include "EventTimerModemResponse.h"
#include "EventTimerGeneralPurpose.h"
#include "DevIOKitFormat.h"

namespace DevIO { namespace ICModem {


// class Action

Action::Action()
	: m_parentAction( 0 )
{
}

void Action::trace(const std::string & text) const
{
	DevIOAnalyserMsg( const_cast<char *>( text.c_str() ) );
}

void Action::traceInLog(const std::string & text) const
{
	std::string prefixedText = "MSG: " + text;
	DevIOAnalyserLogWrite( const_cast<char *>( prefixedText.c_str() ) );
}

void Action::traceStarted() const
{
	trace( DevIO::kit::FormatedString("%s started") % traceFullName() );
}

void Action::traceEnded(ActionResult result) const
{
	if ( result == ActionResult::Completed )
	{
		trace( DevIO::kit::FormatedString("%s completed") % traceFullName() );
	}
	else // result == ActionResult::Failed
	{
		trace( DevIO::kit::FormatedString("%s failed") % traceFullName() );
	}
}

void Action::traceAborted() const
{
	trace( DevIO::kit::FormatedString("%s aborted") % traceFullName() );
}

std::string Action::traceFullName() const
{
	if ( m_parentAction )
		return m_parentAction->traceFullName() + "." + traceName();
	else
		return traceName();
}

void Action::cleanRecursively()
{
	if ( m_pendingSubAction )
	{
		m_pendingSubAction->subAction().cleanRecursively();
		m_pendingSubAction.reset();
	}

	traceAborted();
	clean();
}

ActionResult Action::processRecursively(EventDispatchable & event)
{
	if ( !m_pendingSubAction )
	{
		// Pas de sous-action en cours. L'action traite l'événement.
		return event.dispatch( *this );
	}

	// Poursuivre la sous-action
	ActionResult result = m_pendingSubAction->subAction().processRecursively( event );
	if ( result == ActionResult::StillActive )
	{
		// La sous-action se poursuivra à la réception du prochain évenement
		return ActionResult::StillActive;
	}
	else if ( result == ActionResult::Propagate )
	{
		// La sous-action n'a pas traité l'évenement. L'action traite l'événement.
		result = event.dispatch( *this );

		if ( result == ActionResult::Completed || result == ActionResult::Failed )
		{
			// L'action est terminée. Annuler la sous-action
			m_pendingSubAction->subAction().cleanRecursively();
			m_pendingSubAction.reset();
		}

		return result;
	}

	// La sous-action est terminée.
	PendingSubActionBase::Ptr completedSubAction = m_pendingSubAction;
	m_pendingSubAction.reset();
	completedSubAction->subAction().traceEnded( result );
	return completedSubAction->notifyCompletion( result );
}

ActionResult Action::startSubActionImpl(PendingSubActionBase * pendingSubAction)
{
	if ( m_pendingSubAction )
	{
		// La sous-action ne s'est pas terminée. On la nettoie avant de la remplacer.
		m_pendingSubAction->subAction().cleanRecursively();
	}

	m_pendingSubAction.reset( pendingSubAction );
	m_pendingSubAction->subAction().m_parentAction = this;

	// Démarrer la sous-action
	m_pendingSubAction->subAction().traceStarted();
	ActionResult result = m_pendingSubAction->subAction().start();
	if ( result == ActionResult::Propagate || result == ActionResult::StillActive )
	{
		// La sous-action se poursuivra à la réception du prochain évenement
		return result;
	}

	// La sous-action est terminée.
	PendingSubActionBase::Ptr completedSubAction = m_pendingSubAction;
	m_pendingSubAction.reset();
	completedSubAction->subAction().traceEnded( result );
	return completedSubAction->notifyCompletion( result );
}

ActionResult Action::processEventDispatchable(EventDispatchable & event)
{
	return ActionResult::Propagate;
}

ActionResult Action::processEventInitInterface(EventInitInterface & event)
{
	return processEventDispatchable( event );
}

ActionResult Action::processEventIncomingCallDestination(EventIncomingCallDestination & event)
{
	return processEventDispatchable( event );
}

ActionResult Action::processEventWaitCommEventResult(EventWaitCommEventResult & event)
{
	return processEventDispatchable( event );
}

ActionResult Action::processEventReadResult(EventReadResult & event)
{
	return processEventDispatchable( event );
}

ActionResult Action::processEventWriteResult(EventWriteResult & event)
{
	return processEventDispatchable( event );
}

ActionResult Action::processEventComError(EventComError & event)
{
	throw event.comError;
}

ActionResult Action::processEventModemResponse(EventModemResponse & event)
{
	return processEventDispatchable( event );
}

ActionResult Action::processEventModemData(EventModemData & event)
{
	return processEventDispatchable( event );
}

ActionResult Action::processEventRestartModemResponseEcho(EventRestartModemResponseEcho & event)
{
	return processEventDispatchable( event );
}

ActionResult Action::processEventTimerModemResponse(EventTimerModemResponse & event)
{
	return processEventDispatchable( event );
}

ActionResult Action::processEventTimerGeneralPurpose(EventTimerGeneralPurpose & event)
{
	return processEventDispatchable( event );
}


} }
