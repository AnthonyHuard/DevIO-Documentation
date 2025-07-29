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

#include "ActionQuit.h"
#include "ActionModemDisconnect.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionQuit

void ActionQuit::clean()
{
	Interface::global().eventManager.quit();
}

ActionResult ActionQuit::start()
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() == Channel::Connected )
	{
		return startSubAction(
			new ActionModemDisconnect(),
			this, &ActionQuit::subActionModemDisconnectCompleted
			);
	}

	return closeComPortAndQuit();
}

ActionResult ActionQuit::subActionModemDisconnectCompleted(ActionResult subActionResult, ActionModemDisconnect & subAction)
{
	Channel & channel = Interface::global().channel();

	channel.setStatus( DEVIO_DISCONNECTION );

	if ( subActionResult == ActionResult::Failed )
	{
		return closeComPortAndQuit();
	}

	DevIOAnalyserClearError();
	channel.setState( Channel::Disconnected );

	return closeComPortAndQuit();
}

ActionResult ActionQuit::closeComPortAndQuit()
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() >= Channel::Opened )
	{
		channel.closeComPort();
	}

	Interface::global().eventManager.quit();
	return ActionResult::Completed;
}


} }
