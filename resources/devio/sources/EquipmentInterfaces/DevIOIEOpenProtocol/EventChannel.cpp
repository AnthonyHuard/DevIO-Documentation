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
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "EventChannel.h"
#include "Interface.h"
#include "Equipments.h"


#include <DevIOKitTrace.h>

namespace DevIO { namespace IEOpenProtocol {

EventChannel::EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data( channelData )
{
}

void EventChannel::process()
{
	EquipmentId equipmentId(
			reinterpret_cast<const unsigned char *>(data.source()), 
			data->aucChannelAddress, 
			reinterpret_cast<const unsigned char *>(""), 
			data->aucEquipmentCallAddress );
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN, "\nEquipment (%s) Processing EventChannel" ) % equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nEquipment (%s) not connected (EventChannel)" ) % equipmentId;
		return;
	}
		
	equipment->processEvent( *this );
}

bool EventChannel::isOk() const
{
	return data->sStatus.usChannel == DEVIO_OK;
}

bool EventChannel::isIncomingCall() const
{
	return data->sStatus.usChannel == DEVIO_INCOMING_CALL;
}

bool EventChannel::isDisconnection() const
{
	switch ( data->sStatus.usChannel )
	{
		case DEVIO_DISCONNECTION:
		case DEVIO_ACCES_DENIED:
		case DEVIO_NO_CARRIER:
		case DEVIO_LINE_BUSY:
		case DEVIO_NOT_READY:
		case DEVIO_HARDWARE_FAILURE:
			return true;
	}
	
	return false;
}

bool EventChannel::isError() const
{
	switch ( data->sStatus.usChannel )
	{
		case DEVIO_OVERRUN_ERROR:
		case DEVIO_PARITY_ERROR:
		case DEVIO_FRAMING_ERROR:
			return true;
	}
	
	return false;
}

void EventChannel::trace()
{
	switch ( data->sStatus.usChannel )
	{
		case DEVIO_OK:
		{/*
			std::ostringstream oss;
			oss << std::hex << std::setw( 2 ) << std::setfill( '0' ) << data->ulNumberOfByte;
			for ( ULONG i = 0; i < data->ulNumberOfByte; ++i )
			{
				oss << std::hex << std::setw( 2 ) << std::setfill( '0' ) << USHORT( data->abyFrame[i] );
			}
			oss << std::ends;
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nChannel Data: %s\n") % oss.str().c_str();
//				% DevIO::kit::dump(data->abyFrame, data->ulNumberOfByte, "   ");*/
//			std::string frame = std::string((PSZ)data->abyFrame, data->ulNumberOfByte);
//			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nMessage received: %s\n") % frame;
			break;
		}
		
		default:
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nChannel Status: %s")
				% DevIOStatus2Text((e_DEVIO_Status) data->sStatus.usChannel);
		}
	}
}

}}
