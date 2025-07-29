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

#include "ActionModemExecCmd.h"
#include "EventModemCheckSms.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionModemExecCmd

ActionModemExecCmd::ActionModemExecCmd(const std::string & commandName, const std::string & command, ConnectErrorResponseMode connectErrorResponseMode)
	: m_commandName( commandName )
	, m_command( command )
	, m_delai( Interface::global().channel().modemResponseTimeout() )
	, m_connectErrorResponseMode( connectErrorResponseMode )
{
}

ActionModemExecCmd::ActionModemExecCmd(const std::string & commandName, const std::string & command, unsigned long delai, ConnectErrorResponseMode connectErrorResponseMode)
	: m_commandName( commandName )
	, m_command( command )
	, m_delai( delai )
	, m_connectErrorResponseMode( connectErrorResponseMode )
{
}

std::string ActionModemExecCmd::traceName() const
{
	return "ModemExecCmd[" + m_commandName + "]";
}

void ActionModemExecCmd::clean()
{
	Interface::global().channel().stopWaitingCommandResponse();
}

ActionResult ActionModemExecCmd::start()
{
	if ( m_command.find('\0') != std::string::npos )
	{
		traceInLog("!!!!! FATAL ERROR, CORRUPTED MEMORY !!!!!");
		*(char *)0 = 0; // Provoquer un crash pour générer un minidump et relancer le process
	}

	Channel & channel = Interface::global().channel();

	channel.write( m_command );
	channel.startWaitingCommandResponse( m_command, m_delai );
	return ActionResult::StillActive;
}

ActionResult ActionModemExecCmd::processEventModemResponse(EventModemResponse & event)
{
	Channel & channel = Interface::global().channel();

	switch ( event.responseState )
	{
		case Modem::NegotiationProgress:
		case Modem::Disconnected:
		{
			// Ignorer la réponse et en attendre une autre
			return ActionResult::StillActive;
		}

		case Modem::NoCarrier:
		case Modem::RingDuration:
		case Modem::RingBreak:
		case Modem::Date:
		case Modem::Time:
		case Modem::Name:
		case Modem::Message:
		case Modem::SingleRing:
		case Modem::DoubleRing:
		case Modem::TripleRing:
		{
			if ( m_connectErrorResponseMode == IgnoreConnectErrorResponse )
			{
				// Ignorer la réponse et en attendre une autre
				return ActionResult::StillActive;
			}
			else // m_connectErrorResponseMode == HandleConnectErrorResponse
			{
				return complete( event );
			}
		}

		case Modem::Ring:
		{
			if ( m_connectErrorResponseMode == IgnoreConnectErrorResponse )
			{
				channel.handleRing();

				// Ignorer la réponse et en attendre une autre
				return ActionResult::StillActive;
			}
			else // m_connectErrorResponseMode == HandleConnectErrorResponse
			{
				traceInLog("RingDansConnect");
				return complete( event );
			}
		}

		case Modem::Number:
		{
			if ( m_connectErrorResponseMode == IgnoreConnectErrorResponse )
			{
				channel.handleCallNumber( event.lines().front() );

				// Ignorer la réponse et en attendre une autre
				return ActionResult::StillActive;
			}
			else // m_connectErrorResponseMode == HandleConnectErrorResponse
			{
				return complete( event );
			}
		}

		case Modem::GsmNumber:
		{
			if ( m_connectErrorResponseMode == IgnoreConnectErrorResponse )
			{
				channel.handleGsmCallNumber( event.lines().front() );

				// Ignorer la réponse et en attendre une autre
				return ActionResult::StillActive;
			}
			else // m_connectErrorResponseMode == HandleConnectErrorResponse
			{
				return complete( event );
			}
		}

		case Modem::IsdnNumber:
		{
			if ( m_connectErrorResponseMode == IgnoreConnectErrorResponse )
			{
				channel.handleIsdnCallNumber( event.lines().front() );

				// Ignorer la réponse et en attendre une autre
				return ActionResult::StillActive;
			}
			else // m_connectErrorResponseMode == HandleConnectErrorResponse
			{
				traceInLog("RingDansConnect");
				return complete( event );
			}
		}

		case Modem::SmsReceived:
		{
			// Traiter le SMS plus tard
			Interface::global().eventManager.pushEvent( new EventModemCheckSms() );

			if ( m_connectErrorResponseMode == IgnoreConnectErrorResponse )
			{
				// Ignorer la réponse et en attendre une autre
				return ActionResult::StillActive;
			}
			else // m_connectErrorResponseMode == HandleConnectErrorResponse
			{
				return complete( event );
			}
		}

		case Modem::Unplugged:
		{
			channel.handleModemUnplugged();
			return fail();
		}
	}

	return complete( event );
}

ActionResult ActionModemExecCmd::complete(EventModemResponse & event)
{
	Channel & channel = Interface::global().channel();

	m_responseState = event.responseState;
	m_responseLines = event.lines();
	channel.stopWaitingCommandResponse();
	return ActionResult::Completed;
}

ActionResult ActionModemExecCmd::fail()
{
	Channel & channel = Interface::global().channel();

	channel.stopWaitingCommandResponse();
	return ActionResult::Failed;
}


} }
