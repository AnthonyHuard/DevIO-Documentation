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

#include "ActionCheckModem.h"
#include "ActionModemExecCmd.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionCheckModem

ActionResult ActionCheckModem::start()
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() != Channel::Disconnected )
		return ActionResult::Completed;

	return startSubAction(
		new ActionModemExecCmd( "Noop", channel.modem.commandPrefix() + channel.modem.commandTerminator() ),
		this, &ActionCheckModem::subActionNoopCmdCompleted
		);
}

ActionResult ActionCheckModem::subActionNoopCmdCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
	{
		channel.doPostModemDisconnectionTask();
		return ActionResult::Failed;
	}

	if ( subAction.responseState() != Modem::Ok )
	{
		channel.setStatus( DEVIO_NO_OK );
		channel.doPostModemDisconnectionTask();
		return ActionResult::Failed;
	}

	DevIOAnalyserClearError();
	channel.setStatus( DEVIO_OK );
	channel.timerCheckModem.start( channel.checkModemTimeout() );
	return ActionResult::Completed;
}


} }
