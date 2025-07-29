//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

// A SUPPRIMER

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "ActionSend.h"
#include "EventSocket.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {

ActionSend::ActionSend(Socket& socket, DevIOAutoRequest<DEVIO_SRV_SEND> sendRequest)
	: Action(socket)
	, m_sendRequest(sendRequest)
{
}

std::string ActionSend::traceName() const
{
	return "send";
}

void ActionSend::clean()
{
}

Action::Result ActionSend::start()
{
	if (!m_socket.connected())
	{
		Socket::AnalyserError(boost::format("Socket(%s): not connected") % m_socket.id);
		return Failed;
	}

	Action::Result result = m_socket.send( std::string(
		reinterpret_cast<char *>( m_sendRequest->abyFrame ),
		m_sendRequest->ulNumberOfByte
		));

	return result;
}

Action::Result ActionSend::processEvent(const EventSocket & evnt)
{
	if (evnt.error != 0)
	{
		Socket::AnalyserError(boost::format("Socket(%s): error %s on event %s,%ld")
			% m_socket.id
			% evnt.error
			% evnt.kindText()
			% evnt.serial);
	}

	m_socket.socketNotification(evnt);

	return evnt.error == 0 ? (m_socket.hasDataToSend() ? StillActive : Completed) : Failed;
}

} }
