//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "EventIncomingCallDestination.h"
#include "Interface.h"
#include "ActionIncomingCallDestination.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {


//-----------------------------------------------------------------------------
// class EventConnection
//-----------------------------------------------------------------------------
EventIncomingCallDestination::EventIncomingCallDestination(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingCallDestinationRequest)
	: m_incomingCallDestinationRequest( incomingCallDestinationRequest )
{
}

void EventIncomingCallDestination::process()
{
	for ( USHORT index = 0; index != m_incomingCallDestinationRequest->usNumberOfEquipmentInterface; ++index )
	{
		std::string ieParameter = reinterpret_cast<const char *>( m_incomingCallDestinationRequest->aucEquipmentInterfaceParameters[ index ] );
		const char * ieName = reinterpret_cast<const char *>( m_incomingCallDestinationRequest->aucEquipmentInterface[ index ] );

		std::string listeningPort;
		if ( Interface::global().parameters[Interface::ParamIcdTcp].in(ieParameter.c_str()).getValue(listeningPort) )
		{
			SocketId socketId( std::string("-TCP ") + listeningPort );
			SocketAutoErasePtr socket = Interface::global().sockets.findOrCreate( socketId );

			socket->startAction( new ActionIncomingCallDestination( *socket, ieName ) );
		}
		else if ( Interface::global().parameters[Interface::ParamIcdUdp].in(ieParameter.c_str()).getValue(listeningPort) )
		{
			SocketId socketId( std::string("-UDP ") + listeningPort );
			SocketAutoErasePtr socket = Interface::global().sockets.findOrCreate( socketId );

			socket->startAction( new ActionIncomingCallDestination( *socket, ieName ) );
		}
		else if ( Interface::global().parameters[Interface::ParamIcdTls].in(ieParameter.c_str()).getValue(listeningPort) )
		{
			SocketId socketId( std::string("-TLS ") + listeningPort );
			SocketAutoErasePtr socket = Interface::global().sockets.findOrCreate( socketId );

			std::string cert = "";
			Interface::global().parameters[Interface::ParamIcCert].in(ieParameter.c_str()).getValue(cert);
			socket->startAction( new ActionIncomingCallDestination( *socket, ieName, cert ) );
		}
	}
}
}}
