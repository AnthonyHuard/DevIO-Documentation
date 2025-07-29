//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "ActionSecureConnection.h"
#include "EventSocket.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {

ActionSecureConnection::ActionSecureConnection(Socket& socket, DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest)
	: ActionConnection(socket,connectionRequest)
	, m_connectionRequest(connectionRequest)
{
}

std::string ActionSecureConnection::traceName() const
{
	return "secure connection";
}

void ActionSecureConnection::clean()
{
}

Action::Result ActionSecureConnection::startSecureConnexion()
{
	Socket::AnalyserLogWrite(boost::format("DBG: Socket(%s): ActionSecureConnection::startSecureConnexion")
		% m_socket.id);

	Action::Result result = m_socket.secureConnect();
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

Action::Result ActionSecureConnection::processEvent(const EventSocket & event)
{
	Socket::AnalyserLogWrite(boost::format("DBG: Socket(%s): ActionSecureConnection::processEvent(%s,%ld)")
		% m_socket.id % event.kindText() % event.serial);

	if(event.error == 0)
	{
		switch (event.kind)
		{
		case EventSocket::Connect:
			if (Interface::global().overlapped())
				m_socket.startTimers();

			startSecureConnexion();
			m_socket.socketNotification(event);
			return StillActive;

		case EventSocket::WriteComplete:
			m_socket.socketNotification(event);
			return StillActive;

		case EventSocket::ReadComplete:
		
			m_socket.socketNotification(event);
			if (m_socket.connected())
			{
				m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
				m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
				m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_CONNECTION;

				m_socket.restartTimers();
				return Completed;
			}

			if (m_socket.doReadFailed())
			{
				m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
				m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
				m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;

				return m_socket.close() && Interface::global().overlapped() ? StillActive : (m_socket.startTimers(), Completed);
			}
		
			return StillActive;

		case EventSocket::Close:
			return Failed;
		default:
			break;
		}
	}

	Socket::AnalyserError(boost::format("Socket(%s): error %s on event %s,%ld")
		% m_socket.id
		% event.error
		% event.kindText()
		% event.serial);

	m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
	return Failed;
}

Action::Result ActionSecureConnection::processEvent(const EventTimerSocket & event)
{
	m_socket.close();
	m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
	return Failed;
}

} }
