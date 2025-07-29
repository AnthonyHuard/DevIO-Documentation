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
   #pragma warning( disable : 4091 4786 4275 4503 4251)
#endif

#include "Interface.h"
#include "Equipment.h"
#include "EventTimerEquipment.h"
#include "EventChannel.h"
#include "ActionOnInactivity.h"
#include "ActionHSTechnik.h"
#include "ActionUnsollData.h"

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <boost/shared_array.hpp>
#include <boost/assign.hpp>
#include <boost/regex.hpp>
#include <boost/cast.hpp>
#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/split.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/archive/iterators/binary_from_base64.hpp>
#include <boost/archive/iterators/base64_from_binary.hpp>
#include <boost/archive/iterators/transform_width.hpp>
#include <boost/algorithm/string.hpp>

#include <iterator>
#include <regex>

namespace DevIO { namespace HSTechnikIE {

// Telegram ID from tool (TOOL → PC) - response to PC->TOOL request
const Equipment::TelegramIds Equipment::telegramResponseIds = {
	// Telegrams diagnosis 
	"RRAL/VERSN", // Read out response tool version
};

typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & evnt, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction( evnt );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd( result );
	}
	catch (const ServNT::Error &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e.what();

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}


	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}

Equipment::Equipment(const EquipmentId & aId)
	: id( aId )
	, m_handle(DEVIO_NO_HANDLE)
	, m_connected( false )
	, m_wrenchConnected(false)
	, m_pendingWrenchConnected(false)
	, m_renamed( false )
	, m_timer( 0 )
	, m_inactivityTimer(0)
	, m_version(1)
	, m_sendTelegramNumber(0)
	, m_recvTelegramNumber(0)
	, m_inactivityTimeout( Interface::global().inactivityTimeout() )
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
{
}

Equipment::~Equipment()
{
	if ( m_timer )
		delete m_timer;

	if (m_inactivityTimer)
		delete m_inactivityTimer;

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

std::string Equipment::lrZeropadd(const std::string& strValue, USHORT lng, bool RL)
{
	std::ostringstream oss;
	if (!RL || strValue.size() < lng)
	{
		if (RL)
			oss << std::setfill('0') << std::setw(lng) << strValue;
		else
			oss << std::setfill('0') << std::setw(lng) << strValue.size();
	}
	else
		return strValue;

	return oss.str();
}

bool Equipment::wrenchConnected() const
{
	return m_wrenchConnected;
}

void Equipment::setWrenchConnected(bool wrenchConnected)
{
	m_wrenchConnected = wrenchConnected;
}

bool Equipment::pendingWrenchConnected() const
{
	return m_pendingWrenchConnected;
}

void Equipment::setPendingWrenchConnected(bool pendingWrenchConnected)
{
	m_pendingWrenchConnected = pendingWrenchConnected;
}

bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected)
{
	m_connected = connected;
	if ( m_connected )
		startInactivityTimer();
	else
	{
		m_wrenchConnected = false;
		m_pendingWrenchConnected = false;
		stopInactivityTimer();
	}
}

void Equipment::setInactivityTimeout(unsigned long timeout)
{
	m_inactivityTimeout = timeout;
}

void Equipment::startTimer(unsigned long delay)
{
	if (delay == 0)
		delay = m_timeOut;

	if ( !m_timer )
		m_timer = new DevIOTimer(this, &Equipment::timerTimeout);

	m_timer->start(delay);
}

void Equipment::stopTimer()
{
	if ( m_timer )
	{
		delete m_timer;
		m_timer = 0;
	}
	startInactivityTimer();
}

std::string Equipment::decode64(const std::string& base64)
{
	using namespace boost::archive::iterators;
	using It = transform_width<binary_from_base64<std::string::const_iterator>, 8, 6>;
	return boost::algorithm::trim_right_copy_if(std::string(It(std::begin(base64)), It(std::end(base64))), [](char c) {
		return c == '\0';
		});
}

std::string Equipment::getCurveData(const std::string& dataPoints, USHORT numberOfSteps)
{
	std::string curveData = dataPoints;
	int i = 0;
	size_t pos = std::string::npos;
	unsigned short endPos = GRAPH_CURVE_ONE_STEP + ((numberOfSteps -1) * 9);
	while ((pos = curveData.find_first_of(';')) != std::string::npos && i < endPos)
	{
		size_t end = pos + 1; ++i;
		curveData.erase(curveData.begin(), curveData.begin() + end);
	}

	// Remove // ;[A-Za-z0-9]{4};\r\n from the end of curve data
	curveData.resize(curveData.length() - 8);
	if(Interface::global().traceAllData())
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Graph/Curve data: \n%s\n") % id% DevIO::kit::dump(curveData, "\t");
	return curveData;
}

std::string Equipment::getCurveDataRJIO(const std::string& dataPoints, USHORT numberOfSteps)
{
	std::string graphData = dataPoints;
	int i = 0;
	size_t pos = std::string::npos;

	unsigned short endPos = 52 + ((numberOfSteps - 1) * 37); // 52 = end loop for TG2
	while ((pos = graphData.find_first_of(';')) != std::string::npos && i < endPos)
	{
		size_t end = pos + 1; ++i;
		graphData.erase(graphData.begin(), graphData.begin() + end);
	}

	// Remove // ;[A-Za-z0-9]{4};\r\n from the end of Graph data
	graphData.resize(graphData.length() - 8);
	graphData = decode64(graphData);
	if (Interface::global().traceAllData())
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Graph data: \n%s\n") % id% DevIO::kit::dump(graphData, "\t");
	return graphData;
}

