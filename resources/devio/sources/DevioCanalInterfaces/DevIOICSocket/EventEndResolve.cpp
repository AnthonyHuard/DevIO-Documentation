//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "EventEndResolve.h"
#include "Interface.h"
#include "ActionSend.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {


//-----------------------------------------------------------------------------
// class EventEndResolve
//-----------------------------------------------------------------------------
EventEndResolve::EventEndResolve(Socket& s, const std::string& h, sockaddr_in f)
	: hostname(h)
	, socket(s)
	, from(f)
{
}

void EventEndResolve::clean()
{
}

void EventEndResolve::process()
{
	socket.processEvent(*this);
}


} }
