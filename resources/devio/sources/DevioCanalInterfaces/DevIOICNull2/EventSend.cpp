//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventSend.h"
#include "Interface.h"
#include "ActionSend.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICNull2 {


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
	if(Interface::global().channelInterface().usType == DEVIO_LNK_RTC)
	{
		SocketNullId socketId(m_sendRequest->aucEquipmentCallAddress);
		SocketNullAutoErasePtr socket = Interface::global().sockets.find( socketId );
		if( socket && socket->connected())
		{
			socket->startAction( new ActionSend(*socket, m_sendRequest) ); // Envoyer les données seulement si on est connecté
		}

		else
		{
			DevIOAnalyserError( DevIO::kit::FormatedString("Socket(%s):Socket not connected")
			% socketId );
			return;
		}
	}

	else
	{

		SocketNullId socketId( m_sendRequest->aucEquipmentCallAddress );

		DevIOAnalyserMsg( DevIO::kit::FormatedString( " Processing EventSend for socket(%s)")
			% socketId );

		SocketNullAutoErasePtr socket = Interface::global().sockets.find( socketId );
		if ((socket && socket->connected()) || (socket && socket->getIncomingCall()))
		{
			socket->startAction( new ActionSend(*socket, m_sendRequest) );
			return;
		}

		else
		{
			DevIOAnalyserError( DevIO::kit::FormatedString("Socket(%s):SEND for unconnected socket")
			% socketId );
			return;
		}
	}

}


} }