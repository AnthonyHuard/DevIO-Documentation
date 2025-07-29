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

#include "ActionModemExecCmdList.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionModemExecCmdList

ActionModemExecCmdList::ActionModemExecCmdList(
	const std::string & commandsName,
	const Modem::Commands & commands,
	ActionModemExecCmd::ConnectErrorResponseMode connectErrorResponseMode
	)
	: m_commandsName( commandsName )
	, m_currentCommandIt( commands.begin() )
	, m_lastCommandIt( commands.end() )
	, m_delai( Interface::global().channel().modemResponseTimeout() )
	, m_connectErrorResponseMode( connectErrorResponseMode )
	, m_lastResponseState( Modem::Ok )
{
}

ActionModemExecCmdList::ActionModemExecCmdList(
	const std::string & commandsName,
	const Modem::Commands & commands,
	unsigned long delai,
	ActionModemExecCmd::ConnectErrorResponseMode connectErrorResponseMode
	)
	: m_commandsName( commandsName )
	, m_currentCommandIt( commands.begin() )
	, m_lastCommandIt( commands.end() )
	, m_delai( delai )
	, m_connectErrorResponseMode( connectErrorResponseMode )
	, m_lastResponseState( Modem::Ok )
{
}

std::string ActionModemExecCmdList::traceName() const
{
	return "ModemExecCmdList[" + m_commandsName + "]";
}

ActionResult ActionModemExecCmdList::start()
{
	if ( m_currentCommandIt == m_lastCommandIt )
	{
		return ActionResult::Completed;
	}

	return sendCurrentCommand();
}

ActionResult ActionModemExecCmdList::sendCurrentCommand()
{
	return startSubAction(
		new ActionModemExecCmd( m_currentCommandIt->first, m_currentCommandIt->second, m_delai, m_connectErrorResponseMode ),
		this, &ActionModemExecCmdList::subActionModemExecCmdCompleted
		);
}

ActionResult ActionModemExecCmdList::subActionModemExecCmdCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction)
{
	if ( subActionResult == ActionResult::Failed )
		return ActionResult::Failed;

	m_lastResponseState = subAction.responseState();

	++m_currentCommandIt;

	if ( m_currentCommandIt == m_lastCommandIt )
	{
		// On ne teste pas le responseState de la dernière commande.
		// C'est l'appelant qui en a la responsabilité.
		return ActionResult::Completed;
	}

	// Le responseState de toutes les commandes sauf la dernière doit être Modem::Ok.
	if ( m_lastResponseState != Modem::Ok )
	{
		Interface::global().channel().setStatus( DEVIO_NO_OK );
		return ActionResult::Failed;
	}

	return sendCurrentCommand();
}


} }
