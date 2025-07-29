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

#include "EventConnection.h"
#include "ActionConnection.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventConnection

EventConnection::EventConnection(DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest)
	: m_connectionRequest( connectionRequest )
{
}

void EventConnection::clean()
{
	DontNotifyChannelStatus dontNotifyChannelStatus;
	m_connectionRequest->sHeader.sStatus.usChannel = Interface::global().channel().setStatus( DEVIO_DISCONNECTION );
}

void EventConnection::process()
{
	DevIOAnalyserLogWrite( "MSG: EventConnection <%s><%s>", m_connectionRequest->aucEquipmentName, m_connectionRequest->aucEquipmentCallAddress );

	startActionByChannel( new ActionConnection( m_connectionRequest ) );
}


} }
