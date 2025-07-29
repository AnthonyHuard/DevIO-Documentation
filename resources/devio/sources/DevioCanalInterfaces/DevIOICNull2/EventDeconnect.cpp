//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventDeconnect.h"
#include "Interface.h"
#include "ActionDeconnect.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICNull2 {


//-----------------------------------------------------------------------------
// class EventDisconnection
//-----------------------------------------------------------------------------
EventDeconnect::EventDeconnect(DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest)
	: m_disconnectionRequest( disconnectionRequest )
{
}

void EventDeconnect::clean()
{
	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void EventDeconnect::process()
{
	if(Interface::global().channelInterface().usType == DEVIO_LNK_RTC)
	{
		SocketNullId socketId(m_disconnectionRequest->aucEquipmentCallAddress);
		SocketNullAutoErasePtr socket = Interface::global().sockets.find( socketId );
		if(socket && socket->connected() )
		{
			socket->startAction( new ActionDeconnect(*socket, m_disconnectionRequest) );
		}

		else
		{
			DevIOAnalyserError( DevIO::kit::FormatedString("Socket(%s): disconnection for unconnected socket")
			% socketId );
			return;
		}
	}

	else
	{

		SocketNullId socketId(
			m_disconnectionRequest->aucEquipmentCallAddress );

		DevIOAnalyserLogWrite( DevIO::kit::FormatedString("MSG: EventDisconnection - disconnecting <%s> for <%s><%s>")
				% m_disconnectionRequest->aucEquipmentCallAddress
				% m_disconnectionRequest->aucEquipmentName
				% m_disconnectionRequest->aucEquipmentAddress );	

		SocketNullAutoErasePtr socket = Interface::global().sockets.find( socketId );
		if (!socket)
		{
			DevIOAnalyserError( DevIO::kit::FormatedString("Socket(%s): disconnection for unconnected socket")
			% socketId );
			return;
		}

		socket->startAction( new ActionDeconnect(*socket, m_disconnectionRequest) );
	}
}

EventDisconnectAll::EventDisconnectAll()
{
}

void EventDisconnectAll::clean()
{
}

void EventDisconnectAll::process()
{
	for (SocketNulls::iterator ii = Interface::global().sockets.begin(); ii != Interface::global().sockets.end(); ++ii)
	{
		ii->second->notifyUnsolicitedDisconnection();
	}
}

} }