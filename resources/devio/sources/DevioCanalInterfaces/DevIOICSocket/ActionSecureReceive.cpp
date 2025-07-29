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

#include "ActionSecureReceive.h"
#include "EventSocket.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {

ActionSecureReceive::ActionSecureReceive(Socket& socket, const std::string& data)
	: Action(socket)
	, m_data(data)
{
	m_bufferLen = 0;
}

ActionSecureReceive::~ActionSecureReceive()
{
}

std::string ActionSecureReceive::traceName() const
{
	return "receive";
}

void ActionSecureReceive::clean()
{
}

Action::Result ActionSecureReceive::start()
{
	return m_socket.SecureReceive(m_buffer, sizeof(m_buffer), m_bufferLen, m_data);
}

Action::Result ActionSecureReceive::processEvent(const EventSocket & event)
{
	if (event.kind == EventSocket::Close)
		m_socket.socketNotification(event);
	else if (event.kind == EventSocket::ReadComplete &&
		!m_socket.renegotiate())
	{
		return m_socket.decryptReceivedData(m_buffer, sizeof(m_buffer), m_bufferLen, event.data);
	}
	else if (m_socket.renegotiate())
	{
		if(event.kind == EventSocket::ReadComplete)
		{
			m_socket.socketNotification(event);
			if(m_socket.doReadFailed())
				return Failed;
			else
				return StillActive;
		}
		else if (event.kind == EventSocket::WriteComplete)
		{
			m_socket.socketNotification(event);
			return StillActive;
		}
	}

	return Completed;
}

Action::Result ActionSecureReceive::processEvent(const EventTimerSocket & event)
{
	m_socket.timeoutDisconnect();
	return Completed;
}

} }
