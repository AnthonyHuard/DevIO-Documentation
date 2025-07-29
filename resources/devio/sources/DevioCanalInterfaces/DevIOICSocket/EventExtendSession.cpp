//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventExtendSession.h"
#include "Interface.h"
#include "ActionExtendSession.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {


//-----------------------------------------------------------------------------
// class EventExtendSession
//-----------------------------------------------------------------------------
EventExtendSession::EventExtendSession(DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> extendSessionRequest)
	: m_extendSessionRequest( extendSessionRequest )
{
}

void EventExtendSession::clean()
{
	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void EventExtendSession::process()
{
	SocketId socketId(
		m_extendSessionRequest->aucEquipmentCallAddress, /* m_extendSessionRequest->ulContext != DEVIO_UNSIGNIFIANT ? m_extendSessionRequest->ulContext : */ 0 );

	SocketAutoErasePtr socket = Interface::global().sockets.find( socketId );
	if (!socket)
	{
		Socket::AnalyserError(boost::format("Socket(%s): request for unconnected socket")
			% socketId );
		return;
	}

	socket->startAction( new ActionExtendSession(*socket, m_extendSessionRequest) );
}


} }
