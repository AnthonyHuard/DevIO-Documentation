//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventConnect.h"
#include "Interface.h"
#include "ActionConnect.h"
#include "DevIOKitTrace.h"
#include "devio.h"

namespace DevIO { namespace ICNull2 {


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

	if(Interface::global().channelInterface().usType == DEVIO_LNK_RTC)
	{
		SocketNullId socketId(m_connectionRequest->aucEquipmentCallAddress);

		if(Interface::global().sockets.exist())
		{
			SocketNullAutoErasePtr socket = Interface::global().sockets.findOrCreate( socketId );
			DevIOAnalyserLogWrite( "MSG: EventConnection - connecting <%s> for <%s><%s>", m_connectionRequest->aucEquipmentCallAddress, 
										m_connectionRequest->aucEquipmentName, m_connectionRequest->aucEquipmentAddress );
			socket->startAction( new ActionConnect(*socket, m_connectionRequest) );
		}
		else 
		{
			DevIOAnalyserError( DevIO::kit::FormatedString("Socket(%s):Socket already created && || connected")
			% socketId );
			return;
		}

	}

	else
	{

		SocketNullId socketId(m_connectionRequest->aucEquipmentCallAddress );

		DevIOAnalyserLogWrite( "MSG: EventConnection - connecting <%s> for <%s><%s>", m_connectionRequest->aucEquipmentCallAddress, 
								m_connectionRequest->aucEquipmentName, m_connectionRequest->aucEquipmentAddress );

		SocketNullAutoErasePtr socket = Interface::global().sockets.findOrCreate( socketId );

		socket->startAction( new ActionConnect(*socket, m_connectionRequest) );
	}
}


} }
