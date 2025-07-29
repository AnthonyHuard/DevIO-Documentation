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

#include <boost/shared_array.hpp>
#include <boost/assign.hpp>
#include <boost/regex.hpp>
#include <boost/cast.hpp>
#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/split.hpp>
#include <boost/lexical_cast.hpp>

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>
namespace DevIO { namespace HSTechnikIE {

// Telegram ID from tool (TOOL → PC) 
const EventChannel::TelegramIds EventChannel::telegramIds = {
	"RSCN", 
	"RSIO", 
	"RSNO", 
	"RGRA", 
	"RMSG", 
	"RSAO", 
	"RSZO", 
	"LIFE", 
	"ARAL", 
	"ADSC", 
	"ASDI",
	"ASEN",
	"SERR",
	"RJIO"};

EventChannel::EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data( channelData )
{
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
	//DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s) Processing EventChannel") % data->aucEquipmentCallAddress;

	// Header -> ID;Version;{Tool number};Telegram number;...
	std::string frame = std::string((PSZ)data->abyFrame, data->ulNumberOfByte);
	std::string wrenchId;
	std::string telegramId;
	if (!frame.empty())
	{
		std::vector<std::string> frameData;
		boost::split(frameData, frame, boost::is_any_of(";"), boost::token_compress_off);

		telegramId = boost::lexical_cast<std::string>(frameData[TELEGRAM_ID]);
		wrenchId = (frameData.size() >= 3 && std::find(telegramIds.begin(), telegramIds.end(), telegramId) != telegramIds.end())
			? boost::lexical_cast<std::string>(frameData[TOOL_NUMBER])
			: std::string();

		if (wrenchId == "")
			wrenchId = Interface::global().eqFromAddress((PSZ)data->aucEquipmentCallAddress, data->ulControlFlag).c_str();

		if (wrenchId == "")
			wrenchId = Interface::global().eqFromAddress((PSZ)data->aucEquipmentCallAddress, 0);
	}
	else if (channelStatus() == DEVIO_DISCONNECTION)
	{
		wrenchId = Interface::global().eqFromAddress((PSZ)data->aucEquipmentCallAddress, data->ulControlFlag).c_str();

		if (wrenchId == "")
			wrenchId = Interface::global().eqFromAddress((PSZ)data->aucEquipmentCallAddress, 0);
	}
	else
		return;

	EquipmentId equipmentId(
		reinterpret_cast<const unsigned char*>(data.source()),
		data->aucChannelAddress,
		reinterpret_cast<const unsigned char*>(wrenchId.c_str()),
		data->aucEquipmentCallAddress,
		data->ulControlFlag);

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if (!equipment)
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

		if (!equipment)
		{
			if (strcmp(telegramId.c_str(), "RMSG") == 0)
			{
				equipment = Interface::global().equipments.findOrCreate(equipmentId);
				equipment->startInactivityTimer(5);
				equipment->startAction(new ActionIncomingCall(*equipment, frame));
				return;
			}

			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) not connected (EventChannel) -> %s") % equipmentId % frame;
			DevIOLnkDisconnect((PSZ)data.source(), (PSZ)data->aucEquipmentCallAddress, equipmentId.handle);
			return;
		}
	}

	if (equipment->id.handle != 0 && data->ulControlFlag != 0 && equipment->id.handle != data->ulControlFlag)
		return; // Ce n'est pas le socket courant

	if (equipment->wrenchConnected() || equipment->pendingWrenchConnected())
	{
		equipment->stopInactivityTimer();
		equipment->startInactivityTimer();
		equipment->processEvent(*this);
		return;
	}

	if (Interface::global().traceAllData())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) not connected (EventChannel-wrench not connected) -> %s") % equipmentId% frame;
		return;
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
			break;
		default:
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Channel Status: %s")
				% DevIOStatus2Text((e_DEVIO_Status) data->sStatus.usChannel);
		}
	}
}

}}
