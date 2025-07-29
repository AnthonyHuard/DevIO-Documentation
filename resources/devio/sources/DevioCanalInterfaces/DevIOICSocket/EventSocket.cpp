//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventSocket.h"
#include "Interface.h"
#include "ActionConnection.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {

long EventSocket::nextSerial = 0;

//-----------------------------------------------------------------------------
// class EventSocket
//-----------------------------------------------------------------------------
EventSocket::EventSocket(Kind k, const SocketId& id, int e, void *ov)
	: kind(k)
	, error(e)
	, socketId(id)
	, overlapped(ov)
	, serial(++nextSerial)
{
	Socket::AnalyserLogWrite(boost::format( "DBG:  Creating EventSocket1(%s,%ld) for socket(%s)")
		% kindText(kind)
		% serial
		% socketId );
	std::string type = "";
	if(!socketId.callAddress.empty()) type = socketId.callAddress.substr(1,3);
	if (type != "TCP" && type != "TLS" && type != "UDP")
		DevIOAnalyserMsg( "    Malformed socketId");
}

EventSocket::EventSocket(Kind k, const SocketId& id, const std::string &d, void *ov)
	: kind(k)
	, error(0)
	, socketId(id)
	, data(d)
	, overlapped(ov)
	, serial(++nextSerial)
{
	Socket::AnalyserLogWrite(boost::format( "DBG:  Creating EventSocket2(%s,%ld) for socket(%s)")
		% kindText(kind)
		% serial
		% socketId );
	std::string type = "";
	if(!socketId.callAddress.empty()) type = socketId.callAddress.substr(1,3);
	if (type != "TCP" && type != "TLS" && type != "UDP")
		DevIOAnalyserMsg( "    Malformed socketId");
}

EventSocket::EventSocket(Kind k, const SocketId& id, const std::string &d, const std::string &f, void *ov)
	: kind(k)
	, error(0)
	, socketId(id)
	, data(d)
	, from(f)
	, overlapped(ov)
	, serial(++nextSerial)
{
	Socket::AnalyserLogWrite(boost::format( "DBG:  Creating EventSocket3(%s,%ld) for socket(%s)")
		% kindText(kind)
		% serial
		% socketId );
	std::string type = "";
	if(!socketId.callAddress.empty()) type = socketId.callAddress.substr(1,3);
	if (type != "TCP" && type != "TLS" && type != "UDP")
		DevIOAnalyserMsg( "    Malformed socketId");
}

void EventSocket::clean()
{
	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void EventSocket::process()
{
	Socket::AnalyserLogWrite(boost::format( "DBG:  Processing EventSocket(%s,%ld) for socket(%s)")
		% kindText(kind)
		% serial
		% socketId );
	std::string type = "";
	if(!socketId.callAddress.empty()) type = socketId.callAddress.substr(1,3);
	if (type != "TCP" && type != "TLS" && type != "UDP")
		DevIOAnalyserMsg( "    Malformed socketId");

	SocketAutoErasePtr socket = Interface::global().sockets.find(socketId);
	if (socket)
		socket->processEvent(*this);
	else
	{
		// Error
	}
}

char* EventSocket::kindText(int k)
{
	switch (k)
	{
	case Read:
		return "Read";
	case ReadWithData:
		return "ReadWithData";
	case Write:
		return "Write";
	case WriteWithData:
		return "WriteWithData";
	case Accept:
		return "Accept";
	case Connect:
		return "Connect";
	case Close:
		return "Close";
	case ReadComplete:
		return "ReadComplete";
	case WriteComplete:
		return "WriteComplete";
	case AcceptComplete:
		return "AcceptComplete";
	default:
		return "Invalid";
	};
}

} }