std::string Equipment::upperCase(std::string crc)
{
	std::string::iterator it;
	std::string outstring;
	for (it = crc.begin(); it != crc.end(); it++)
	{
		outstring += toupper(*it);
	}
	return lrZeropadd(outstring, 4, true);
}

bool Equipment::checkCRC16(const std::string& response, const std::string& crc)
{
	std::string str = response;
	str = str.substr(0, str.size() - 7);

	std::string calculatedCRC = crc16(reinterpret_cast<unsigned char*>(const_cast<char*>(str.c_str())), boost::lexical_cast<unsigned int>(str.size()));
	if (strcmp(calculatedCRC.c_str(), crc.c_str()) != 0) return false;
	return true;
}

bool Equipment::checkTelegramNumber(UINT telegramNumber, bool startMessage)
{
	if (startMessage || telegramNumber == (m_recvTelegramNumber + 1))
		m_recvTelegramNumber = telegramNumber;
	else if (telegramNumber < (m_recvTelegramNumber + 1))
	{
		// Response not expected for this case
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Telegram number: %d already received or missing, current: %d") % id% telegramNumber % (m_recvTelegramNumber + 1);
		return true;
	}
	else if (telegramNumber > (m_recvTelegramNumber + 1))
	{
		// Incorrect telegram number. Response not expected for this case, otherwise the message will not be resent
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Missing telegram number: %d, current: %d") % id % (m_recvTelegramNumber + 1) % telegramNumber;
		unsollicitedDisconnect();
		return false;
	}
	return true;
}

std::string Equipment::crc16(unsigned char* stringpointer, unsigned int stringlength)
{
	unsigned char byte;
	unsigned char mask;
	unsigned int crc;
	for (crc = 0; stringlength > 0; --stringlength, ++stringpointer)
	{
		byte = *stringpointer;
		for (mask = 0x01; mask; mask <<= 1)
		{
			if (byte & mask) crc ^= 0x0001;
			crc = (crc & 0x0001) ? (crc >> 1) ^ 0x8408 : crc >> 1;
		}
	}

	std::stringstream sCRC;
	sCRC << std::hex << crc;
	return upperCase(sCRC.str().c_str());
}

void Equipment::sendResponse(const std::string& responseId, UINT telegramNumber, const std::string& response, const std::string totalScrews)
{
	// PC->TOOL response
	std::string command = responseId;
	if (command.empty())
		return;

	command += ";" + lrZeropadd(boost::lexical_cast<std::string>(m_version), 2, true); // Version 
	command += ";" + id.equipmentAddress;
	command += ";" + boost::lexical_cast<std::string>(telegramNumber);
	command += ";" + response;
	// "total screws" for  Acknodlegement AJIO
	// RJIO; 1; 18470025; 2; 1; 0000; Test; 4294957189; 10; 1; 10106{total screws}; 100; ...; CCCC; \r\n
	if(!totalScrews.empty())
		command += ";" + totalScrews;
	
	if (Interface::global().noCRC())
		command += ";CCCC"; // CRC not be evaluated
	else
	{
		command += ";";
		command += crc16(reinterpret_cast<unsigned char*>(const_cast<char*>(command.c_str())), boost::lexical_cast<unsigned int>(command.size()));
	}
	command += ";\r\n";

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Telegram sent : %s") % id% command;
	USHORT failureReason = DevIOLnkSend((PSZ)id.channelInterface.c_str(),
		(PSZ)id.channelAddress.c_str(),
		(PSZ)id.equipmentCallAddress.c_str(),
		DEVIO_RID_SEND_WITH_NO_ACK,
		static_cast<ULONG>(command.size()),
		(PBYTE)command.data(),
		id.handle);
	if (failureReason != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : sendResponse(failed to send message)")
			% id;
		return;
	}
}

void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push( action );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::unsollicitedDisconnect()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : unsollicited disconnection") % id;

	USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall2(
		(PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		"",
		"",
		(PSZ)id.equipmentAddress.c_str(),
		"",
		(PSZ)Interface::global().internalName().c_str());

	if (unsollicitedCallResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s ): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
	}
	DevIOLnkDisconnect((PSZ)id.channelInterface.c_str(), (PSZ)id.equipmentCallAddress.c_str(), id.handle);
	setConnected(false);
}

void Equipment::processEvent(const EventTimerEquipment & evnt)
{
	if ( !m_timer || !evnt.isGeneratedBy( *m_timer ) ) return;

	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventChannel& evnt)
{
	if (evnt.channelStatus() == DEVIO_DISCONNECTION)
	{
		unsollicitedDisconnect();
		return;
	}

	if (m_actions.empty())
	{
		std::string data = std::string((PSZ)evnt.data->abyFrame, evnt.data->ulNumberOfByte);
		startAction(new ActionUnsollData(*this, data));
		return;
	}

	processEventForEquipment(evnt, *this, m_actions, &Equipment::startNextAction);
}

