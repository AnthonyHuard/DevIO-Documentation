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

#include "EventTimerRefreshUserInterface.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventTimerRefreshUserInterface

EventTimerRefreshUserInterface::EventTimerRefreshUserInterface(const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
{
}

void EventTimerRefreshUserInterface::process()
{
	if ( !isGeneratedBy( Interface::global().channel().timerRefreshUserInterface ) )
		return;

	DevIOAnalyserTiming( "", 0 );
}


} }
