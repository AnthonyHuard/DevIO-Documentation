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

#include "EventExtendedSession.h"
#include "ActionExtendSession.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventExtendedSession

EventExtendedSession::EventExtendedSession(DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> extendedSessionRequest)
	: m_extendedSessionRequest( extendedSessionRequest )
{
}


void EventExtendedSession::process()
{
	DevIOAnalyserLogWrite( "MSG: EventExtendedSession" );

	startActionByChannel( new ActionExtendSession( m_extendedSessionRequest ) );
}


} }