ULONG Equipment::getStringLength(size_t& dataNumber, size_t& additionalData, std::vector<std::string> dataPoints, ActionHSTechnik::RecordDesc recordDesc)
{
	ULONG ulLen = 0;
	for (ActionHSTechnik::RecordDesc::const_iterator ii = recordDesc.begin(); ii != recordDesc.end(); ++ii)
	{
		const ActionHSTechnik::RecordFieldDesc& desc = *ii;
		if (desc.index > dataNumber - 1) break;
		if (strcmp(desc.desc.c_str(), "Step error") == 0 || strcmp(desc.desc.c_str(), "Reason for shut-off") == 0 || strcmp(desc.desc.c_str(), "Curve error") == 0
			|| strcmp(desc.desc.c_str(), "Graph/curve TG to follow TG2") == 0)
		{
			ulLen += boost::numeric_cast<ULONG>((sizeof(USHORT) * Interface::global().errorSize()));
			additionalData++;
		}
		else if (desc.type == DEVIO_DATA_STRING)
		{
			if(strcmp(desc.desc.c_str(), "Message") == 0 || strcmp(desc.desc.c_str(), "Status") == 0)
				ulLen += boost::numeric_cast<ULONG>((sizeof(USHORT) * Interface::global().errorSize()));
			else
				ulLen += boost::numeric_cast<ULONG>((sizeof(USHORT) * dataPoints[desc.index].size()));
		}	
	}
	return ulLen;
}

