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

#include "ActionModemResponseToken.h"
#include "EventReadResult.h"
#include "EventTimerModemResponse.h"
#include "interface.h"
#include "DevIOKitFormat.h"

namespace DevIO { namespace ICModem {


// class ActionModemResponseToken

ActionModemResponseToken::ActionModemResponseToken(std::string & receivedData)
	: m_receivedData( receivedData )
	, m_delaiExpired( false )
	, m_delai( 0 )
{
}

ActionModemResponseToken::ActionModemResponseToken(std::string & receivedData, bool delaiExpired, unsigned long delai)
	: m_receivedData( receivedData )
	, m_delaiExpired( delaiExpired )
	, m_delai( delai )
{
}

ActionResult ActionModemResponseToken::start()
{
	Interface::global().channel().modem.resetResponse();

	if ( m_receivedData.empty() && !m_delaiExpired && m_delai != 0 )
	{
		startTimerModemResponse( m_delai );
		return ActionResult::StillActive;
	}

	return parseData( m_receivedData.begin(), m_receivedData.end() );
}

ActionResult ActionModemResponseToken::processEventReadResult(EventReadResult & event)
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

ActionResult ActionModemResponseToken::processEventTimerModemResponse(EventTimerModemResponse & event)
{
	if ( !event.isGeneratedBy(m_timerModemResponse) )
		return ActionResult::StillActive;

	event.trace();
	return bestPartialMatch();
}

ActionResult ActionModemResponseToken::parseData(std::string::const_iterator first, std::string::const_iterator last)
{
	Channel & channel = Interface::global().channel();

	// Identifier le token
	while ( first != last )
	{
		if ( channel.modem.parseResponse( *first++ ) != Lexer::MatchResult::PartialMatch )
			break;
	}

	if ( channel.modem.responseResult() == Lexer::MatchResult::PartialMatch )
	{
		if ( m_delaiExpired )
			return bestPartialMatch();

		startTimerModemResponse( channel.modemResponseTimeout() );
		return ActionResult::StillActive;
	}

	if ( channel.modem.responseResult() == Lexer::MatchResult::DontMatch )
		return bestPartialMatch();

	// Enlever les data consommées de m_receivedData
	m_receivedData.erase( 0, channel.modem.matchedResponseToken().size() );

	m_responseState = channel.modem.matchedResponseState();
	traceInLog( DevIO::kit::FormatedString("Modem response: %s") % Modem::responseStateAsText(m_responseState) );

	return ActionResult::Completed;
}

ActionResult ActionModemResponseToken::bestPartialMatch()
{
	Channel & channel = Interface::global().channel();

	if ( channel.modem.bestPartialMatchedResponse( m_receivedData ) == Lexer::MatchResult::DontMatch )
	{
		// Vider m_receivedData
		m_receivedData.erase();

		traceInLog("Unknown modem response");
		return ActionResult::Failed;
	}

	// Enlever les data consommées de m_receivedData
	m_receivedData.erase( 0, channel.modem.matchedResponseToken().size() );

	m_responseState = channel.modem.matchedResponseState();
	traceInLog( DevIO::kit::FormatedString("Modem response: %s") % Modem::responseStateAsText(m_responseState) );

	return ActionResult::Completed;
}


} }
