//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventTimerSocketNull.h"
#include "Interface.h"
#include "ActionDeconnect.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICNull2 {


//-----------------------------------------------------------------------------
// class EventSocket
//-----------------------------------------------------------------------------
EventTimerSocketNull::EventTimerSocketNull( const SocketNullId& id, const DevIOTimerEvent & timerEvent, Kind k )
	: DevIOTimerEvent(timerEvent)
	, kind(k)
	, socketId(id)
{
}

void EventTimerSocketNull::clean()
{
	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void EventTimerSocketNull::process()
{
	SocketNullAutoErasePtr socket = Interface::global().sockets.find(socketId);
	if (!socket)
		return;

	switch (kind)
	{
	case ActivityWarning:
		socket->setStatus( DEVIO_WARNING_INACTIVITY_TIME );
		break;
	case Activity:
		socket->setStatus( DEVIO_TIMEOUT_ACTIVITY );
		socket->startAction( new ActionDeconnectOnTimeout(*socket) );
		break;
	case SessionWarning:
		socket->setStatus( DEVIO_WARNING_SESSION_TIME );
		break;
	case Session:
		socket->setStatus( DEVIO_TIMEOUT_SESSION );
		socket->startAction( new ActionDeconnectOnTimeout(*socket) );
		break;
	case ToResponse:
		socket->processEvent(*this);
		break;
	default:
		break;
	}

}

} }