void Equipment::sendUnsollicitedData(const std::string& response)
{
	try
	{
		startInactivityTimer();

		std::vector<std::string> dataPoints;
		dataPoints.reserve(response.size());
		boost::split(dataPoints, response, boost::is_any_of(";"), boost::token_compress_off);

		size_t dataNumber = dataPoints.size() - 2; // Ignore CRC & Terminator
		if (dataNumber < TELEGRAM_NUMBER + 1) return;

		std::string telegramId = dataPoints[TELEGRAM_ID];
		// Tool version at startup
		if (strcmp(telegramId.c_str(), "ARAL") == 0)
		{
			if (dataNumber < DIAG_STRUCTURE + 1) return;
			if (dataPoints[DIAG_STRUCTURE] != "VERSN") return;
			telegramId = "RRAL/VERSN";
		}

		auto it = ActionHSTechnik::commandList.find(telegramId);
		if (it == ActionHSTechnik::commandList.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Telegram ID not found/ not supported -> %s") % id% response;
			return;
		}
		ActionHSTechnik::RecordDesc recordDesc = it->second.recordDescription;

		bool rmsg = false;
		std::string rmsgSpoolData = std::string();
		if (telegramId == "RMSG")
		{
			// No CRC check for RMSG
			rmsg = true;
			// Manage exceptional data (count of telegrams in spool)
			if (dataPoints.size() - 2 > recordDesc.size())
			{
				dataNumber = recordDesc.size();
				rmsgSpoolData = response;

				int i = 0;
				size_t pos = std::string::npos;
				while ((pos = rmsgSpoolData.find_first_of(';')) != std::string::npos && i < recordDesc.size())
				{
					size_t end = pos + 1; ++i;
					rmsgSpoolData.erase(rmsgSpoolData.begin(), rmsgSpoolData.begin() + end);
				}
			}
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s) : Incoming telegram : %s") % id% it->second.description;
		// Check telegram number
		// Only for TOOL-> PC telegrams
		UINT telegramNumber = boost::lexical_cast<UINT>(dataPoints[TELEGRAM_NUMBER]);
		if (!Interface::global().nocheckTelegramNumber() && std::find(telegramResponseIds.begin(), telegramResponseIds.end(), telegramId) == telegramResponseIds.end()
			&& !checkTelegramNumber(telegramNumber, rmsg))
			return;

		// Check CRC (not check crc for RMSG)
		std::string crc = dataPoints[dataNumber];
		if (!rmsg && (strcmp(crc.c_str(), "CCCC") != 0) && !checkCRC16(response, crc))
			return sendResponse(it->second.responseId, telegramNumber, "A4", strcmp(telegramId.c_str(), "RJIO") == 0 ? dataPoints[RS_TOTAL_SCREWS] : ""); // Incorrect CRC value

		USHORT conversionFactor = 1000; //[Nm]
		USHORT numberOfSteps = 1;
		USHORT version = 1;
		if (telegramId == "RSIO" || telegramId == "RSNO" || telegramId == "RSAO" || telegramId == "RSZO")
		{
			// TG2 - 0x01 (16Bit Hex)/  TG1 - 1 -> taking into account date & time if exists	
			if (dataNumber < RS_STEPS + 1) return;
			if ((dataPoints.size() - 4 > 47)) version = 2;
			numberOfSteps = boost::lexical_cast<USHORT>(dataPoints[RS_STEPS]);
			// Number of data in step is 32 for TG1 & 37 for TG2 data -> [15-46] or [15-51]
			if (numberOfSteps > 1)
			{
				// Force last step in telegram
				unsigned short startPos = 15;
				unsigned short endPos = (version == 2 ? (startPos + (37 * (numberOfSteps - 1))) : (startPos + (32 * (numberOfSteps - 1))));
				dataPoints.erase(dataPoints.begin() + startPos, dataPoints.begin() + endPos);
				dataNumber = dataPoints.size() - 2;
			}
			// 1000 for [Nm], 8851 for [lbf.inch], 738 for [lbf.ft], 224800[lbf](32Bit Hex)
			conversionFactor = boost::lexical_cast<USHORT>(dataPoints[RS_CONVERSION_FACTOR]);
			if (version == 2) recordDesc = ActionHSTechnik::lastTighteningDescTG2;
		}
		else if (telegramId == "RJIO")
		{
			if (dataNumber < RS_STEPS + 1) return;
			version = 2;
			numberOfSteps = boost::lexical_cast<USHORT>(dataPoints[RS_STEPS]);
			// Number of data in step is 37 for TG2 data -> [15-51] for first step in telegram
			if (numberOfSteps > 1)
			{
				// Force last step in telegram
				unsigned short startPos = 15; //Start loop for steps
				unsigned short endPos = startPos + (37 * (numberOfSteps - 1)); // Index of the first parameter for the last step
				dataPoints.erase(dataPoints.begin() + startPos, dataPoints.begin() + endPos);
				dataNumber = dataPoints.size() - 2;
			}
			// RS_CONVERSION_FACTOR : Conversion factor ASCII (11) Not USED
		}
	
		// Check curve data
		ULONG ulLen = 0;
		size_t additionalData = 0;
		std::vector<float> torqueData, angleData, currentData, VCCData;
		std::vector<USHORT> stepNumbers; 
		std::vector<UINT> stepsStartIndicator;
		std::vector<float> actualTorque, actualCurrent, thresholdTorque;
		std::vector<ULONG> actualAngle, totalAngle, actualTime, thresholdTorqueIndicator;
		// Telegram graph/curve (File exists)
		if (strcmp(telegramId.c_str(), "RGRA") == 0 && dataPoints.size() > GRAPH_CURVE_ONE_STEP + 1)
		{
			numberOfSteps = boost::lexical_cast<USHORT>(dataPoints[GRAPH_CURVE_STEPS]);
			USHORT qtyColumns = boost::lexical_cast<USHORT>(dataPoints[GRAPH_CURVE_QYT_COLUMNS]);
			int step = 1;
			for (int i = 11; i < dataPoints.size(); i += 9, ++step)
			{
				if (step > numberOfSteps) break;
				if (i +1 < dataPoints.size())
				{
					stepNumbers.push_back(boost::lexical_cast<USHORT>(dataPoints[i +1]));
					ulLen += boost::numeric_cast<ULONG>(stepNumbers.size() * sizeof(USHORT));
				}
				if (i +2 < dataPoints.size())
				{
					stepsStartIndicator.push_back(boost::lexical_cast<UINT>(dataPoints[i +2]));
					ulLen += boost::numeric_cast<ULONG>(stepsStartIndicator.size() * sizeof(UINT));
				}
				if (i +3 < dataPoints.size())
				{
					int16_t at = boost::lexical_cast<int16_t>(dataPoints[i +3]);
					actualTorque.push_back((float)(short)at / 100);
					ulLen += boost::numeric_cast<ULONG>(actualTorque.size() * sizeof(float));
				}
				if (i +4 < dataPoints.size())
				{
					actualAngle.push_back(boost::lexical_cast<ULONG>(dataPoints[i +4]));
					ulLen += boost::numeric_cast<ULONG>(actualAngle.size() * sizeof(ULONG));
				}
				if (i +5 < dataPoints.size())
				{
					totalAngle.push_back(boost::lexical_cast<ULONG>(dataPoints[i +5]));
					ulLen += boost::numeric_cast<ULONG>(totalAngle.size() * sizeof(ULONG));
				}
				if (i +6 < dataPoints.size())
				{
					actualTime.push_back(boost::lexical_cast<ULONG>(dataPoints[i +6]));
					ulLen += boost::numeric_cast<ULONG>(actualTime.size() * sizeof(ULONG));
				}
				if (i +7 < dataPoints.size())
				{
					int16_t ac = boost::lexical_cast<int16_t>(dataPoints[i +7]);
					actualCurrent.push_back((float)(short)ac / 100);
					ulLen += boost::numeric_cast<ULONG>(actualCurrent.size() * sizeof(float));
				}
				if (i +8 < dataPoints.size())
				{
					int16_t tr = boost::lexical_cast<int16_t>(dataPoints[i +8]);
					thresholdTorque.push_back((float)(short)tr / 100);
					ulLen += boost::numeric_cast<ULONG>(thresholdTorque.size() * sizeof(float));
				}
				if (i +9< dataPoints.size())
				{
					thresholdTorqueIndicator.push_back(boost::lexical_cast<ULONG>(dataPoints[i +9]));
					ulLen += boost::numeric_cast<ULONG>(thresholdTorqueIndicator.size() * sizeof(ULONG));
				}
			}
			// Erase steps from dataPoints
			unsigned short startPos = 12;
			unsigned short endPos = startPos + (9 * numberOfSteps);
			dataPoints.erase(dataPoints.begin() + startPos, dataPoints.begin() + endPos);
			dataPoints.erase(dataPoints.begin() + 16, dataPoints.end());
			dataNumber = dataPoints.size() + 9;

			std::string curveData = getCurveData(response, numberOfSteps);
			for (int i = 0; i < curveData.size(); i+= qtyColumns *2)
			{
				// The data is transmitted in the “Little Endian” format. First the low-byte, the the high-byte of a 16 bit 
				if (i +2 < curveData.size())
				{
					int16_t torque = (int16_t)((int)curveData[i] & 0x00ff) | ((unsigned)curveData[i +1] << 8);
					torqueData.push_back((float)(short)torque/100);
				}
				if (qtyColumns > 1 && i +3 < curveData.size())
				{
					uint16_t angle = (uint16_t)((int)curveData[i +2] & 0x00ff) | ((unsigned)curveData[i +3] << 8);
					angleData.push_back((float)(unsigned short)angle/10);
				}
				if (qtyColumns > 2 && i +5 < curveData.size())
				{
					int16_t current = (int16_t)((int)curveData[i +4] & 0x00ff) | ((unsigned)curveData[i +5] << 8);
					currentData.push_back((float)(short)current /100);
				}
				if (qtyColumns > 3 && i +7 < curveData.size())
				{
					int16_t vcc = (int16_t)((int)curveData[i +6] & 0x00ff) | ((unsigned)curveData[i +7] << 8);
					VCCData.push_back((float)(short)vcc/100);
				}
			}
			recordDesc = ActionHSTechnik::graphCurveFileDesc;
			additionalData += 4;
			ulLen += boost::numeric_cast<ULONG>(torqueData.size() * sizeof(float) + angleData.size() * sizeof(float) + currentData.size() * sizeof(float) + VCCData.size() * sizeof(float));
		}

		std::string curveDataRJIO = std::string();
		if (strcmp(telegramId.c_str(), "RJIO") == 0)
		{
			curveDataRJIO = getCurveDataRJIO(response, numberOfSteps);
			// Erase graph data from dataPoints
			dataPoints.erase(dataPoints.begin() + 52, dataPoints.end()); // 52 = end loop for TG2
			dataNumber = dataPoints.size();
		}

		ulLen += getStringLength(dataNumber, additionalData, dataPoints, recordDesc);
		ulLen += boost::numeric_cast<ULONG>(sizeof(DEVIO_SRV_READ) + (dataNumber + additionalData - 1) * sizeof(DEVIO_SRV_OBJECT));

		DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(ulLen));
		memset(pSrvRead.get(), 0, ulLen);
		PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (dataNumber + additionalData - 1) * sizeof(DEVIO_SRV_OBJECT);

		pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
		pSrvRead->sHeader.sTimeResponse = DevIOTime::now();
		pSrvRead->hEquipmentHandle = handle();
		pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
		pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO = DEVIO_INPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
		pSrvRead->usNumberOfData = boost::numeric_cast<USHORT>(dataNumber + additionalData);
		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());

		std::ostringstream oss;
		oss << "#" << (it->second.blocAddress.empty()? telegramId : it->second.blocAddress);
		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), oss.str().c_str());

		DevIOTime now = DevIOTime::now();
		int i = 0;
		std::string shutOffReason, stepError, curveError, followTG2;
		for (ActionHSTechnik::RecordDesc::const_iterator ii = recordDesc.begin(); ii != recordDesc.end(); ++ii, ++i)
		{
			const ActionHSTechnik::RecordFieldDesc& desc = *ii;
			if (desc.index > dataNumber -1) break;

			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
			std::string dataPoint = dataPoints[desc.index];
			oss.str("");
			oss << "[" << std::dec << desc.index;
			if (desc.bit != -1)
				oss << "/" << std::dec << desc.bit;
			oss << "]";
			strcpy((PSZ)object.aucAddress, oss.str().c_str());
			object.sTime = now;
			object.usState = DEVIO_OK;
			object.usTypeIO = DEVIO_INPUT;
			object.usType = desc.type;
			object.hHandle = DEVIO_NO_HANDLE;
			if (object.usType == DEVIO_DATA_STRING)
			{
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLength = 0;
				if (strcmp(desc.desc.c_str(), "Message") == 0 || strcmp(desc.desc.c_str(), "Status") == 0)
					object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>((sizeof(USHORT) * Interface::global().errorSize()));
				else
					object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>((sizeof(USHORT) * dataPoint.size()));

				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;
			}

			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
			if (desc.bit == -1)
			{
				if (strcmp(desc.desc.c_str(), "Message") == 0)
				{
					// 0=Error notification, 1=Message, 2= Command
					std::string type = dataPoints[RMSG_TYPE];
					ActionHSTechnik::NotificationsDescMap notMap = ActionHSTechnik::MessageNotifications;
					if(type == "0") notMap = ActionHSTechnik::ErrorNotification;
					if(type == "2") notMap = ActionHSTechnik::CommandNotifications;

					unsigned long long field;
					std::istringstream iss(dataPoint);
					iss >> std::hex >> field;
					std::string message = std::string();
					for (auto s = notMap.begin(); s != notMap.end(); ++s)
					{
						if ((field & s->first) == s->first) message += s->second.desc +";";
					}
					object.usState = devioValue << message;
				}
				else if (strcmp(desc.desc.c_str(), "Status") == 0)
				{
					unsigned long long field;
					std::istringstream iss(dataPoint);
					iss >> std::hex >> field;
					std::string status = std::string();
					for (auto s = ActionHSTechnik::StatusNotifications.begin(); s != ActionHSTechnik::StatusNotifications.end(); ++s)
					{
						if ((field & s->first) == s->first) status += s->second.desc + ";";
					}
					object.usState = devioValue << status;
				}
				else if (strcmp(desc.desc.c_str(), "Step error") == 0)
				{
					UINT field;
					std::istringstream iss(dataPoint);
					iss >> std::hex >> field;
					object.usState = devioValue << field;
					for (auto s = ActionHSTechnik::stepErrorDesc.begin(); s != ActionHSTechnik::stepErrorDesc.end(); ++s)
					{
						if((field & s->first) == s->first) stepError += s->second.desc + ";";
					}
				}
				else if (strcmp(desc.desc.c_str(), "Reason for shut-off") == 0)
				{
					UINT field;
					std::istringstream iss(dataPoint);
					iss >> std::hex >> field;
					object.usState = devioValue << field;
					for (auto s = ActionHSTechnik::shutOffDesc.begin(); s != ActionHSTechnik::shutOffDesc.end(); ++s)
					{
						if ((field & s->first) == s->first) shutOffReason += s->second.desc + ";";
					}
				}
				else if (strcmp(desc.desc.c_str(), "Curve error") == 0)
				{
					UINT field;
					std::istringstream iss(dataPoint);
					iss >> std::hex >> field;
					object.usState = devioValue << field;
					for (auto s = ActionHSTechnik::CurveErrorDesc.begin(); s != ActionHSTechnik::CurveErrorDesc.end(); ++s)
					{
						if ((field & s->first) == s->first) curveError += s->second.desc + ";";
					}
				}
				else if (strcmp(desc.desc.c_str(), "Graph/curve TG to follow TG2") == 0)
				{
					USHORT field;
					std::istringstream iss(dataPoint);
					iss >> std::hex >> field;
					object.usState = devioValue << field;
					for (auto s = ActionHSTechnik::CurveTG2.begin(); s != ActionHSTechnik::CurveTG2.end(); ++s)
					{
						if ((field & s->first) == s->first) followTG2 += s->second.desc + ";";
					}
				}
				else if (desc.bHex)
				{
					int field;
					std::istringstream iss(dataPoint);
					iss >> std::hex >> field;
					if (!desc.bConversionFactor)
						object.usState = devioValue << (desc.coef > 0 ? ((float)field/(float)desc.coef) : field);
					else
						object.usState = devioValue << (desc.coef > 0 ? ((((float)field/(float)desc.coef)/1000)*(float)conversionFactor) : (((float)field/1000)*(float)conversionFactor));
				}
				else if (desc.coef)
				{
					int field = 0;
					boost::regex numeric("[0-9]+");
					if (dataPoint != "" && boost::regex_match(dataPoint, numeric))
						field = atoi(dataPoint.c_str());

					if(!desc.bConversionFactor)
						object.usState = devioValue << (float)field/(float)desc.coef;
					else
						object.usState = devioValue << ((((float)field /(float)desc.coef)/1000)*(float)conversionFactor);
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

		if (strcmp(telegramId.c_str(), "RGRA") == 0)
		{
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "[16]");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(stepNumbers.size() * sizeof(USHORT));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << stepNumbers;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "[17]");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_UINT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(stepsStartIndicator.size() * sizeof(UINT));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << stepsStartIndicator;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "[18]");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(actualTorque.size() * sizeof(float));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << actualTorque;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "[19]");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_ULONG;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(actualAngle.size() * sizeof(ULONG));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << actualAngle;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "[20]");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_ULONG;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(totalAngle.size() * sizeof(ULONG));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << totalAngle;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "[21]");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_ULONG;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(actualTime.size() * sizeof(ULONG));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << actualTime;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "[22]");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(actualCurrent.size() * sizeof(float));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << actualCurrent;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "[23]");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(thresholdTorque.size() * sizeof(float));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << thresholdTorque;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "[24]");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_ULONG;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(thresholdTorqueIndicator.size() * sizeof(ULONG));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << thresholdTorqueIndicator;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "TORQUE");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(torqueData.size() * sizeof(float));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << torqueData;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "ANGLE");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(angleData.size() * sizeof(float));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << angleData;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "CURRENT");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
				object.sValue.sBuffer.usLength = boost::numeric_cast<USHORT>((currentData.size() / 2) * sizeof(float));
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(currentData.size() * sizeof(float));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << currentData;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "VCC");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_ARRAY;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
				object.sValue.sBuffer.usLength = boost::numeric_cast<USHORT>((VCCData.size() / 2) * sizeof(float));
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(VCCData.size() * sizeof(float));
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << VCCData;
			}
		}
		if (telegramId == "RSIO" || telegramId == "RSNO" || telegramId == "RSAO" || telegramId == "RSZO"
			|| telegramId == "RJIO")
		{
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "STEP-ERROR");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_STRING;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(2 * stepError.size());
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << stepError;
				i++;
			}
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "SHUTOFF-REASON");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_STRING;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(2 * shutOffReason.size());
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << shutOffReason;
				i++;
			}
			if(version == 2)
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "CURVE-ERROR");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_STRING;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(2 * curveError.size());
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << curveError;
				i++;
			}
			if (version == 2)
			{
				DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
				strcpy((PSZ)object.aucAddress, "FOLLOW-TG2");
				object.sTime = now;
				object.usState = DEVIO_OK;
				object.usTypeIO = DEVIO_INPUT;
				object.usType = DEVIO_DATA_STRING;
				object.hHandle = DEVIO_NO_HANDLE;
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLength = 0;
				object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(2 * followTG2.size());
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;

				DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				object.usState = devioValue << followTG2;
			}
		}

		DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_READ,
			pSrvRead.get(),
			ulLen,
			DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	
		if (telegramId == "RJIO")
		{
			sendUnsollicitedDataGraph(curveDataRJIO, dataPoints);
			sendResponse(it->second.responseId, telegramNumber, "OK", dataPoints[RS_TOTAL_SCREWS]);
		}
		else if(telegramId == "RSIO" || telegramId == "RSNO" || telegramId == "RSAO" || telegramId == "RSZO")
			sendResponse(it->second.responseId, telegramNumber, "OK");

		if (it->second.responseId == "AMSG")
			setWrenchConnected(true);
		
		if (!rmsgSpoolData.empty()) 
			sendUnsollicitedData(rmsgSpoolData);
	}
	catch (const std::exception& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) :Error while send UnsollicitedData(%s)")
			% id
			% e.what();
	}
}

