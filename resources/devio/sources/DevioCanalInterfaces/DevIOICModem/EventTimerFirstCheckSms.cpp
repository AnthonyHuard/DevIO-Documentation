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

#include "EventTimerFirstCheckSms.h"
#include "EventModemCheckSms.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventTimerFirstCheckSms

EventTimerFirstCheckSms::EventTimerFirstCheckSms(const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
{
}

void EventTimerFirstCheckSms::process()
{
	if ( !isGeneratedBy( Interface::global().channel().timerFirstCheckSms ) )
		return;

	DevIOAnalyserLogWrite( "MSG: EventTimerFirstCheckSms" );

	Interface::global().channel().waitingFirstCheckSms = false;

	EventModemCheckSms eventModemCheckSms;
	eventModemCheckSms.process();
}


} }
