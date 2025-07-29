//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif
#include "DevIoKitTime.h"
#include "ActionConnect.h"
#include "EventSocketNull.h"
#include "SocketNull.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICNull2 {

ActionConnect::ActionConnect(SocketNull & socket, DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest)
	: Action(socket)
	, m_connectionRequest(connectionRequest)
{
}

std::string ActionConnect::traceName() const
{
	return "connection";
}

void ActionConnect::clean()
{
}

Action::Result ActionConnect::start()
{
	if (Interface::global().fixedDelay() == 0 && Interface::global().variableDelay() == 0)
	{
		Action::Result result = m_socket.connect(*m_connectionRequest.data());
		
		m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
		m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
		m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_CONNECTION;
		m_socket.setConnected(true);

		return Action::Completed;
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

Action::Result ActionConnect::processEvent(const EventTimerSocketNull & event)
{
	Action::Result result = m_socket.connect(*m_connectionRequest.data());
	
	m_connectionRequest->sHeader.sStatus.usChannelInterface = DEVIO_OK;
	m_connectionRequest->sHeader.sStatus.usChannel = DEVIO_CONNECTION;
	m_connectionRequest->sHeader.sStatus.usEquipment = DEVIO_CONNECTION;
	m_socket.setConnected(true);

	return Action::Completed;
}

} }
