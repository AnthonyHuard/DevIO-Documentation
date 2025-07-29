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

#include "ActionModemResponseEcho.h"
#include "EventReadResult.h"
#include "EventRestartModemResponseEcho.h"
#include "EventTimerModemResponse.h"
#include "interface.h"
#include "DevIOKitFormat.h"

namespace DevIO { namespace ICModem {


// class ActionModemResponseEcho

ActionModemResponseEcho::ActionModemResponseEcho(std::string & receivedData, std::string & echoFilter, unsigned long & delai)
	: m_receivedData( receivedData )
	, m_echoFilter( echoFilter )
	, m_delai( delai )
	, m_needRestart( false )
	, m_delaiExpired( false )
{
}

ActionResult ActionModemResponseEcho::start()
{
	m_echoLexer.setToken( m_echoFilter );

	if ( m_receivedData.empty() )
	{
		if ( !m_echoFilter.empty() )
			startTimerModemResponse( m_delai );
		else if ( m_timerModemResponse.isRunning() )
			stopTimerModemResponse();

		return ActionResult::StillActive;
	}

	return parseData( m_receivedData.begin(), m_receivedData.end() );
}

ActionResult ActionModemResponseEcho::processEventReadResult(EventReadResult & event)
{
	detectModemUnplugged(event.eventMask);

	if ( event.comErrors || m_modemUnplugged )
	{
		// Vider m_receivedData
		m_receivedData.erase();

		return ActionResult::Failed;
	}

	if ( event.data.empty() )
		return ActionResult::StillActive;

	m_receivedData += event.data;

	return parseData( event.data.begin(), event.data.end() );
}

ActionResult ActionModemResponseEcho::processEventRestartModemResponseEcho(EventRestartModemResponseEcho & event)
{
	if ( m_needRestart )
	{
		m_needRestart = false;
		return start();
	}

	return ActionResult::StillActive;
}

ActionResult ActionModemResponseEcho::processEventTimerModemResponse(EventTimerModemResponse & event)
{
	if ( !event.isGeneratedBy(m_timerModemResponse) )
		return ActionResult::StillActive;

	event.trace();
	m_delaiExpired = true;

	return ActionResult::Completed;
}

void ActionModemResponseEcho::startWaitingCommandResponse()
{
	m_needRestart = true;
	Interface::global().eventManager.pushPriorityEvent( new EventRestartModemResponseEcho() );
}

void ActionModemResponseEcho::stopWaitingCommandResponse()
{
	m_needRestart = true;
	Interface::global().eventManager.pushPriorityEvent( new EventRestartModemResponseEcho() );
}

ActionResult ActionModemResponseEcho::parseData(std::string::const_iterator first, std::string::const_iterator last)
{
	// Identifier l'echo
	while ( first != last )
	{
		if ( m_echoLexer.parse( *first++ ) != Lexer::MatchResult::PartialMatch )
			break;
	}

	if ( m_echoLexer.result() == Lexer::MatchResult::PartialMatch )
	{
		startTimerModemResponse( Interface::global().channel().modemResponseTimeout() );
		return ActionResult::StillActive;
	}

	if ( m_echoLexer.result() == Lexer::MatchResult::DontMatch )
		return ActionResult::Completed;

	// Enlever les data consommées de m_receivedData
	m_receivedData.erase( 0, m_echoLexer.token().size() );

	return ActionResult::Completed;
}


} }
