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

#include "ActionModemDisconnect.h"
#include "ActionModemEscape.h"
#include "ActionModemExecCmdList.h"
#include "EventTimerGeneralPurpose.h"
#include "interface.h"
#include "DevIOKitFormat.h"

namespace DevIO { namespace ICModem {


// class ActionModemDisconnect

ActionModemDisconnect::ActionModemDisconnect()
	: m_nbTry( 1 )
{
}

ActionResult ActionModemDisconnect::start()
{
	Channel & channel = Interface::global().channel();

	channel.timerSession.stop();
	channel.timerInactivity.stop();
	Interface::global().setAnalyserInCommandMode();

	if (channel.useDtrToHangUp() &&
		channel.currentChannelParameters().byDtrFlowControl == DEVIO_DTR_CONTROL_ENABLE &&
		channel.dtr() )
	{
		return startSubAction(
			new ActionHardwareHangUp(),
			this, &ActionModemDisconnect::subActionHardwareHangUpCompleted
			);
	}

	return softwareHangUp();
}

ActionResult ActionModemDisconnect::subActionHardwareHangUpCompleted(ActionResult subActionResult, ActionHardwareHangUp & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
	{
		if ( channel.state() == Channel::Connected )
			return softwareHangUp();

		return ActionResult::Failed;
	}

	return ActionResult::Completed;
}

ActionResult ActionModemDisconnect::softwareHangUp()
{
	return startSubAction(
		new ActionSoftwareHangUp(),
		this, &ActionModemDisconnect::subActionSoftwareHangUpCompleted
		);
}

ActionResult ActionModemDisconnect::subActionSoftwareHangUpCompleted(ActionResult subActionResult, ActionSoftwareHangUp & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
	{
		if ( channel.state() == Channel::Connected && m_nbTry < channel.hangUpTryNumber() )
		{
			++m_nbTry;
			traceInLog( DevIO::kit::FormatedString("%s: retrying (%d/%d)") % traceName() % m_nbTry % channel.hangUpTryNumber() );
			return softwareHangUp();
		}

		channel.setState( Channel::Opened );
		return ActionResult::Failed;
	}

	return ActionResult::Completed;
}


// class ActionHardwareHangUp

ActionHardwareHangUp::ActionHardwareHangUp()
{
	m_timerHardwareHangUp.setCallBack(this, &ActionHardwareHangUp::timerHardwareHangUpCallback);
}

ActionHardwareHangUp::~ActionHardwareHangUp()
{
	m_timerHardwareHangUp.stop();
}

ActionResult ActionHardwareHangUp::start()
{
	Channel & channel = Interface::global().channel();

	channel.setDtr( false );

	traceInLog( DevIO::kit::FormatedString("TimerHardwareHangUp: Waiting %d ms") % channel.modemResponseTimeout() );
	m_timerHardwareHangUp.start( channel.modemResponseTimeout() );

	return ActionResult::StillActive;
}

ActionResult ActionHardwareHangUp::processEventModemResponse(EventModemResponse & event)
{
	Channel & channel = Interface::global().channel();

	switch ( event.responseState )
	{
		case Modem::Disconnected:
		{
			channel.setDtr( true );
			return ActionResult::Completed;
		}

		case Modem::Unplugged:
		{
			channel.handleModemUnplugged();
			channel.setDtr( true );
			return ActionResult::Failed;
		}
	}

	return ActionResult::StillActive;
}

ActionResult ActionHardwareHangUp::processEventTimerGeneralPurpose(EventTimerGeneralPurpose & event)
{
	Channel & channel = Interface::global().channel();

	if ( !event.isGeneratedBy(m_timerHardwareHangUp) )
		return ActionResult::StillActive;

	event.trace();

	channel.setDtr( true );
	return ActionResult::Failed;
}

void ActionHardwareHangUp::timerHardwareHangUpCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerGeneralPurpose(event, "TimerHardwareHangUp") );
}


// class ActionSoftwareHangUp

ActionResult ActionSoftwareHangUp::start()
{
	return startSubAction(
		new ActionModemEscape(),
		this, &ActionSoftwareHangUp::subActionModemEscapeCompleted
		);
}

ActionResult ActionSoftwareHangUp::subActionModemEscapeCompleted(ActionResult subActionResult, ActionModemEscape & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return ActionResult::Failed;

	return startSubAction(
		new ActionModemExecCmdList( "HangUp", channel.modem.hangUpCommands() ),
		this, &ActionSoftwareHangUp::subActionHangUpCommandsCompleted
		);
}

ActionResult ActionSoftwareHangUp::subActionHangUpCommandsCompleted(ActionResult subActionResult, ActionModemExecCmdList & subAction)
{
	Channel & channel = Interface::global().channel();

	if ( subActionResult == ActionResult::Failed )
		return ActionResult::Failed;

	if ( subAction.lastResponseState() != Modem::Ok )
	{
		channel.setStatus( DEVIO_NO_OK );
		return ActionResult::Failed;
	}

	return subActionResult;
}


} }
