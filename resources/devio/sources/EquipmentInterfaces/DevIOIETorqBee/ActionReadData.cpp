//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "ActionReadData.h"
#include "ActionReadOneData.h"
#include "ActionReadOneBloc.h"
#include "Equipment.h"
#include "EventChannel.h"
#include "Interface.h"

#include <DevIOKit.h>
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <boost/regex.hpp>

namespace DevIO { namespace HSTechnikIE {

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

Action::Result ActionReadData::start()
{
	if (!checkEquipmentConnected())
	{
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if ((m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT) ||
		(m_readWriteRequest->aucBlocAddress[0] != '\0' && m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad IO Type for input")
			% m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	return Completed;
}

Action::Result ActionReadData::subActionReadOneBlocCompleted(Result subActionResult, ActionReadOneBloc& subAction)
{
	if (subActionResult == Failed && m_nbRetry < m_equipment.getRetryMax())
	{
		m_nbRetry += 1;
		return startSubAction(new ActionReadOneBloc(m_equipment, m_readWriteRequest), this, &ActionReadData::subActionReadOneBlocCompleted);
	}

	if (subActionResult == Failed)
	{
		setAllDataState(subAction.failureReason());
		return Failed;
	}

	m_nbRetry = 0;
	return Completed;
}

Action::Result ActionReadData::subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData& subAction)
{
	if (subActionResult == Failed && m_nbRetry < m_equipment.getRetryMax())
	{
		m_nbRetry += 1;
		return startSubAction(new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionReadData::subActionReadOneDataCompleted);
	}

	m_nbRetry = 0;
	m_readWriteRequest->sObject[m_currentData].usState = subAction.failureReason();
	m_currentData += 1;

	return startSubAction(new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionReadData::subActionReadOneDataCompleted);
}

ActionReadOneBloc::ActionReadOneBloc(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionHSTechnik(equipment)
	, m_readWriteRequest(readWriteRequest)
{
}

std::string ActionReadOneBloc::traceName() const
{
	return "reading one bloc";
}

Action::Result ActionReadOneBloc::start()
{
	std::string command;
	std::string description;
	std::string telegramId((PSZ)m_readWriteRequest->aucBlocAddress);
	if (strcmp((PSZ)m_readWriteRequest->aucBlocAddress, "#ARAL/VERSN") == 0)
		telegramId = "#RRAL/VERSN";

	m_failureReason = parseAddress(true, telegramId, command, m_telegramId, m_telegramNumber, description);
	if (m_failureReason != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : invalid address: %s") % m_equipment.id % (PSZ)m_readWriteRequest->aucBlocAddress;
		return Failed;
	}

	command += ";\r\n";
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message sent: %s (%s)") % m_equipment.id% command% description;


	m_failureReason = DevIOLnkSend((PSZ)m_equipment.id.channelInterface.c_str(),
		(PSZ)m_equipment.id.channelAddress.c_str(),
		(PSZ)m_equipment.id.equipmentCallAddress.c_str(),
		DEVIO_RID_SEND_WITH_NO_ACK,
		static_cast<ULONG>(command.size()),
		(PBYTE)command.data(),
		m_equipment.id.handle);

	m_equipment.startTimer();
	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

Action::Result ActionReadOneBloc::processEvent(const EventChannel& evt)
{
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message received: %s") % m_equipment.id% frame;
	m_response += std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);

	std::string telegramId((PSZ)m_readWriteRequest->aucBlocAddress);
	if (strcmp((PSZ)m_readWriteRequest->aucBlocAddress, "#ARAL/VERSN") == 0)
		telegramId = "#RRAL/VERSN";

	m_failureReason = parseResponse(true, telegramId, m_response, m_telegramNumber);

	m_equipment.stopTimer();
	return m_failureReason == DEVIO_OK ? Completed : Failed;
}

ActionReadOneData::ActionReadOneData(Equipment& equipment, DEVIO_SRV_OBJECT& sObject)
	: ActionHSTechnik(equipment)
	, m_object(sObject)
{
}

std::string ActionReadOneData::traceName() const
{
	return "reading one data";
}

Action::Result ActionReadOneData::start()
{
	std::string command, description, telegramId;
	m_failureReason = parseAddress(true, m_object, command, telegramId, m_telegramNumber, description);
	if (m_failureReason != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : invalid address: %s") % m_equipment.id % (PSZ)m_object.aucAddress;
		return Failed;
	}

	command += ";\r\n";
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message sent: %s (%s)") % m_equipment.id% command% description;


	m_failureReason = DevIOLnkSend((PSZ)m_equipment.id.channelInterface.c_str(),
		(PSZ)m_equipment.id.channelAddress.c_str(),
		(PSZ)m_equipment.id.equipmentCallAddress.c_str(),
		DEVIO_RID_SEND_WITH_NO_ACK,
		static_cast<ULONG>(command.size()),
		(PBYTE)command.data(),
		m_equipment.id.handle);

	m_equipment.startTimer();

	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

Action::Result ActionReadOneData::processEvent(const EventChannel& evt)
{
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message received: %s") % m_equipment.id% frame;

	m_response += frame;
	m_failureReason = parseResponse(true, m_object, m_response, m_telegramNumber);
	m_response = "";
	return m_failureReason == DEVIO_OK || m_failureReason == DEVIO_ILLEGAL || m_failureReason == DEVIO_NOT_AVAILABLE ? Completed : StillActive;
}

Action::Result ActionReadOneData::processEvent(const EventTimerEquipment& evt)
{
	return ActionHSTechnik::processEvent(evt);
}
}}
