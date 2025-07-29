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

#include "EventTimerInactivity.h"
#include "ActionDisconnection.h"
#include "interface.h"
#include "DevIOKitFormat.h"

namespace DevIO { namespace ICModem {


// class EventTimerInactivity

EventTimerInactivity::EventTimerInactivity(const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
	, m_bWarningEvent( false )
{
}
EventTimerInactivity::EventTimerInactivity(const DevIOTimerEvent & timerEvent,bool bWarningEvent)
	: DevIOTimerEvent( timerEvent )
	, m_bWarningEvent( bWarningEvent )
{
}

void EventTimerInactivity::process()
{
	if ( !isGeneratedBy( Interface::global().channel().timerInactivity ) )
		return;

	DevIOAnalyserLogWrite( DevIO::kit::FormatedString("MSG: EventTimerInactivity %s Timeout") % m_bWarningEvent? "Warning":"Real" );

	if(m_bWarningEvent)
		Interface::global().channel().setStatus( DEVIO_WARNING_INACTIVITY_TIME );
	else
		{
		Interface::global().channel().setStatus( DEVIO_TIMEOUT_ACTIVITY );

		cancelAllChannelActions();
		startActionByChannel( new ActionDisconnectOnTimeout() );
		}
}


} }
