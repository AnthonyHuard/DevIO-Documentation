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
#include "ActionIncomingCall.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace DynaSAMIE {

EventChannel::EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data( channelData )
	, equipmentId(
			reinterpret_cast<const unsigned char *>(data.source()), 
			data->aucChannelAddress, 
			reinterpret_cast<const unsigned char *>(Interface::global().eqFromAddress((PSZ)data->aucEquipmentCallAddress, data->ulControlFlag).c_str()), 
			data->aucEquipmentCallAddress,
			data->ulControlFlag)
{
	if (equipmentId.equipmentAddress == "")
		equipmentId.equipmentAddress = Interface::global().eqFromAddress((PSZ)data->aucEquipmentCallAddress, 0);
}

EventChannel::EventChannel(const EquipmentId& id)
	: equipmentId(id)
{
}

USHORT EventChannel::channelStatus() const
{
	if (!data.valid())
		return DEVIO_DISCONNECTION;

	return data->sStatus.usChannel;
}

void EventChannel::process()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\n Equipment(%s) Processing EventChannel" ) % equipmentId;
	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	if ( !equipment )
	{
		Equipments& eqts = Interface::global().equipments;
		for (Equipments::iterator eit = eqts.begin(); eit != eqts.end(); ++eit)
		{
			if (eit->first.handle == equipmentId.handle || (equipmentId.handle == 0 && eit->first.equipmentCallAddress == equipmentId.equipmentCallAddress))
			{
				equipment = eit->second;
				break;
			}
		}

		if ( !equipment )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected (EventChannel)" ) % equipmentId;
			DevIOLnkDisconnect((PSZ) data.source(), (PSZ)data->aucEquipmentCallAddress, equipmentId.handle);

			return;
		}
	}

	if (equipment->id.handle != 0 && data->ulControlFlag != 0 && equipment->id.handle != data->ulControlFlag)
		return; // Ce n'est pas le socket courant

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
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Channel Data: %s\n") % oss.str().c_str();
//				% DevIO::kit::dump(data->abyFrame, data->ulNumberOfByte, "   ");*/
//			std::string frame = std::string((PSZ)data->abyFrame, data->ulNumberOfByte);
//			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Message received: %s\n") % frame;
			break;
		}
		
		default:
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Channel Status: %s")
				% DevIOStatus2Text((e_DEVIO_Status) data->sStatus.usChannel);
		}
	}
}

}}
