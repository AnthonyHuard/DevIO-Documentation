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

#include "ActionModemResponseParser.h"
#include "ActionModemResponseEcho.h"
#include "ActionModemResponseToken.h"
#include "ActionModemResponseLine.h"
#include "ActionModemResponseData.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionModemResponseParser

ActionModemResponseParser::ActionModemResponseParser()
	: m_subActionEcho( 0 )
	, m_subActionData( 0 )
	, m_delai( 0 )
{
}

void ActionModemResponseParser::clean()
{
	m_subActionEcho = 0;
	m_subActionData = 0;
	m_receivedData.erase();
	m_echoFilter.erase();
	m_delai = 0;
}

ActionResult ActionModemResponseParser::start()
{
	return waitForNewResponse();
}

void ActionModemResponseParser::startWaitingCommandResponse(const std::string & command, unsigned long delai)
{
	m_echoFilter = command;
	m_delai = delai;

	if ( m_subActionEcho )
		m_subActionEcho->startWaitingCommandResponse();
	else if ( m_subActionData )
		m_subActionData->startWaitingCommandResponse();
}

void ActionModemResponseParser::stopWaitingCommandResponse()
{
	m_echoFilter.erase();
	m_delai = 0;

	if ( m_subActionEcho )
		m_subActionEcho->stopWaitingCommandResponse();
	else if ( m_subActionData )
		m_subActionData->stopWaitingCommandResponse();
}

ActionResult ActionModemResponseParser::waitForNewResponse()
{
	m_lines.clear();

	m_subActionEcho = new ActionModemResponseEcho( m_receivedData, m_echoFilter, m_delai );

	return startSubAction(
		m_subActionEcho,
		this, &ActionModemResponseParser::subActionEchoCompleted
		);
}

ActionResult ActionModemResponseParser::subActionEchoCompleted(ActionResult subActionResult, ActionModemResponseEcho & subAction)
{
	m_subActionEcho = 0;

	if ( subActionResult == ActionResult::Failed )
	{
		if ( subAction.modemUnplugged() )
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::Unplugged ) );
		else
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::SyntaxError ) );
		return waitForNewResponse();
	}

	return startSubAction(
		new ActionModemResponseToken( m_receivedData, subAction.delaiExpired(), m_delai ),
		this, &ActionModemResponseParser::subActionFirstTokenCompleted
		);
}

ActionResult ActionModemResponseParser::subActionFirstTokenCompleted(ActionResult subActionResult, ActionModemResponseToken & subAction)
{
	if ( subActionResult == ActionResult::Failed )
	{
		if ( subAction.modemUnplugged() )
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::Unplugged ) );
		else
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::SyntaxError ) );
		return waitForNewResponse();
	}

	switch ( subAction.responseState() )
	{
		case Modem::RingDuration:
		case Modem::RingBreak:
		case Modem::Date:
		case Modem::Time:
		case Modem::Number:
		case Modem::Name:
		case Modem::Message:
		case Modem::SmsError:
		case Modem::SmsReceived:
		case Modem::SmsListItem:
		case Modem::GsmNumber:
		case Modem::GsmError:
		case Modem::IsdnNumber:
		{
			// Réponse de taille variable. Lire le reste de la ligne
			m_responseState = subAction.responseState();

			return startSubAction(
				new ActionModemResponseLine( m_receivedData ),
				this, &ActionModemResponseParser::subActionFirstLineCompleted
				);
		}

		case Modem::Connect:
		{
			// Passage du modem en mode données
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( subAction.responseState() ) );

			m_subActionData = new ActionModemResponseData( m_receivedData, m_delai );

			return startSubAction(
				m_subActionData,
				this, &ActionModemResponseParser::subActionDataCompleted
				);
		}

		default:
		{
			// Réponse complete
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( subAction.responseState() ) );
			return waitForNewResponse();
		}
	}
}

ActionResult ActionModemResponseParser::subActionFirstLineCompleted(ActionResult subActionResult, ActionModemResponseLine & subAction)
{
	if ( subActionResult == ActionResult::Failed )
	{
		if ( subAction.modemUnplugged() )
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::Unplugged ) );
		else
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::SyntaxError ) );
		return waitForNewResponse();
	}

	m_lines.push_back( subAction.line() );

	switch ( m_responseState )
	{
		case Modem::SmsReceived:
		{
			// Réponse non sollicitée sur une seule ligne
			m_receivedData.erase(0, 1); // Enlever le \r

			if ( !m_receivedData.empty() && m_receivedData[0] == '\n' )
				m_receivedData.erase(0, 1); // Enlever le \n

			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( m_responseState, m_lines ) );
			return waitForNewResponse();
		}

		case Modem::SmsListItem:
		{
			// Réponse sur plusieurs lignes
			m_receivedData.erase(0, 1); // Enlever le \r

			return startSubAction(
				new ActionModemResponseLine( m_receivedData ),
				this, &ActionModemResponseParser::subActionSmsListItemCompleted
				);
		}

		default:
		{
			// Réponse sur une seule ligne
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( m_responseState, m_lines ) );
			return waitForNewResponse();
		}
	}
}

ActionResult ActionModemResponseParser::subActionSmsListItemCompleted(ActionResult subActionResult, ActionModemResponseLine & subAction)
{
	if ( subActionResult == ActionResult::Failed )
	{
		if ( subAction.modemUnplugged() )
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::Unplugged ) );
		else
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::SyntaxError ) );
		return waitForNewResponse();
	}

	std::string line = subAction.line();
	if ( !line.empty() && line[0] == '\n' )
		line.erase(0, 1); // Enlever le \n

	m_lines.push_back( line );

	return startSubAction(
		new ActionModemResponseToken( m_receivedData ),
		this, &ActionModemResponseParser::subActionSmsListTokenCompleted
		);
}

ActionResult ActionModemResponseParser::subActionSmsListTokenCompleted(ActionResult subActionResult, ActionModemResponseToken & subAction)
{
	if ( subActionResult == ActionResult::Failed )
	{
		if ( subAction.modemUnplugged() )
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::Unplugged ) );
		else
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::SyntaxError ) );
		return waitForNewResponse();
	}

	switch ( subAction.responseState() )
	{
		case Modem::NegotiationProgress:
		{
			// Ignorer le token et en attendre un autre
			return startSubAction(
				new ActionModemResponseToken( m_receivedData ),
				this, &ActionModemResponseParser::subActionSmsListTokenCompleted
				);
		}

		case Modem::Ok:
		{
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( m_responseState, m_lines ) );
			return waitForNewResponse();
		}

		case Modem::SmsListItem:
		{
			return startSubAction(
				new ActionModemResponseLine( m_receivedData ),
				this, &ActionModemResponseParser::subActionFirstLineCompleted
				);
		}

		default:
		{
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::SyntaxError ) );
			return waitForNewResponse();
		}
	}
}

ActionResult ActionModemResponseParser::subActionDataCompleted(ActionResult subActionResult, ActionModemResponseData & subAction)
{
	// Passage du modem en mode commandes
	m_subActionData = 0;

	if ( subActionResult == ActionResult::Failed )
	{
		if ( subAction.modemUnplugged() )
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::Unplugged ) );
		else
			Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::SyntaxError ) );
		return waitForNewResponse();
	}

	Interface::global().eventManager.pushPriorityEvent( new EventModemResponse( Modem::Disconnected ) );
	return waitForNewResponse();
}


} }
