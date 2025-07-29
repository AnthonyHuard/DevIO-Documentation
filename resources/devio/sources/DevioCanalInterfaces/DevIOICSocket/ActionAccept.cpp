//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

// A SUPPRIMER

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "ActionAccept.h"
#include "EventSocket.h"
#include "EventResolve.h"
#include "EventEndResolve.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {

int ActionAccept::id = 0;

ActionAccept::ActionAccept(Socket& socket, SOCKET s, struct sockaddr_in& f)
	: Action(socket)
	, sid(s)
	, from(f)
	, idAction(++id)
{
}

ActionAccept::~ActionAccept()
{
}

std::string ActionAccept::traceName() const
{
	char buffer[15];
	return std::string("accept new connection ") + _itoa(idAction, buffer, 10);
}

void ActionAccept::clean()
{
 	Socket::AnalyserMsg(boost::format( "Socket(%s) : canceling accept on %d") % m_socket.id % sid );
}

Action::Result ActionAccept::start()
{
	Interface::global().dnsManager.pushEvent( new EventResolve(m_socket, from) );
	return StillActive;
}

Action::Result ActionAccept::processEvent(const EventSocket & evnt)
{
 	Socket::AnalyserMsg(boost::format( "Socket(%s) : incoming socket event %s,%ld") % m_socket.id % evnt.kindText() % evnt.serial );
	if (evnt.kind == EventSocket::Accept)
	{
		struct sockaddr_in from;
		Action::Result result = m_socket.doAccept(sid, from);
		if (result != Completed)
			return result;

		Interface::global().dnsManager.pushEvent( new EventResolve(m_socket, from) );
	}
	return StillActive;
}

Action::Result ActionAccept::processEvent(const EventEndResolve & evnt)
{
	return m_socket.doPostAccept(sid, evnt.hostname, ntohs(from.sin_port), evnt.from);
}

} }
