//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include <Winsock2.h>
#include <ws2tcpip.h>

#include "EventResolve.h"
#include "Interface.h"
#include "EventEndResolve.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {


//-----------------------------------------------------------------------------
// class EventResolve
//-----------------------------------------------------------------------------
EventResolve::EventResolve(Socket& s, const struct sockaddr_in& f)
	: from(f)
	, socket(s)
{
}

void EventResolve::clean()
{
}

void EventResolve::process()
{
	Interface::global().eventManager.pushEvent( new EventEndResolve(socket, Interface::global().socketManager().resolveAddress(from), from) );
}


} }
