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

#include "ActionInitInterface.h"
#include "ActionModemReset.h"
#include "EventInitInterface.h"
#include "EventIncomingCallDestination.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionInitInterface

ActionResult ActionInitInterface::start()
{
	return ActionResult::StillActive;
}

ActionResult ActionInitInterface::processEventInitInterface(EventInitInterface & event)
{
	Channel & channel = Interface::global().channel();

	channel.initialize( event.request() );

	if ( channel.mustWaitForIncomingCall() )
	{
		if ( event.followedByEventIncomingCallDestination() )
		{
			return ActionResult::StillActive;
		}
		else
		{
			channel.openComPort( channel.defaultChannelParameters() );
			return startSubAction( new ActionModemReset(), this, &ActionInitInterface::subActionModemResetCompleted );
		}
	}
	else
	{
		if ( event.followedByEventIncomingCallDestination() )
		{
			return ActionResult::StillActive;
		}
		else
		{
			DevIOAnalyserClearError();
			channel.setStatus( DEVIO_OK );
			return ActionResult::Completed;
		}
	}
}

ActionResult ActionInitInterface::processEventIncomingCallDestination(EventIncomingCallDestination & event)
{
	Channel & channel = Interface::global().channel();

	channel.initialize( event.request() );

	if ( channel.mustWaitForIncomingCall() )
	{
		if ( channel.hasSmsSupport() )
			channel.timerFirstCheckSms.start( channel.firstCheckSmsTimeout() );

		channel.openComPort( channel.defaultChannelParameters() );
		return startSubAction( new ActionModemReset(), this, &ActionInitInterface::subActionModemResetCompleted );
	}
	else
	{
		DevIOAnalyserClearError();
		channel.setStatus( DEVIO_OK );
		return ActionResult::Completed;
	}
}

ActionResult ActionInitInterface::subActionModemResetCompleted(ActionResult subActionResult, ActionModemReset & subAction)
{
	if ( subActionResult == ActionResult::Failed )
	{
		Interface::global().channel().doPostModemDisconnectionTask();
		return ActionResult::Failed;
	}

	DevIOAnalyserClearError();
	Interface::global().channel().setStatus( DEVIO_OK );
	Interface::global().channel().setState( Channel::Disconnected );

	return subActionResult;
}


} }
