//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventSend.h"
#include "Interface.h"
#include "ActionSend.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {


//-----------------------------------------------------------------------------
// class EventSend
//-----------------------------------------------------------------------------
EventSend::EventSend(DevIOAutoRequest<DEVIO_SRV_SEND> sendRequest)
	: m_sendRequest( sendRequest )
{
}

void EventSend::clean()
{
//	m_sendRequest->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void EventSend::process()
{
	SocketId socketId( m_sendRequest->aucEquipmentCallAddress, m_sendRequest->ulControlFlag );

	Socket::AnalyserLogWrite(boost::format( "DBG:  Processing EventSend for socket(%s)")
		% socketId );

	SocketAutoErasePtr socket = Interface::global().sockets.find( socketId );
	if (socket)
	{
/*		static int cnt = 0;
		if (cnt > 10)
		{
			Socket::AnalyserLogWrite(boost::format( "DBG:   closesocket(%s)")
				% socketId );
			::closesocket(socket->m_realSocket);
		}
		++cnt;
*/
		socket->startAction( new ActionSend(*socket, m_sendRequest) );
		return;
	}

	Socket::AnalyserError(boost::format( "Socket (%s) not registered")
		% socketId );
}


} }
