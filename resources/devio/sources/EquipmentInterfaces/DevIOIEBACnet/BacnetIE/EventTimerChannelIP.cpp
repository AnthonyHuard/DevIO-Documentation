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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/EventTimerChannelIP.h"
#include "BACnetIE/ChannelIP.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {

EventTimerChannelIP::EventTimerChannelIP(const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
{
}

void EventTimerChannelIP::process()
{
	LoggerDataLinkLayer(DEVIO_SCR_BLACK, "\n Processing EventTimerChannelIP");

	Interface::global().channelIP().processEvent( *this );
}

} }
