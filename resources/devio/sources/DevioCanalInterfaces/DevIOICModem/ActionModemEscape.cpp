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

#include "ActionModemEscape.h"
#include "EventTimerGeneralPurpose.h"
#include "interface.h"
#include "DevIOKitFormat.h"

namespace DevIO { namespace ICModem {


// class ActionModemEscape

ActionModemEscape::ActionModemEscape()
{
	m_timerModemEscape.setCallBack(this, &ActionModemEscape::timerModemEscapeCallback);
}

ActionModemEscape::~ActionModemEscape()
{
	m_timerModemEscape.stop();
}

ActionResult ActionModemEscape::start()
{
	Channel & channel = Interface::global().channel();

	m_subAction = WaitingGuardTime;

	unsigned long delay = channel.escapeGuardTimeout();
	traceInLog( DevIO::kit::FormatedString("TimerModemEscape: Waiting %d ms (escape guard time)") % delay );
	m_timerModemEscape.start( delay );

	return ActionResult::StillActive;
}

ActionResult ActionModemEscape::processEventModemResponse(EventModemResponse & event)
{
	Channel & channel = Interface::global().channel();

	switch ( event.responseState )
	{
		case Modem::Unplugged:
		{
			m_timerModemEscape.stop();
			channel.handleModemUnplugged();
			return ActionResult::Failed;
		}
	}

	return ActionResult::StillActive;
}

ActionResult ActionModemEscape::processEventTimerGeneralPurpose(EventTimerGeneralPurpose & event)
{
	Channel & channel = Interface::global().channel();

	if ( !event.isGeneratedBy(m_timerModemEscape) )
		return ActionResult::StillActive;

	event.trace();

	if ( m_subAction == WaitingGuardTime )
	{
		channel.write( channel.escapeCommand() );

		m_subAction = WaitingResponse;

		unsigned long delay = channel.escapeGuardTimeout() + channel.modemResponseTimeout();
		traceInLog( DevIO::kit::FormatedString("TimerModemEscape: Waiting %d ms") % delay );
		m_timerModemEscape.start( delay );

		return ActionResult::StillActive;
	}
	else // if ( m_subAction == WaitingResponse )
	{
		return ActionResult::Completed;
	}
}

void ActionModemEscape::timerModemEscapeCallback(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerGeneralPurpose(event, "TimerModemEscape") );
}


} }
