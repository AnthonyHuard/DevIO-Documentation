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
#pragma warning( disable : 4275 4251 )
#endif

#include "ActionUnsollData.h"
#include "ActionReadTelegram.h"
#include "ActionReadVersion.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventChannel.h"

#include <boost/shared_array.hpp>
#include <boost/assign.hpp>
#include <boost/regex.hpp>
#include <boost/cast.hpp>
#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/regex.hpp>
#include <boost/algorithm/string/split.hpp>
#include <boost/lexical_cast.hpp>

#include <DevIOKitValue.h>
#include <DevIOKitTrace.h>

#include <regex>

namespace DevIO { namespace HSTechnikIE {

ActionUnsollData::ActionUnsollData(Equipment& equipment, const std::string& frame, bool rmsg)
	: Action(equipment)
	, m_frame(frame)
{
}

std::string ActionUnsollData::traceName() const
{
	return "unsolicited data";
}

Action::Result ActionUnsollData::start()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : ActionUnsollData::start Telegram received: %s") % m_equipment.id% m_frame;
	std::regex re(";[A-Za-z0-9]{4};\r\n$");
	std::smatch mr;
	if (!std::regex_search(m_frame, mr, re))
	{
		m_equipment.startTimer();
		return StillActive;
	}

	//	RSIO;01;24320095;25;19;0000;histo01;0;2;1;500;1;0;1000;1;2;ES;OK;? ? ? ;0;0;1;0;0;0;0;0;0;180;545;180;0;0;0;20;0;0;396;0;0;100;0;0;100;0;0;200;5B6B;[CR][LF]
	//	RSIO;01;24320095;25;19;0000;histo01;0;2;1;500;1;0;1000;1;2;ES;OK;? ? ? ;0;0;1;0;0;0;0;0;0;180;545;180;0;0;0;20;0;0;396;0;0;100;0;0;100;0;0;200;5B6B;[CR][LF]
	return decodeTelegram(m_frame);
}

Action::Result ActionUnsollData::decodeTelegram(const std::string& response)
{
	m_telegrams.reserve(response.size());
	boost::algorithm::split_regex(m_telegrams, response, boost::regex(";\r\n"));
	if (m_telegrams.size() == 0) return Completed;

	std::string frame = *m_telegrams.begin();
	m_telegrams.erase(m_telegrams.begin());
	if (!frame.empty())
	{
		frame += ";\r\n";
		return startSubAction(new ActionReadTelegram(m_equipment, frame), this, &ActionUnsollData::subActionReadTelegramCompleted);
	}
	return Completed;
}

Action::Result ActionUnsollData::subActionReadTelegramCompleted(Result subActionResult, ActionReadTelegram& subAction)
{
	if (m_telegrams.size() == 0)
		return Completed;

	std::string frame = *m_telegrams.begin();
	m_telegrams.erase(m_telegrams.begin());
	if (!frame.empty())
	{
		frame += ";\r\n";
		return startSubAction(new ActionReadTelegram(m_equipment, frame), this, &ActionUnsollData::subActionReadTelegramCompleted);
	}
	return Completed;
}

Action::Result ActionUnsollData::processEvent(const EventChannel& evt)
{
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	if (Interface::global().traceAllData())
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : ActionUnsollData::processEvent Telegram received: %s") % m_equipment.id% frame;

	m_frame += frame;
	std::regex re(";[A-Za-z0-9]{4};\r\n$");
	std::smatch mr;
	if (!std::regex_search(m_frame, mr, re))
	{
		m_equipment.startTimer();
		return StillActive;
	}

	m_equipment.stopTimer();
	//	RSIO;01;24320095;25;19;0000;histo01;0;2;1;500;1;0;1000;1;2;ES;OK;? ? ? ;0;0;1;0;0;0;0;0;0;180;545;180;0;0;0;20;0;0;396;0;0;100;0;0;100;0;0;200;5B6B;[CR][LF]
	//	RSIO;01;24320095;25;19;0000;histo01;0;2;1;500;1;0;1000;1;2;ES;OK;? ? ? ;0;0;1;0;0;0;0;0;0;180;545;180;0;0;0;20;0;0;396;0;0;100;0;0;100;0;0;200;5B6B;[CR][LF]
	return decodeTelegram(m_frame);
}

Action::Result ActionUnsollData::processEvent(const EventTimerEquipment& evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionUnsollData :: action time out(Action unsoll data)") % m_equipment.id;
	return Failed;
}

ActionReadTelegram::ActionReadTelegram(Equipment& equipment, const std::string& frame, bool rmsg)
	: Action(equipment)
	, m_frame(frame)
{
}

std::string ActionReadTelegram::traceName() const
{
	return "read telegram";
}

Action::Result ActionReadTelegram::start()
{
	m_equipment.sendUnsollicitedData(m_frame);
	return Completed;
}

ActionReadVersion::ActionReadVersion(Equipment& equipment)
	: Action(equipment)
{
}

std::string ActionReadVersion::traceName() const
{
	return "read tool version";
}

Action::Result ActionReadVersion::start()
{
	m_equipment.startTimer();
	m_telegramNumber = m_equipment.sendTelegramNumber()++;
	// Read out tool version
	std::string command = "RRAL";
	command += ";" + m_equipment.lrZeropadd(boost::lexical_cast<std::string>(m_equipment.version()), 2, true); // Version 
	command += ";" + m_equipment.id.equipmentAddress;
	command += ";" + boost::lexical_cast<std::string>(m_telegramNumber);
	command += ";VERSN;0;0;0;0";

	if (Interface::global().noCRC())
		command += ";CCCC"; // CRC not be evaluatedm_failureReason
	else
	{
		command += ";";
		command += m_equipment.crc16(reinterpret_cast<unsigned char*>(const_cast<char*>(command.c_str())), boost::lexical_cast<unsigned int>(command.size()));
	}
	command += ";\r\n";

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Telegram sent : %s") % m_equipment.id% command;
	USHORT failureReason = DevIOLnkSend((PSZ)m_equipment.id.channelInterface.c_str(),
		(PSZ)m_equipment.id.channelAddress.c_str(),
		(PSZ)m_equipment.id.equipmentCallAddress.c_str(),
		DEVIO_RID_SEND_WITH_NO_ACK,
		static_cast<ULONG>(command.size()),
		(PBYTE)command.data(),
		m_equipment.id.handle);
	return failureReason == DEVIO_OK ? StillActive : Failed;
}
Action::Result ActionReadVersion::processEvent(const EventChannel& evt)
{
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Telegram received(Read out tool version): %s") % m_equipment.id% frame;
	
	auto it = ActionHSTechnik::commandList.find("RRAL/VERSN");
	if (it == ActionHSTechnik::commandList.end())
		return Failed;

	if (!readTelegram(it->second, "VERSN", frame, m_telegramNumber))
		return Failed;

	m_equipment.stopTimer();
	return Completed;
}

Action::Result ActionReadVersion::processEvent(const EventTimerEquipment& evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionReadVersion :: action time out(Read out version)") % m_equipment.id;
	return Failed;
}

bool ActionReadVersion::readTelegram(ActionHSTechnik::CommandDesc const& cd, std::string const& parameter, const std::string& response, USHORT telegramNumber)
{
	std::vector<std::string> dataPoints;
	dataPoints.reserve(dataPoints.size());
	boost::split(dataPoints, response, boost::is_any_of(";"), boost::token_compress_off);

	size_t dataNumber = dataPoints.size() - 2; // ignore CRC & Terminator
	if (dataNumber < TELEGRAM_NUMBER + 1) return false;

	USHORT tg = boost::lexical_cast<USHORT>(dataPoints[TELEGRAM_NUMBER]);
	if (telegramNumber != tg)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Incorrect telegram number: %d, requested: %d")
			% m_equipment.id% tg% telegramNumber;
		m_equipment.sendResponse("SERR", telegramNumber, "A2"); // Incorrect telegram number
		return false;
	}

