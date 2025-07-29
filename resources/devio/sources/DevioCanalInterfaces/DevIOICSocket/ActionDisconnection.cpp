//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "ActionDisconnection.h"
#include "EventSocket.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {

ActionDisconnection::ActionDisconnection(Socket& socket, DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest)
	: Action(socket)
	, m_disconnectionRequest(disconnectionRequest)
{
}

std::string ActionDisconnection::traceName() const
{
	return "disconnection";
}

void ActionDisconnection::clean()
{
}

Action::Result ActionDisconnection::start()
{
	if (!m_socket.connected())
	{
		Socket::AnalyserError(boost::format("Socket(%s): not connected") % m_socket.id);

		setDisconnectionStatus();
		return Failed;
	}

	if (m_socket.id.callAddress.find("-TLS") != std::string::npos)
	{
		Result result = m_socket.secureDisconnection();
		if (result == StillActive)
			return StillActive;
	}

	bool closing = m_socket.close();

	if (!closing)
		setDisconnectionStatus();

	return closing && Interface::global().overlapped() ? StillActive : Completed;
}

Action::Result ActionDisconnection::processEvent(const EventSocket & event)
{
	if (event.error == 0 || event.error == ERROR_NETNAME_DELETED || event.error == ERROR_CONNECTION_ABORTED || event.error == WSAECONNRESET)
	{
		if(event.kind == EventSocket::WriteComplete)
		{
			m_socket.socketNotification(event);
			if (m_socket.connected() && !m_socket.hasDataToSend())
			{
				bool closing = m_socket.close();

				if (!closing)
					setDisconnectionStatus();

				return closing && Interface::global().overlapped() ? StillActive : Completed;
			}
			else
				return StillActive;
		}

		m_socket.close();

		setDisconnectionStatus();
		return Completed;
	}

	Socket::AnalyserError(boost::format( "Socket(%s) : Error disconnecting : %s") % m_socket.id % event.error );
	return Failed;
}

void ActionDisconnection::setDisconnectionStatus()
{
//	m_socket.setStatus(DEVIO_DISCONNECTION);
	m_disconnectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	m_disconnectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
	m_disconnectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;

	if (m_disconnectionRequest->iCallback != 1)
		m_disconnectionRequest->ulContext = m_socket.id.handle;
	else
	{
		m_disconnectionRequest->ulContext = DEVIO_UNSIGNIFIANT;
		m_socket.setConnected(false);
	}
}
ActionDisconnectionOnTimeout::ActionDisconnectionOnTimeout(Socket& socket)
	: Action(socket)
{
}

std::string ActionDisconnectionOnTimeout::traceName() const
{
	return "disconnection on timeout";
}

void ActionDisconnectionOnTimeout::clean()
{
}

Action::Result ActionDisconnectionOnTimeout::start()
{
	if (m_socket.id.callAddress.find("-TLS") != std::string::npos)
	{
		Result result = m_socket.secureDisconnection();
		if (result == StillActive)
			return StillActive;
	}

	bool closing = m_socket.close();

	if (!closing)
		m_socket.notifyUnsolicitedDisconnection();

	return closing && Interface::global().overlapped() ? StillActive : Completed;
}

Action::Result ActionDisconnectionOnTimeout::processEvent(const EventSocket & event)
{
	if (event.error == 0 || event.error == ERROR_NETNAME_DELETED || event.error == ERROR_CONNECTION_ABORTED || event.error == WSAECONNRESET)
	{
		if(event.kind == EventSocket::WriteComplete)
		{
			m_socket.socketNotification(event);
			if (m_socket.connected() && !m_socket.hasDataToSend())
			{
				bool closing = m_socket.close();

				if (!closing)
					m_socket.notifyUnsolicitedDisconnection();

				return closing && Interface::global().overlapped() ? StillActive : Completed;
			}
			else
				return StillActive;
		}

		m_socket.close();

		m_socket.notifyUnsolicitedDisconnection();
		m_socket.setConnected(false);
		return Completed;
	}

	Socket::AnalyserError(boost::format( "Socket(%s) : Error disconnecting : %s") % m_socket.id % event.error );
	m_socket.notifyUnsolicitedDisconnection();
	m_socket.setConnected(false);
	return Failed;
}

} }
