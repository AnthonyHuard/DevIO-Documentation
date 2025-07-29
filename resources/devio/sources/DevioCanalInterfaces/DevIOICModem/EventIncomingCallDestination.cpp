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

#include "EventIncomingCallDestination.h"
#include "Action.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventIncomingCallDestination

DEFINE_DEVIO_ICMODEM_EVENT_DISPATCH( EventIncomingCallDestination )

EventIncomingCallDestination::EventIncomingCallDestination(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingCallDestinationRequest)
	: m_incomingCallDestinationRequest( incomingCallDestinationRequest )
{
}

void EventIncomingCallDestination::process()
{
	DevIOAnalyserLogWrite( "MSG: EventIncomingCallDestination" );

	processByChannel( *this );
}


} }
