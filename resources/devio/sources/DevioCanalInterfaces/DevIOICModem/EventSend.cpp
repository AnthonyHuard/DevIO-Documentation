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

#include "EventSend.h"
#include "ActionSend.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventSend

EventSend::EventSend(DevIOAutoRequest<DEVIO_SRV_SEND> sendRequest)
	: m_sendRequest( sendRequest )
{
}

void EventSend::clean()
{
	m_sendRequest->sStatus.usChannel = Interface::global().channel().status();
}

void EventSend::process()
{
	DevIOAnalyserLogWrite( "MSG: EventSend" );

	startActionByChannel( new ActionSend( m_sendRequest ) );
}


} }
