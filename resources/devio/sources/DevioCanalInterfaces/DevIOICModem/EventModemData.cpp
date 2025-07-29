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

#include "EventModemData.h"
#include "Action.h"

namespace DevIO { namespace ICModem {


// class EventModemData

DEFINE_DEVIO_ICMODEM_EVENT_DISPATCH( EventModemData )

EventModemData::EventModemData(const std::string & aData, unsigned long aComErrors)
	: data( aData )
	, comErrors( aComErrors )
{
}

void EventModemData::process()
{
	processByChannel( *this );
}


} }
