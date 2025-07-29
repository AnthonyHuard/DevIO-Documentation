//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventDisconnection.h"
#include "Interface.h"
#include "ActionDisconnection.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {


//-----------------------------------------------------------------------------
// class EventDisconnection
//-----------------------------------------------------------------------------
EventDisconnection::EventDisconnection(DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest)
	: m_disconnectionRequest( disconnectionRequest )
{
}

void EventDisconnection::clean()
{
	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void EventDisconnection::process()
{
	SocketId socketId(
		m_disconnectionRequest->aucEquipmentCallAddress, m_disconnectionRequest->ulContext != DEVIO_UNSIGNIFIANT ? m_disconnectionRequest->ulContext : 0 );

	Socket::AnalyserLogWrite(boost::format("MSG: EventDisconnection - disconnecting <%s> for <%s><%s>")
			% socketId
			% m_disconnectionRequest->aucEquipmentName
			% m_disconnectionRequest->aucEquipmentAddress );

	SocketAutoErasePtr socket = Interface::global().sockets.find( socketId );
	if (!socket)
	{
/*		//Pas de valeur ajoutée
		Socket::AnalyserError(boost::format("Socket(%s): disconnection for unconnected socket")
			% socketId );
*/
		// Pour les canaux déjà déconnectés
		m_disconnectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
		m_disconnectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
		m_disconnectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;

		return;
	}

	socket->startAction( new ActionDisconnection(*socket, m_disconnectionRequest) );
}


} }
