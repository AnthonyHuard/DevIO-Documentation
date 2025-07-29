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

#include "TBoxIE/EventChannel.h"
#include "DevIOKitTrace.h"
#include "TBoxIE/Interface.h"
#include "TBoxIE/ActionIdent.h"
#include "TBoxIE/ActionConnect.h"
#include "TBoxIE/ActionDisconnect.h"
#include "TBoxIE/ActionSlaveIncomingData.h"


namespace DevIO { namespace TBoxIE {

EventChannel::EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data( channelData )
{
}

void EventChannel::process()
{
	trace();
	FileAlternateChannelId AlternateChannelId((PUCHAR)data.source(),data->aucChannelAddress,data->aucEquipmentCallAddress);
	FileAlternateChannelAutoErasePtr AltChannel = Interface::global().AlternateChannels.find(AlternateChannelId);
	if(this->isOk())
	{
		if(!AltChannel)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Processing EventChannel not found alternateChannel for:[%s]")%AlternateChannelId;
			if(Interface::global().parameters[ Interface::ParamIcTCP ]
				.in( (PSZ) data->aucEquipmentCallAddress )
				.isSet())
			{
				std::string strAddress( AlternateChannelId.channelAddress);
				std::string strcall(AlternateChannelId.equipmentCallAddress);
			
				EquipmentId eqId(strAddress,strcall);
				EquipmentAutoErasePtr equipment = Interface::global().equipments.find( eqId );
				if(equipment)
				{
					equipment->startAction( new ActionSlaveIncomingData(*equipment,data->ulNumberOfByte,(PCHAR) data->abyFrame ,AlternateChannelId.channelInterface) );
				}
			}
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Processing EventChannel send to alternateChannel [%s]")%AlternateChannelId;
			AltChannel->PushBuffer(data->ulNumberOfByte,(PCHAR) data->abyFrame);
		}
	}
	else
	{
		if(this->isIncomingCall())
		{
			if(!Interface::global().parameters[ Interface::ParamIcTCP ]
				.in( (PSZ) data->aucEquipmentCallAddress )
				.isSet())
			{
				std::string strAddress( AlternateChannelId.channelAddress);
				strAddress.insert(0,"Incoming_");
				std::string strcall("");
				EquipmentId eqId(strAddress,strcall);
				EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( eqId );
				equipment->startAction( new ActionIdent(*equipment,AlternateChannelId) );
			}
			else
			{
				std::string strAddress( AlternateChannelId.channelAddress);
				std::string strcall(AlternateChannelId.equipmentCallAddress);
			
				EquipmentId eqId(strAddress,strcall);
				EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( eqId );
				equipment->startAction( new ActionSlaveIncomingCall(*equipment,AlternateChannelId.channelInterface) );

				/*DevIOReqUnsollicitedCall(	(PSZ)   Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_CONNECTION,
										(PSZ) AlternateChannelId.channelInterface.c_str(),
										(PSZ) strAddress.c_str(),
										"",
										(PSZ) strcall.c_str());*/

			}
			
		}
		else if(this->isDisconnection())
		{
			if(AltChannel)
				AltChannel->SetDisconnect();

			std::string strAddress( AlternateChannelId.channelAddress);
			std::string strcall(AlternateChannelId.equipmentCallAddress);
			
			EquipmentId eqId(strAddress,strcall);
			EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( eqId );
			equipment->startAction( new ActionChannelDisconnection(*equipment,AlternateChannelId.channelInterface) );

			/*DevIOReqUnsollicitedCall(	(PSZ)   Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_DISCONNECTION,
										(PSZ) AlternateChannelId.channelInterface.c_str(),
										(PSZ) AlternateChannelId.channelAddress.c_str(),
										"",
										(PSZ) AlternateChannelId.equipmentCallAddress.c_str());*/
			if(AltChannel)
				AltChannel->PurgeBuffer();
		}
		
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
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventChannel. Data:\n%s")
				% DevIO::kit::dump(data->abyFrame, data->ulNumberOfByte, "   ");
			break;
		}
		
		default:
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Processing EventChannel. Status:\n%s")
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

} }
