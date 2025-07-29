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
   #pragma warning( disable : 4275 4251)
#endif

#include "EventTimerModemResponse.h"
#include "Action.h"

namespace DevIO { namespace ICModem {


// class EventTimerModemResponse

DEFINE_DEVIO_ICMODEM_EVENT_DISPATCH( EventTimerModemResponse )

EventTimerModemResponse::EventTimerModemResponse(const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
{
}

void EventTimerModemResponse::process()
{
	processModemResponseByChannel( *this );
}

void EventTimerModemResponse::trace() const
{
	DevIOAnalyserLogWrite( "MSG: EventTimerModemResponse" );
}


} }
