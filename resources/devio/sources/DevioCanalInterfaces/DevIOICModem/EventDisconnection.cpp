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

#include "EventDisconnection.h"
#include "ActionDisconnection.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventDisconnection

EventDisconnection::EventDisconnection(DevIOAutoRequest<DEVIO_SRV_DCNX> disconnectionRequest)
	: m_disconnectionRequest( disconnectionRequest )
{
}

void EventDisconnection::clean()
{
	DontNotifyChannelStatus dontNotifyChannelStatus;
	m_disconnectionRequest->sHeader.sStatus.usChannel = Interface::global().channel().setStatus( DEVIO_DISCONNECTION );
}

void EventDisconnection::process()
{
	DevIOAnalyserLogWrite( "MSG: EventDisconnection" );

	startActionByChannel( new ActionDisconnection( m_disconnectionRequest ) );
}


} }
