//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventConnection.h"
#include "Interface.h"
#include "ActionConnection.h"
#include "ActionSecureConnection.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {


//-----------------------------------------------------------------------------
// class EventConnection
//-----------------------------------------------------------------------------
EventConnection::EventConnection(DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest)
	: m_connectionRequest( connectionRequest )
{
}

void EventConnection::clean()
{
	m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
}

void EventConnection::process()
{
	if (Interface::global().maxSockets() != 0 && Interface::global().maxSockets() <= Interface::global().socketManager().nbOpenedSockets())
	{
		m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_NOT_AVAILABLE;

		return;
	}

	SocketId socketId( m_connectionRequest->aucEquipmentCallAddress, Socket::nextHandle());

	DevIOAnalyserLogWrite( "MSG: EventConnection - connecting <%s> for <%s><%s>", m_connectionRequest->aucEquipmentCallAddress, m_connectionRequest->aucEquipmentName, m_connectionRequest->aucEquipmentAddress );

	SocketAutoErasePtr socket = Interface::global().sockets.findOrCreate( socketId );

	if(socket->id.callAddress.find("-TLS") != std::string::npos)
		socket->startAction( new ActionSecureConnection(*socket, m_connectionRequest) );
	else
		socket->startAction( new ActionConnection(*socket, m_connectionRequest) );
}


} }
