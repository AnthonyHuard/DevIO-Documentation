//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "ActionConnection.h"
#include "EventSocket.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {

ActionConnection::ActionConnection(Socket& socket, DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest, bool canStartTimers)
	: Action(socket)
	, m_connectionRequest(connectionRequest)
	, m_canStartTimers(canStartTimers)
{
}

std::string ActionConnection::traceName() const
{
	return "connection";
}

void ActionConnection::clean()
{
}

Action::Result ActionConnection::start()
{
	if (m_socket.connected())
	{
		Socket::AnalyserError(boost::format("Socket(%s): already connected") % m_socket.id);

		m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
		m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
		m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_CONNECTION;

		return Failed;
	}

	Action::Result result = m_socket.connect(*m_connectionRequest.data(), m_canStartTimers);
	if (result == Action::Completed)
	{
		m_socket.setConnected(true);
		m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
		m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
		m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_CONNECTION;

		return Completed;
	}

	if (result == Action::Failed)
	{
		m_socket.setConnected(false);
		m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
		m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
		m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
		return Failed;
	}

	return Action::StillActive;
}

Action::Result ActionConnection::processEvent(const EventSocket & event)
{
	if (event.kind == EventSocket::Write && !Interface::global().overlapped())
		return StillActive;

	if (event.kind == EventSocket::Connect && event.error == 0)
	{
		m_socket.setConnected(true);
		m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
		m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
		m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_CONNECTION;

		m_socket.socketNotification(event);

		if (Interface::global().overlapped())
			m_socket.startTimers();

		return Completed;
	}

	Socket::AnalyserError(boost::format("Socket(%s): error %s on event %s,%ld")
		% m_socket.id
		% event.error
		% event.kindText()
		% event.serial );

	m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
	return Failed;
}

} }
