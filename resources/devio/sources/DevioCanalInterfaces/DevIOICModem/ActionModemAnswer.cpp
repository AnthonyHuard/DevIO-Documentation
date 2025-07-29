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

#include "ActionModemAnswer.h"
#include "ActionModemExecCmdList.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionModemAnswer

ActionResult ActionModemAnswer::start()
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() != Channel::Disconnected )
		return ActionResult::Failed;

	if ( channel.ringExpired() )
		return ActionResult::Failed;

	return startSubAction(
		new ActionModemExecCmdList( "Answer", channel.modem.answerCommands(), channel.modem.properties().callSetupFailTimeout * 1000, ActionModemExecCmd::HandleConnectErrorResponse ),
		this, &ActionModemAnswer::subActionAnswerCommandsCompleted
		);
}

ActionResult ActionModemAnswer::subActionAnswerCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return fail();

	if ( subAction.lastResponseState() != Modem::Connect )
	{
		switch ( subAction.lastResponseState() )
		{
			case Modem::NoCarrier:		channel.setStatus( DEVIO_NO_CARRIER ); break;
			case Modem::NoDialtone:		channel.setStatus( DEVIO_NO_DIAL_TONE ); break;
			case Modem::Busy:			channel.setStatus( DEVIO_LINE_BUSY ); break;
			case Modem::NoAnswer:		channel.setStatus( DEVIO_NO_ANSWER ); break;
			case Modem::Blocked:		channel.setStatus( DEVIO_TEMPORIZE ); break;
			case Modem::Delayed:		channel.setStatus( DEVIO_TEMPORIZE ); break;

			default: channel.setStatus( DEVIO_NO_OK );
		}

		return fail();
	}

	DevIOAnalyserClearError();
	channel.notifyUnsolicitedConnection();
	channel.setState( Channel::Connected );

	channel.clearRing();
	return ActionResult::Completed;
}

ActionResult ActionModemAnswer::fail()
{
	Interface::global().channel().notifyUnsolicitedConnectionError();

	Interface::global().channel().doPostModemDisconnectionTask();

	Interface::global().channel().clearRing();
	return ActionResult::Failed;
}


} }
