//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventTimerSocket.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {


//-----------------------------------------------------------------------------
// class EventSocket
//-----------------------------------------------------------------------------
EventTimerSocket::EventTimerSocket( const SocketId& id, const DevIOTimerEvent & timerEvent, Kind k )
	: DevIOTimerEvent(timerEvent)
	, kind(k)
	, socketId(id)
{
}

void EventTimerSocket::clean()
{
	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

static
char* kindText(int k)
{
	switch (k)
	{
	case EventTimerSocket::ActivityWarning:
		return "ActivityWarning";
	case EventTimerSocket::Activity:
		return "Activity";
	case EventTimerSocket::SessionWarning:
		return "SessionWarning";
	case EventTimerSocket::Session:
		return "Session";
	default:
		return "Invalid";
	};
}

void EventTimerSocket::process()
{
	Socket::AnalyserMsg(boost::format( " Processing EventTimerSocket(%s) for socket(%s)")
		% kindText(kind)
		% socketId );

	SocketAutoErasePtr socket = Interface::global().sockets.find(socketId);
/*
	if (!socket)
		return;

	switch (kind)
	{
	case ActivityWarning:
		socket->setStatus( DEVIO_WARNING_INACTIVITY_TIME );
		break;
	case Activity:
		socket->setStatus( DEVIO_TIMEOUT_ACTIVITY );
		socket->timeoutDisconnect();
		break;
	case SessionWarning:
		socket->setStatus( DEVIO_WARNING_SESSION_TIME );
		break;
	case Session:
		socket->setStatus( DEVIO_TIMEOUT_SESSION );
		socket->timeoutDisconnect();
		break;
	default:
		break;
	}
*/

	if (socket)
		socket->processEvent(*this);
	else
		Socket::AnalyserError(boost::format("Socket not found for %s") % socketId );
}

} }
