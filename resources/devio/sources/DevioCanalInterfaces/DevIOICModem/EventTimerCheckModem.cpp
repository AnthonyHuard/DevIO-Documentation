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

#include "EventTimerCheckModem.h"
#include "ActionCheckModem.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventTimerCheckModem

EventTimerCheckModem::EventTimerCheckModem(const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
{
}

void EventTimerCheckModem::process()
{
	if ( !isGeneratedBy( Interface::global().channel().timerCheckModem ) )
		return;

	DevIOAnalyserLogWrite( "MSG: EventTimerCheckModem" );

	startActionByChannel( new ActionCheckModem() );
}


} }
