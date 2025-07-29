//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "EventInitInterface.h"
#include "ActionInitInterface.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class EventInitInterface

DEFINE_DEVIO_ICMODEM_EVENT_DISPATCH( EventInitInterface )

EventInitInterface::EventInitInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest)
	: m_initInterfaceRequest( initInterfaceRequest )
{
}

bool EventInitInterface::followedByEventIncomingCallDestination() const
{
	for ( size_t index = 0; index != DEVIO_MAX_INCOMING_CALL_DESTINATION; ++index )
	{
		if (m_initInterfaceRequest->sChannel.ausEquipmentInterfaceNumber[ index ] != 0 &&
			m_initInterfaceRequest->sChannel.ausEquipmentInterfaceNumber[ index ] != DEVIO_UNSIGNIFIANT )
		{
			return true;
		}
	}

	return false;
}

void EventInitInterface::clean()
{
	m_initInterfaceRequest->sHeader.sStatus.usChannel = Interface::global().channel().status();
}

void EventInitInterface::process()
{
	DontNotifyChannelStatus dontNotifyChannelStatus;

	DevIOAnalyserLogWrite( "MSG: EventInitInterface" );

	startActionByChannel( new ActionInitInterface() );
	processByChannel( *this );

	m_initInterfaceRequest->sHeader.sStatus.usChannel = Interface::global().channel().status();
}


} }
