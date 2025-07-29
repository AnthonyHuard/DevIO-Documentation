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
#pragma warning( disable : 4275 )
#endif

#include "EventModemResponse.h"
#include "Action.h"

namespace DevIO { namespace ICModem {


// class EventModemResponse

DEFINE_DEVIO_ICMODEM_EVENT_DISPATCH( EventModemResponse )

EventModemResponse::EventModemResponse(Modem::ResponseState aResponseState, const Lines & aLines)
	: responseState( aResponseState )
	, m_lines( aLines )
{
}

void EventModemResponse::process()
{
	processByChannel( *this );
}


} }
