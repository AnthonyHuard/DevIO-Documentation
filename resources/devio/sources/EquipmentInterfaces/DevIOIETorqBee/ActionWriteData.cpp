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

#include "Equipment.h"
#include "ActionWriteData.h"
#include "ActionWriteBloc.h"
#include "ActionWriteOneData.h"
#include "EventChannel.h"
#include "Interface.h"

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>
#include <fstream>
#include <sstream>
#include <boost/lexical_cast.hpp>
#include <regex>

namespace DevIO { namespace HSTechnikIE {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( (m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT) ||
		(m_readWriteRequest->aucBlocAddress[0] != '\0' && m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	if (m_readWriteRequest->aucBlocAddress[0] == '#')
		return startSubAction(new ActionWriteBloc(m_equipment, m_readWriteRequest), this, &ActionWriteData::subActionWriteBlocCompleted);

	m_currentData = 0;
	return startSubAction( new ActionWriteOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionWriteData::subActionWriteOneDataCompleted);
}

Action::Result ActionWriteData::subActionWriteBlocCompleted(Result subActionResult, ActionWriteBloc& subAction)
{
	return Completed;
}

Action::Result ActionWriteData::subActionWriteOneDataCompleted(Result subActionResult, ActionWriteOneData & subAction)
{
	m_readWriteRequest->sObject[m_currentData].usState = subAction.failureReason();
	m_currentData += 1;

	if (m_currentData >= m_readWriteRequest->usNumberOfData)
		return Completed;

	return startSubAction(new ActionWriteOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionWriteData::subActionWriteOneDataCompleted);
}

ActionWriteOneData::ActionWriteOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject)
	: ActionHSTechnik( equipment )
	, m_object(sObject)
{
}

std::string ActionWriteOneData::traceName() const
{
	return "writing one data";
}

Action::Result ActionWriteOneData::start()
{
	std::string command, description;
	m_failureReason = parseAddress(false, m_object, command, m_telegramId, m_telegramNumber, description);
	if (m_failureReason != DEVIO_OK)
		return Failed;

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

Action::Result ActionWriteOneData::processEvent(const EventChannel& evt)
{
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message received: %s") % m_equipment.id% frame;
	m_response += frame;

	std::regex re(";[A-Za-z0-9]{4};\r\n$");
	std::smatch mr;
	if (!std::regex_search(m_response, mr, re))
	{
		m_equipment.startTimer();
		return StillActive;
	}

	m_failureReason = parseResponse(false, m_object, m_response, m_telegramNumber);
	if (m_failureReason == DEVIO_NO_DATA)
	{
		m_failureReason = DEVIO_OK;
		m_equipment.stopTimer();
		m_response = "";
		return Completed;
	}
	
	m_equipment.stopTimer();
	m_response = "";
	return m_failureReason == DEVIO_OK ? Completed : Failed;
}

Action::Result ActionWriteOneData::processEvent(const EventTimerEquipment& evt)
{
	return ActionHSTechnik::processEvent(evt);
}

ActionWriteBloc::ActionWriteBloc(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionHSTechnik(equipment)
	, m_readWriteRequest(readWriteRequest)
{
}

std::string ActionWriteBloc::traceName() const
{
	return "writing bloc";
}

Action::Result ActionWriteBloc::start()
{
	std::string command, description;
	m_failureReason = parseAddress(false, (PSZ)m_readWriteRequest->aucBlocAddress, command, m_telegramId, m_telegramNumber, description);
	if (m_failureReason != DEVIO_OK)
		return Failed;

	if (m_telegramId != "RSEN") // Enable device
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Telegram id not found: %s (%s)") % m_equipment.id% command% description;
		m_equipment.startTimer();
		return Failed;
	}
	
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		auto& obj = m_readWriteRequest->sObject[i];
		if (std::string((PSZ)obj.aucAddress) == "programNumber")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_programNumber)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading program Number from data") % m_equipment.id;
				return Failed;
			}
		}
		else if (std::string((PSZ)obj.aucAddress) == "screws")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_numberScrews)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading screws from data") % m_equipment.id;
				return Failed;
			}
		}
		else if (std::string((PSZ)obj.aucAddress) == "vin")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_vin)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading vin from data") % m_equipment.id;
				return Failed;
			}
		}
		else if (std::string((PSZ)obj.aucAddress) == "reverseMode")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_reverseMode)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading reverse mode from data") % m_equipment.id;
				return Failed;
			}
		}
		else if (std::string((PSZ)obj.aucAddress) == "totalTime")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_totalTime)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading total time from data") % m_equipment.id;
				return Failed;
			}
		}
		else if (std::string((PSZ)obj.aucAddress) == "tablePosition")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_tablePosition)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading table position from data") % m_equipment.id;
				return Failed;
			}
		}
		else if (std::string((PSZ)obj.aucAddress) == "sendGraphCurve")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_sendGraphCurve)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading send graph/curve from data") % m_equipment.id;
				return Failed;
			}
		}
		else if (std::string((PSZ)obj.aucAddress) == "sendIndividualSteps")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_sendIndividualSteps)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading send individual steps from data") % m_equipment.id;
				return Failed;
			}
		}
	}

	command += ";" + m_programNumber;// Program number
	command += ";" + m_tablePosition;// Table position
	command += ";" + m_numberScrews;// Number of screws
	command += ";" + m_vin;// VIN
	command += ";" + m_errorsScrew;// Errors per screw
	command += ";" + m_reverseMode;// Reverse mode
	command += ";" + m_totalTime;// Total time
	command += ";" + m_sendGraphCurve;// Send graph/curve
	command += ";0";// Number of reverse cycles
	command += ";" + m_sendIndividualSteps;// Send individual steps
	command += ";0"; // Reserve

	if (Interface::global().noCRC())
		command += ";CCCC"; // CRC not be evaluated
	else
	{
		command += ";";
		command += m_equipment.crc16(reinterpret_cast<unsigned char*>(const_cast<char*>(command.c_str())), boost::lexical_cast<unsigned int>(command.size()));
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

Action::Result ActionWriteBloc::processEvent(const EventChannel& evt)
{
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message received: %s") % m_equipment.id% frame;
	m_response += frame;

	std::regex re(";[A-Za-z0-9]{4};\r\n$");
	std::smatch mr;
	if (!std::regex_search(m_response, mr, re))
	{
		m_equipment.startTimer();
		return StillActive;
	}

	m_failureReason = parseResponse(false, (PSZ)m_readWriteRequest->aucBlocAddress, m_response, m_telegramNumber);
	if (m_failureReason == DEVIO_NO_DATA)
	{
		m_failureReason = DEVIO_OK;
		m_equipment.stopTimer();
		m_response = "";
		return Completed;
	}

	m_equipment.stopTimer();
	m_response = "";
	return m_failureReason == DEVIO_OK ? Completed : Failed;
}

Action::Result ActionWriteBloc::processEvent(const EventTimerEquipment& evt)
{
	return ActionHSTechnik::processEvent(evt);
}
}}
