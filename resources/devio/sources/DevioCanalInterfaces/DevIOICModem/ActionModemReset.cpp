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

#include "ActionModemReset.h"
#include "ActionModemExecCmd.h"
#include "ActionModemDisconnect.h"
#include "ActionModemExecCmdList.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionModemReset

ActionResult ActionModemReset::start()
{
	Channel & channel = Interface::global().channel();

	return startSubAction(
		new ActionModemExecCmd( "Reset", channel.modem.resetCommand() ),
		this, &ActionModemReset::subActionResetCommandCompleted
		);
}

ActionResult ActionModemReset::subActionResetCommandCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
	{
		if ( channel.rlsd() )
		{
			// Le modem est probablement resté connecté. On essaie de raccrocher.
			return startSubAction(
				new ActionModemDisconnect(),
				this, &ActionModemReset::subActionModemDisconnectCompleted
				);
		}

		return ActionResult::Failed;
	}

	if ( subAction.responseState() != Modem::Ok )
	{
		channel.setStatus( DEVIO_NO_OK );

		if ( channel.rlsd() )
		{
			// Le modem est probablement resté connecté. On essaie de raccrocher.
			return startSubAction(
				new ActionModemDisconnect(),
				this, &ActionModemReset::subActionModemDisconnectCompleted
				);
		}

		return ActionResult::Failed;
	}

	return startSubAction(
		new ActionModemExecCmdList( "Init", channel.modem.initCommands() ),
		this, &ActionModemReset::subActionInitCommandsCompleted
		);
}

ActionResult ActionModemReset::subActionModemDisconnectCompleted(ActionResult subActionResult, ActionModemDisconnect & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
	{
		return ActionResult::Failed;
	}

	return startSubAction(
		new ActionModemExecCmd( "Reset", channel.modem.resetCommand() ),
		this, &ActionModemReset::subActionResetCommandCompleted
		);
}

ActionResult ActionModemReset::subActionInitCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return ActionResult::Failed;

	if ( subAction.lastResponseState() != Modem::Ok )
	{
		channel.setStatus( DEVIO_NO_OK );
		return ActionResult::Failed;
	}

	if ( channel.mustWaitForIncomingCall() && !channel.modem.enableCallerIDCommands().empty() )
	{
		return startSubAction(
			new ActionModemExecCmdList( "CallerID", channel.modem.enableCallerIDCommands() ),
			this, &ActionModemReset::subActionCallerIDCommandsCompleted
			);
	}

	if ( channel.modem.hasIsdnSupport() )
	{
		return sendInitIsdn();
	}

	if ( channel.modem.hasGsmSupport() )
	{
		return sendInitGsm();
	}

	if ( channel.mustWaitForIncomingCall() && channel.hasSmsSupport() )
	{
		return sendInitSms();
	}

	if ( !channel.initHayesCommand().empty() )
	{
		return sendChannelParameter();
	}

	return ActionResult::Completed;
}

ActionResult ActionModemReset::subActionCallerIDCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return ActionResult::Failed;

	if ( subAction.lastResponseState() != Modem::Ok )
	{
		channel.setStatus( DEVIO_NO_OK );
		return ActionResult::Failed;
	}

	if ( channel.modem.hasIsdnSupport() )
	{
		return sendInitIsdn();
	}

	if ( channel.modem.hasGsmSupport() )
	{
		return sendInitGsm();
	}

	if ( channel.mustWaitForIncomingCall() && channel.hasSmsSupport() )
	{
		return sendInitSms();
	}

	if ( !channel.initHayesCommand().empty() )
	{
		return sendChannelParameter();
	}

	return subActionResult;
}

ActionResult ActionModemReset::sendInitIsdn()
{
	Channel & channel = Interface::global().channel();

	return startSubAction(
		new ActionModemExecCmdList( "InitIsdn", channel.modem.initIsdnCommands() ),
		this, &ActionModemReset::subActionInitIsdnCommandsCompleted
		);
}

ActionResult ActionModemReset::subActionInitIsdnCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return ActionResult::Failed;

	if ( subAction.lastResponseState() != Modem::Ok )
	{
		channel.setStatus( DEVIO_NO_OK );
		return ActionResult::Failed;
	}

	if ( channel.modem.hasGsmSupport() )
	{
		return sendInitGsm();
	}

	if ( channel.mustWaitForIncomingCall() && channel.hasSmsSupport() )
	{
		return sendInitSms();
	}

	if ( !channel.initHayesCommand().empty() )
	{
		return sendChannelParameter();
	}

	return subActionResult;
}

ActionResult ActionModemReset::sendInitGsm()
{
	Channel & channel = Interface::global().channel();

	return startSubAction(
		new ActionModemExecCmdList( "InitGsm", channel.modem.initGsmCommands() ),
		this, &ActionModemReset::subActionInitGsmCommandsCompleted
		);
}

ActionResult ActionModemReset::subActionInitGsmCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return ActionResult::Failed;

	if ( subAction.lastResponseState() != Modem::Ok )
	{
		channel.setStatus( DEVIO_NO_OK );
		return ActionResult::Failed;
	}

	if ( channel.mustWaitForIncomingCall() && channel.hasSmsSupport() )
	{
		return sendInitSms();
	}

	if ( !channel.initHayesCommand().empty() )
	{
		return sendChannelParameter();
	}

	return subActionResult;
}

ActionResult ActionModemReset::sendInitSms()
{
	Channel & channel = Interface::global().channel();

	return startSubAction(
		new ActionModemExecCmdList( "InitSms", channel.modem.initSmsCommands() ),
		this, &ActionModemReset::subActionInitSmsCommandsCompleted
		);
}

ActionResult ActionModemReset::subActionInitSmsCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return ActionResult::Failed;

	if ( subAction.lastResponseState() != Modem::Ok )
	{
		channel.setStatus( DEVIO_NO_OK );
		return ActionResult::Failed;
	}

	if ( !channel.initHayesCommand().empty() )
	{
		return sendChannelParameter();
	}

	return subActionResult;
}

ActionResult ActionModemReset::sendChannelParameter()
{
	Channel & channel = Interface::global().channel();

	return startSubAction(
		new ActionModemExecCmd( "ChannelParameter", channel.initHayesCommand() + channel.modem.commandTerminator() ),
		this, &ActionModemReset::subActionChannelParameterCompleted
		);
}

ActionResult ActionModemReset::subActionChannelParameterCompleted(ActionResult subActionResult, ActionModemExecCmd & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return ActionResult::Failed;

	if ( subAction.responseState() != Modem::Ok )
	{
		channel.setStatus( DEVIO_BAD_CONFIG );
		return ActionResult::Failed;
	}

	return subActionResult;
}


} }
