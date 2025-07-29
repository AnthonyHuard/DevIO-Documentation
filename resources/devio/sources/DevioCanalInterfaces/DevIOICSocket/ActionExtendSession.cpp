//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "ActionExtendSession.h"
#include "EventSocket.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {

ActionExtendSession::ActionExtendSession(Socket& socket, DevIOAutoRequest<DEVIO_SRV_CNX> extendSessionRequest)
	: Action(socket)
	, m_extendSessionRequest(extendSessionRequest)
{
}

std::string ActionExtendSession::traceName() const
{
	return "extend session";
}

void ActionExtendSession::clean()
{
}

Action::Result ActionExtendSession::start()
{
	if (!m_socket.connected())
	{
		Socket::AnalyserError(boost::format("Socket(%s): not connected") % m_socket.id);
		return Failed;
	}

	m_socket.sessionRestart();
	m_socket.setStatus( DEVIO_CONNECTION );

	return Completed;
}

} }