	ULONG usLen = boost::numeric_cast<ULONG>(sizeof(DEVIO_SRV_READ) + (dataNumber - 1) * sizeof(DEVIO_SRV_OBJECT));
	for (ActionHSTechnik::RecordDesc::const_iterator ii = cd.recordDescription.begin(); ii != cd.recordDescription.end(); ++ii)
	{
		const ActionHSTechnik::RecordFieldDesc& desc = *ii;
		if (desc.index > dataNumber - 1) break;
		if (desc.type == DEVIO_DATA_STRING) usLen += boost::numeric_cast<ULONG>(sizeof(USHORT) * dataPoints[desc.index].size());
	}

	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
	memset(pSrvRead.get(), 0, usLen);
	PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (dataNumber - 1) * sizeof(DEVIO_SRV_OBJECT);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->sHeader.sTimeResponse = DevIOTime::now();
	pSrvRead->hEquipmentHandle = m_equipment.handle();
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pSrvRead->usNumberOfData = boost::numeric_cast<USHORT>(dataNumber);
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), m_equipment.id.equipmentAddress.c_str());

	std::ostringstream oss;
	oss << "#" << (cd.blocAddress.empty() ? cd.responseId : cd.blocAddress);
	if (!cd.hasParameter) oss << "/" << parameter;

	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), oss.str().c_str());

	DevIOTime now = DevIOTime::now();
	int i = 0;
	for (ActionHSTechnik::RecordDesc::const_iterator ii = cd.recordDescription.begin(); ii != cd.recordDescription.end(); ++ii, ++i)
	{
		const ActionHSTechnik::RecordFieldDesc& desc = *ii;
		if (desc.index > dataNumber - 1) break;

		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		std::string dataPoint = dataPoints[desc.index];
		oss.str("");
		oss << "[" << std::dec << desc.index;
		oss << "]";
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = desc.type;
		object.hHandle = DEVIO_NO_HANDLE;
		if (object.usType == DEVIO_DATA_STRING)
		{
			object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			object.sValue.sBuffer.usLength = 0;
			object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(2 * dataPoint.size());
			object.sValue.sBuffer.pvData = pvData;
			pvData += object.sValue.sBuffer.usLengthMax;
		}

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		if (desc.bit == -1)
		{
			if (desc.bHex)
			{
				int field;
				std::istringstream iss(dataPoint);
				iss >> std::hex >> field;
				object.usState = devioValue << (desc.coef > 0 ? ((float)field / (float)desc.coef) : field);
			}
			else if (desc.coef)
			{
				int field = 0;
				boost::regex numeric("[0-9]+");
				if (dataPoint != "" && boost::regex_match(dataPoint, numeric))
					field = atoi(dataPoint.c_str());

				object.usState = devioValue << (float)field / (float)desc.coef;
			}
			else
				object.usState = devioValue << dataPoint;
		}
		else
		{
			DevIO::kit::AutoValue receivedValue(static_cast<e_DEVIO_Objects>(DEVIO_DATA_ULONG));
			USHORT state = receivedValue << dataPoint;
			if (state == DEVIO_OK)
			{
				ULONG bitField;
				receivedValue >> bitField;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << ((bitField & (1 << desc.bit)) == 0 ? false : true);
			}
			else
				object.usState = DEVIO_NO_OK;
		}
	}

	DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		pSrvRead.get(),
		usLen,
		DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	return true;
}
}}
