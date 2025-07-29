//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "ActionDeconnect.h"
#include "EventSocketNull.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICNull2 {

ActionDeconnect::ActionDeconnect(SocketNull& socket, DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest)
	: Action(socket)
	, m_disconnectionRequest(disconnectionRequest)
{
}

std::string ActionDeconnect::traceName() const
{
	return "disconnection";
}

void ActionDeconnect::clean()
{
}

Action::Result ActionDeconnect::start()
{
	if (Interface::global().fixedDelay() == 0 && Interface::global().variableDelay() == 0)
	{
		m_socket.close();

		m_socket.setConnected(false);
		m_disconnectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
		m_disconnectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
		m_disconnectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;
		return Completed;
	}
	else
	{
		unsigned long delay = Interface::global().fixedDelay();
		if (Interface::global().variableDelay() != 0)
		{
			delay += (rand() * (unsigned long)Interface::global().variableDelay()) / RAND_MAX;
		}
		m_socket.startTimer(delay);

		return Action::StillActive;
	}
}

Action::Result ActionDeconnect::processEvent(const EventTimerSocketNull & event)
{
	m_socket.close();

	m_socket.setConnected(false);
	m_disconnectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	m_disconnectionRequest->sHeader.sStatus.usChannel = DEVIO_DISCONNECTION;
	m_disconnectionRequest->sHeader.sStatus.usEquipment = DEVIO_DISCONNECTION;

	return Action::Completed;
}

ActionDeconnectOnTimeout::ActionDeconnectOnTimeout(SocketNull& socket)
	: Action(socket)
{
}

std::string ActionDeconnectOnTimeout::traceName() const
{
	return "disconnection on timeout";
}

void ActionDeconnectOnTimeout::clean()
{
}

Action::Result ActionDeconnectOnTimeout::start()
{
	m_socket.close();
	m_socket.setConnected(false);
	m_socket.notifyUnsolicitedDisconnection();

	return Completed;
}

} }
