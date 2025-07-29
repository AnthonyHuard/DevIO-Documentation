//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "ActionIncomingCallDestination.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {

ActionIncomingCallDestination::ActionIncomingCallDestination(Socket& socket, const std::string& destination, const std::string& cert)
	: Action(socket)
	, m_destination(destination)
	, m_cert(cert)
{
}

std::string ActionIncomingCallDestination::traceName() const
{
	return "incoming call destination to " + m_destination;
}

void ActionIncomingCallDestination::clean()
{
}

Action::Result ActionIncomingCallDestination::start()
{
//	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventQuit");

	if (!m_socket.initialize( m_destination, m_cert ))
		return Failed;

	return Completed;
}

}}
