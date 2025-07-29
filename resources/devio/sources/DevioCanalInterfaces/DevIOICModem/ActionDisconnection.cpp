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

#include "ActionDisconnection.h"
#include "ActionModemDisconnect.h"
#include "interface.h"
#include "DevIOKitFormat.h"

namespace DevIO { namespace ICModem {


// class ActionDisconnection

ActionDisconnection::ActionDisconnection(DevIOAutoRequest<DEVIO_SRV_DCNX> disconnectionRequest)
	: m_disconnectionRequest( disconnectionRequest )
{
}

void ActionDisconnection::clean()
{
	setStatus( DEVIO_DISCONNECTION );
}

ActionResult ActionDisconnection::start()
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() < Channel::Connected )
	{
		DevIOAnalyserClearError();
		setStatus( DEVIO_DISCONNECTION );
		return ActionResult::Completed;
	}

	return startSubAction(
		new ActionModemDisconnect(),
		this, &ActionDisconnection::subActionModemDisconnectCompleted
		);
}

ActionResult ActionDisconnection::subActionModemDisconnectCompleted(ActionResult subActionResult, ActionModemDisconnect & subAction)
{
	Channel & channel = Interface::global().channel();

	setStatus( DEVIO_DISCONNECTION );

	if ( subActionResult == ActionResult::Failed )
	{
		channel.doPostModemDisconnectionTask();
		return ActionResult::Failed;
	}

	DevIOAnalyserClearError();
	channel.setState( Channel::Disconnected );
	channel.doPostModemDisconnectionTask();
	return ActionResult::Completed;
}

void ActionDisconnection::setStatus(e_DEVIO_Status status)
{
	DontNotifyChannelStatus dontNotifyChannelStatus;
	m_disconnectionRequest->sHeader.sStatus.usChannel = Interface::global().channel().setStatus( status );
}


// class ActionDisconnectOnTimeout

ActionResult ActionDisconnectOnTimeout::start()
{
	Channel & channel = Interface::global().channel();

	if ( channel.state() < Channel::Connected )
		return ActionResult::Completed;

	return startSubAction(
		new ActionModemDisconnect(),
		this, &ActionDisconnectOnTimeout::subActionModemDisconnectCompleted
		);
}

ActionResult ActionDisconnectOnTimeout::subActionModemDisconnectCompleted(ActionResult subActionResult, ActionModemDisconnect & subAction)
{
	Channel & channel = Interface::global().channel();

	channel.notifyUnsolicitedDisconnection();

	if ( subActionResult == ActionResult::Failed )
	{
		channel.doPostModemDisconnectionTask();
		return ActionResult::Failed;
	}

	DevIOAnalyserClearError();
	channel.setState( Channel::Disconnected );
	channel.doPostModemDisconnectionTask();
	return ActionResult::Completed;
}


} }
