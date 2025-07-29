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
#include "DevIOKitTrace.h"
#include "Interface.h"


namespace DevIO { namespace IENull {

EventChannel::EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data( channelData )
{
}

void EventChannel::process()
{
	try
	{
		EquipmentAutoErasePtr equipment = Interface::global().equipments.find(data->aucChannelAddress, reinterpret_cast<const unsigned char *>(data.source()) );

		if ( !equipment )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment with ChannelAddress (%s) and channelInterface (%s) not connected" )
									% data->aucChannelAddress % data.source();
			clean();
			return;
		}
		
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n EventChannel for Equipment(%s)") % equipment->id;

		if (isDisconnection())
		{
			DevIOReqUnsollicitedCall( (PSZ)Interface::global().serverName().c_str(),
								DEVIO_RID_UNSOLLICITED_DISCONNECTION,
								(PSZ)equipment->id.channelInterface.c_str(),
								(PSZ)equipment->id.channelAddress.c_str(),
								(PSZ)equipment->id.equipmentAddress.c_str(),
								(PSZ)equipment->id.equipmentCallAddress.c_str());
			return;
		}


		if( ! equipment->isRunning() )
			equipment->startTimer(equipment->timeout());
		
		equipment->stopTimer();
		equipment->processEvent( *this );
	}
	catch( ... )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "EventChannel::process: Erreur !!");
	}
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
		{
			break;
		}
		
		default:
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Channel Status: %s")
				% channelStatusToText(data->sStatus.usChannel);
		}
	}
}

const char * EventChannel::channelStatusToText(USHORT channelStatus)
{
	switch ( channelStatus )
	{
		case DEVIO_OVERRUN_ERROR:		return "OVERRUN_ERROR";
		case DEVIO_PARITY_ERROR:		return "PARITY_ERROR";
		case DEVIO_FRAMING_ERROR:		return "FRAMING_ERROR";
		case DEVIO_INCOMING_CALL:		return "INCOMING_CALL";
		case DEVIO_CONNECTION:			return "CONNECTION";
		case DEVIO_DISCONNECTION:		return "DISCONNECTION";
		case DEVIO_ACCES_DENIED:		return "ACCES_DENIED";
		case DEVIO_NO_CARRIER:			return "NO_CARRIER";
		case DEVIO_LINE_BUSY:			return "LINE_BUSY";
		case DEVIO_NOT_READY:			return "NOT_READY";
		case DEVIO_HARDWARE_FAILURE:	return "HARDWARE_FAILURE";
		default:						return "Unknown";
	}
}

}}