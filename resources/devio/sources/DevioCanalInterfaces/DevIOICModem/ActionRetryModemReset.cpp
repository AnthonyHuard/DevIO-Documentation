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

#include "ActionRetryModemReset.h"
#include "ActionModemReset.h"
#include "EventModemCheckSms.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionRetryModemReset

ActionResult ActionRetryModemReset::start()
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() < Channel::Opened )
		channel.openComPort( channel.defaultChannelParameters() );

	if ( channel.state() > Channel::Opened )
		return ActionResult::Completed;

	return startSubAction(
		new ActionModemReset(),
		this, &ActionRetryModemReset::subActionModemResetCompleted
		);
}

ActionResult ActionRetryModemReset::subActionModemResetCompleted(ActionResult subActionResult, ActionModemReset & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
	{
		channel.doPostModemDisconnectionTask();
		return ActionResult::Failed;
	}

	DevIOAnalyserClearError();
	channel.setStatus( DEVIO_OK );
	channel.setState( Channel::Disconnected );

	if ( channel.hasSmsSupport() )
		Interface::global().eventManager.pushEvent( new EventModemCheckSms() );

	return subActionResult;
}


} }
