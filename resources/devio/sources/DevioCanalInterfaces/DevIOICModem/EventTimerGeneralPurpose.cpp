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

#include "EventTimerGeneralPurpose.h"
#include "Action.h"

namespace DevIO { namespace ICModem {


// class EventTimerGeneralPurpose

DEFINE_DEVIO_ICMODEM_EVENT_DISPATCH( EventTimerGeneralPurpose )

EventTimerGeneralPurpose::EventTimerGeneralPurpose(const DevIOTimerEvent & timerEvent, const std::string & aName)
	: DevIOTimerEvent( timerEvent )
	, name( aName )
{
}

void EventTimerGeneralPurpose::process()
{
	processByChannel( *this );
}

void EventTimerGeneralPurpose::trace() const
{
	std::string prefixedText = "MSG: Event" + name;
	DevIOAnalyserLogWrite( const_cast<char *>( prefixedText.c_str() ) );
}


} }