void Equipment::sendUnsollicitedDataGraph(const std::string& curveData, std::vector<std::string> dataPoints)
{
	std::string telegramId = boost::lexical_cast<std::string>(dataPoints[TELEGRAM_ID]);
	size_t dataSize = curveData.size() / 12;
#define SET_SIZE(data)						\
		data.push_back(decltype (data)::value_type()); \
		data.back().reserve(dataSize); \

	std::list<std::vector<float>> torqueData, staticTorqueData, angleData, currentData, VCCData;
	std::list<std::vector<uint8_t>> step, targetDirection, actualDirection, sensorType;	
	for (int i = 0; i < curveData.size(); i += 12)
	{
		if (torqueData.empty() || torqueData.back().size() >= 16383)
		{
			SET_SIZE(torqueData);
			SET_SIZE(staticTorqueData);
			SET_SIZE(angleData);
			SET_SIZE(currentData);
			SET_SIZE(VCCData);
			SET_SIZE(step);
			SET_SIZE(targetDirection);
			SET_SIZE(actualDirection);
			SET_SIZE(sensorType);
		}
		std::string curve = curveData.substr(i, 11);
		const CURVE_DATA& data = reinterpret_cast<const CURVE_DATA&>(*curve.data());
		step.back().push_back(data.status.bits.step);
		targetDirection.back().push_back(data.status.bits.targetDirection);
		actualDirection.back().push_back(data.status.bits.actualDirection);
		sensorType.back().push_back(data.status.bits.sensorType);
		staticTorqueData.back().push_back((float)data.staticTorque / 100); //value should be divided by 100
		angleData.back().push_back((float)data.angle / 4); //value should be divided by 4
		torqueData.back().push_back((float)data.dynamicTorque / 100); //value should be divided by 100
		currentData.back().push_back((float)data.current / 100); //value should be divided by 100
		VCCData.back().push_back((float)data.voltage / 100); //value should be divided by 100
	}

	size_t numberOfData = 9 * torqueData.size() + 4; // 4 -> id, version, tool Number& telegram Number
	ULONG ulLen = boost::numeric_cast<ULONG>(sizeof(DEVIO_SRV_READ) + (numberOfData - 1) * sizeof(DEVIO_SRV_OBJECT));
	ulLen += boost::numeric_cast<ULONG>(taille(torqueData) * sizeof(float) + taille(staticTorqueData) * sizeof(float) + taille(angleData) * sizeof(float) + taille(currentData) * sizeof(float) + taille(VCCData) * sizeof(float));
	ulLen += boost::numeric_cast<ULONG>(taille(step) * sizeof(USHORT) + taille(targetDirection) * sizeof(USHORT) + taille(actualDirection) * sizeof(USHORT) + taille(sensorType) * sizeof(USHORT));
	ulLen += boost::numeric_cast<ULONG>(telegramId.size() * sizeof(USHORT));

	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead((PDEVIO_SRV_READ)DevIOMemAlloc(ulLen));
	memset(pSrvRead.get(), 0, ulLen);
	PCHAR pvData = ((PCHAR)pSrvRead.get()) + sizeof(DEVIO_SRV_READ) + (numberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);

	pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
	pSrvRead->sHeader.sTimeResponse = DevIOTime::now();
	pSrvRead->hEquipmentHandle = handle();
	pSrvRead->hBlocHandle = DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO = DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	pSrvRead->usNumberOfData = boost::numeric_cast<USHORT>(numberOfData);
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "#RGRA");

	DevIOTime now = DevIOTime::now();
	int i = 0;
	{
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, "[0]");
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_STRING;
		object.hHandle = DEVIO_NO_HANDLE;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(2 * telegramId.size());
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << telegramId;
		i++;
	}
	{
		USHORT version = boost::lexical_cast<USHORT>(dataPoints[VERSION]);
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, "[1]");
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_USHORT;
		object.hHandle = DEVIO_NO_HANDLE;
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << version;
		i++;
	}
	{
		ULONG toolNumber = boost::lexical_cast<ULONG>(dataPoints[TOOL_NUMBER]);
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, "[2]");
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ULONG;
		object.hHandle = DEVIO_NO_HANDLE;
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << toolNumber;
		i++;
	}
	{
		UINT telegramNumber = boost::lexical_cast<UINT>(dataPoints[TELEGRAM_NUMBER]);
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, "[3]");
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_UINT;
		object.hHandle = DEVIO_NO_HANDLE;
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << telegramNumber;
		i++;
	}
	int n = 0;
	for (auto const& s : step)
	{
		std::ostringstream oss;
		oss << "STEP";
		if (n > 0) oss << "-" << n;
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.hHandle = DEVIO_NO_HANDLE;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(s.size() * sizeof(USHORT));
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << s;
		i++; n++;
	}
	n = 0;
	for (auto const& t : targetDirection)
	{
		std::ostringstream oss;
		oss << "TARGET-DIRECTION";
		if (n > 0) oss << "-" << n;
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.hHandle = DEVIO_NO_HANDLE;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(t.size() * sizeof(USHORT));
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << t;
		i++; n++;
	}
	n = 0;
	for (auto const& a : actualDirection)
	{
		std::ostringstream oss;
		oss << "ACTUAL-DIRECTION";
		if (n > 0) oss << "-" << n;
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.hHandle = DEVIO_NO_HANDLE;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(a.size() * sizeof(USHORT));
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << a;
		i++; n++;
	}
	n = 0;
	for (auto const& s : sensorType)
	{
		std::ostringstream oss;
		oss << "SENSOR-TYPE";
		if (n > 0) oss << "-" << n;
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.hHandle = DEVIO_NO_HANDLE;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(s.size() * sizeof(USHORT));
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << s;
		i++; n++;
	}
	n = 0;
	for (auto const& t : staticTorqueData)
	{
		std::ostringstream oss;
		oss << "STATIC-TORQUE";
		if (n > 0) oss << "-" << n;
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.hHandle = DEVIO_NO_HANDLE;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(t.size() * sizeof(float));
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << t;
		i++; n++;
	}
	n = 0;
	for (auto const& t : torqueData)
	{
		std::ostringstream oss;
		oss << "TORQUE";
		if (n > 0) oss << "-" << n;
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.hHandle = DEVIO_NO_HANDLE;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(t.size() * sizeof(float));
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << t;
		i++; n++;
	}
	n = 0;
	for (auto const& a : angleData)
	{
		std::ostringstream oss;
		oss << "ANGLE";
		if (n > 0) oss << "-" << n;
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.hHandle = DEVIO_NO_HANDLE;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(a.size() * sizeof(float));
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << a;
		i++; n++;
	}
	n = 0;
	for (auto const& c : currentData)
	{
		std::ostringstream oss;
		oss << "CURRENT";
		if (n > 0) oss << "-" << n;
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.hHandle = DEVIO_NO_HANDLE;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
		object.sValue.sBuffer.usLength = 0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(c.size() * sizeof(float));
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << c;
		i++; n++;
	}
	n = 0;
	for (auto const& v : VCCData)
	{
		std::ostringstream oss;
		oss << "VCC";
		if (n > 0) oss << "-" << n;
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usState = DEVIO_OK;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_ARRAY;
		object.hHandle = DEVIO_NO_HANDLE;
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_FLOAT;
		object.sValue.sBuffer.usLength =0;
		object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(v.size() * sizeof(float));
		object.sValue.sBuffer.pvData = pvData;
		pvData += object.sValue.sBuffer.usLengthMax;

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
		object.usState = devioValue << v;
		i++; n++;
	}

	DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		pSrvRead.get(),
		ulLen,
		DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
}

