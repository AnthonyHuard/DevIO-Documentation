//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

// A SUPPRIMER

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "ActionSend.h"
#include "EventSocketNull.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICNull2 {

ActionSend::ActionSend(SocketNull& socket, DevIOAutoRequest<DEVIO_SRV_SEND> sendRequest)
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
	std::string trameToSend = std::string( reinterpret_cast<char *>( m_sendRequest->abyFrame ), m_sendRequest->ulNumberOfByte);
	Action::Result result = m_socket.send(trameToSend);

	std::string dataSendedHex = m_socket.asciiToHex(trameToSend);
	std::string trameToReceive = Interface::global().getTrameToReceive(dataSendedHex);
	m_socket.startTimer(Interface::global().getTimeToReceive()*trameToReceive.size());

	return Result::StillActive;
}

Action::Result ActionSend::processEvent(const EventTimerSocketNull & event)
{
	return m_socket.doRead();
}

} }
