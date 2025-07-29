//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventSocketNull.h"
#include "Interface.h"
#include "ActionConnect.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICNull2 {


//-----------------------------------------------------------------------------
// class EventSocket
//-----------------------------------------------------------------------------
EventSocketNull::EventSocketNull(Kind k, const SocketNullId& id, int e)
	: kind(k)
	, error(e)
	, socketId(id)
{
}

EventSocketNull::EventSocketNull(Kind k, const SocketNullId& id, const std::string &d)
	: kind(k)
	, error(0)
	, socketId(id)
	, data(d)
{
}

void EventSocketNull::clean()
{
	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void EventSocketNull::process()
{
	SocketNullAutoErasePtr socket = Interface::global().sockets.find(socketId);
	if (socket)
		socket->processEvent (*this);
	else
	{
		// Error
	}
}

} }