void Equipment::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if ( result == Action::StillActive )
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd( result );
		}
		catch (const ServNT::Error &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}
		catch (const std::exception &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e.what();

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Equipment::timerTimeout(const DevIOTimerEvent & evnt)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment(id, evnt ) );
}

void Equipment::processEvent(const EventTimerEquipmentInactivity& event)
{
	if (!m_inactivityTimer || !event.isGeneratedBy(*m_inactivityTimer)) return;

	// Envoyer la demande de déconnexion non sollicitée à DevIO
	unsollicitedDisconnect();

	while (!m_actions.empty())
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

void Equipment::inactivityTimerTimeout(const DevIOTimerEvent& event)
{
	Interface::global().eventManager.pushEvent(new EventTimerEquipmentInactivity(id, event));
}

void Equipment::startInactivityTimer(unsigned long duration)
{
	if (duration == 0)
		duration = m_inactivityTimeout;
	if (duration != 0)
	{
		if (!m_inactivityTimer)
			m_inactivityTimer = new DevIOTimer(this, &Equipment::inactivityTimerTimeout);

		m_inactivityTimer->start(duration * 1000UL);
	}
}

void Equipment::stopInactivityTimer()
{
	if (m_inactivityTimer != 0)
		m_inactivityTimer->stop();
}

bool Equipment::setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	std::string equipParameters = (PCSTR)connectRequest->sEquipment[0].aucParameters;
	Interface::global().parameters[Interface::ParamEqProtocolVersion].in(equipParameters.c_str()).getValue(m_version);
	return true;
}

void Equipment::renameTo(const EquipmentId& id)
{
	newId = id;
	m_renamed = true;
}

void Equipment::renameOk()
{
	m_renamed = false;
	const_cast<EquipmentId&>(id) = newId;
	newId = EquipmentId();
}
}}
