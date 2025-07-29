//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4996)
#endif

#include "Equipment.h"
#include "ActionWriteData.h"
#include "ActionWriteOneData.h"
#include "ActionReadOneData.h"
#include "ActionWriteMID7414.h"
#include "ActionWriteJsonPset.h"
#include "ActionWriteDisplayText.h"
#include "ActionWriteMID0019.h"
#include "ActionSubByBloc.h"
#include "EventChannel.h"

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <jsoncons_ext/jsonpath/jsonpath.hpp>

namespace DevIO { namespace IEOpenProtocol {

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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	boost::cmatch m; 
	if (boost::regex_match((PSZ)m_readWriteRequest->aucBlocAddress, m, boost::regex("MID0019(?:/([0-9][0-9][0-9][0-9]))?")))
		return startSubAction(new ActionWriteMID0019(m_equipment, m_readWriteRequest, m.str(1)), this, &ActionWriteData::subActionWriteMID0019Completed);
	if (_stricmp((PSZ)m_readWriteRequest->aucBlocAddress, "MID7413") == 0 || _stricmp((PSZ)m_readWriteRequest->aucBlocAddress, "MID7414") == 0)
		return startSubAction(new ActionWriteMID7414(m_equipment, m_readWriteRequest), this, &ActionWriteData::subActionWriteMID7414Completed);
	else if (boost::regex_match((PSZ)m_readWriteRequest->aucBlocAddress, m, boost::regex("MID2500(?:/([0-9][0-9][0-9][0-9]))?")))
		return startSubAction(new ActionWriteJsonPset(m_equipment, m_readWriteRequest, m.str(1)), this, &ActionWriteData::subActionWriteJsonPsetCompleted);
	else if (_stricmp((PSZ)m_readWriteRequest->aucBlocAddress, "MID0111") == 0)
		return startSubAction(new ActionWriteDisplayText(m_equipment, m_readWriteRequest), this, &ActionWriteData::subActionWriteDisplayTextCompleted);
	else if (std::string("SUBSCRIPTIONS") == (PSZ)m_readWriteRequest->aucBlocAddress)
		return startSubAction(new ActionSubByBloc(m_equipment, m_readWriteRequest, false, false), this, &ActionWriteData::subActionSubscriptionsCompleted);

	m_currentData = 0;

	return startSubAction( new ActionWriteOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionWriteData::subActionWriteOneDataCompleted);
}

Action::Result ActionWriteData::subActionWriteMID0019Completed(Result subActionResult, ActionWriteMID0019& subAction)
{
	return Completed;
}

Action::Result ActionWriteData::subActionWriteMID7414Completed(Result subActionResult, ActionWriteMID7414 & subAction)
{
	return Completed;
}

Action::Result ActionWriteData::subActionSubscriptionsCompleted(Result subActionResult, ActionSubByBloc& subAction)
{
	return Completed;
}

Action::Result ActionWriteData::subActionWriteJsonPsetCompleted(Result subActionResult, ActionWriteJsonPset& subAction)
{
	DevIOTime now = DevIOTime::now();
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		auto& obj = m_readWriteRequest->sObject[i];
		if (std::string((PSZ)obj.aucAddress) != "PSET#" && subActionResult == Failed)
			obj.usState = DEVIO_ILLEGAL;
		else
			obj.usState = DEVIO_OK;
	}

	return Completed;
}

Action::Result ActionWriteData::subActionWriteDisplayTextCompleted(Result subActionResult, ActionWriteDisplayText& subAction)
{
	return Completed;
}

Action::Result ActionWriteData::subActionWriteOneDataCompleted(Result subActionResult, ActionWriteOneData & subAction)
{
	m_readWriteRequest->sObject[m_currentData].usState = subAction.failureReason();
	m_currentData += 1;

	if (m_currentData >= m_readWriteRequest->usNumberOfData)
		return Completed;

	return startSubAction( new ActionWriteOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionWriteData::subActionWriteOneDataCompleted);
}

ActionWriteOneData::ActionWriteOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, std::string const& parameters)
	: ActionData( equipment )
	, m_object(sObject)
	, m_parameters(parameters)
{
}

std::string ActionWriteOneData::traceName() const
{
	return "writing one data";
}

Action::Result ActionWriteOneData::start()
{
	m_equipment.startTimer();
	std::string command;
	m_failureReason = parseAddress(false, m_object, command, m_midCodeResponse, m_parameters);

	if (m_failureReason == DEVIO_BUSY)
		return Completed; // JSon¨PSet
	else if (m_failureReason != DEVIO_OK)
		return Failed;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : MID sent: (%s) ") % m_equipment.id % command;
	command += '\0';
	m_midCode = command.substr(4, 4);

	m_failureReason = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
								(PSZ) m_equipment.id.channelAddress.c_str(),
								(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( command.size() ),
								(PBYTE) command.data(),
								0 );
	
	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

Action::Result ActionWriteOneData::processEvent(const EventChannel & evt)
{
	if (evt.isDisconnection())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Disconnected") % m_equipment.id;
		return Failed;
	}
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	
	m_response += frame;
	
	if (m_response.length() == 0)
		return Completed;
	
	if (m_response.length() < 4)
		return StillActive;

	USHORT expectedLength = atoi(m_response.substr(0, 4).c_str()) + 1;
	USHORT receivedLength = boost::numeric_cast<USHORT>(m_response.length());

	if (expectedLength > receivedLength && m_response.substr(m_response.length() - 1, 1) != "\0")
		return StillActive;

	std::string midCodeReceived = "MID" + m_response.substr(4,4);
	m_failureReason = parseResponse(midCodeReceived, m_response);
	
	if (m_failureReason == DEVIO_NO_DATA)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : MID received: %s") % m_equipment.id % frame;
		m_failureReason = DEVIO_OK;
		m_equipment.stopTimer();
		return Completed;
	}

	if (m_failureReason == DEVIO_OK && (m_midCodeResponse.empty() || m_midCodeResponse == midCodeReceived))
	{
		m_equipment.appendResponseData(m_response);
		m_equipment.processResponse();
		m_equipment.stopTimer();
		return Completed;
	}
	else if (m_failureReason == DEVIO_OK && midCodeReceived == "MID0004" && m_response.length() > 24
		&& m_midCode == m_response.substr(20,4))
	{
		m_equipment.appendResponseData(m_response);
		m_equipment.processResponse();
		m_equipment.stopTimer();
		// supprimer les données non attendues traitées 
		std::string::size_type p = m_response.rfind('\0');
		if (p != std::string::npos)
			m_response.erase(0, p);
		m_object.usState = DEVIO_ILLEGAL;
		return Failed;
	}
	else if (m_failureReason == DEVIO_OK)
	{
		m_equipment.appendResponseData(m_response);
		m_equipment.processResponse();
		// supprimer les données non attendues traitées 
		std::string::size_type p = m_response.rfind('\0');
		if (p != std::string::npos)
			m_response.erase(0, p);
		return StillActive;
	}
	else
	{
		m_equipment.stopTimer();
	}

	return StillActive;
}

ActionWriteMID7414::ActionWriteMID7414(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionData( equipment )
	, m_readWriteRequest(readWriteRequest)
{
	m_failureReason = DEVIO_OK;
}

std::string ActionWriteMID7414::traceName() const
{
	return "writing MID 7413/4";
}

const std::map<int, int> map7414_7413 = {
		{ 1,  1},		{ 2,  2},		{ 3,  3},		{ 4,  4},		{ 5,  5},		{ 6,  6},		{ 7,  7},		{ 8,  8},
		{ 9,  9},		{10, 10},		{11, 11},		{12, 12},		{13, 13},		{14, 14},		{15, 15},		{16, 16},
		{17, 17},		{18, 18},		{19, 19},		{20, 20},		{21, 21},		{22, 22},		{23, 23},		{24, 24},
		{25, 25},		{26, 26},		{27, 27},		{28, 28},		{29, 29},		{30, 30},		{31, 31},		{32, 32},
		{33, 33},		{34, 34},		{35, 35},		{36, 38}
};

Action::Result ActionWriteMID7414::start()
{
	m_equipment.startTimer();

	std::map<int,int> blocMapping;
	for (auto ii = 0; ii < m_readWriteRequest->usNumberOfData; ++ii)
	{
		boost::cmatch m;
		if (!boost::regex_match((PSZ)m_readWriteRequest->sObject[ii].aucAddress, m, boost::regex("\\[([0-9]+)\\]")))
			return Failed;
		int index = atoi(m.str(1).c_str()) + 1;

		blocMapping[index] = ii;
	}

	std::ostringstream oss;
	oss << /*lg*/"0283" /*mid*/"7414" /*rev*/"003" "         ";

	MidDataDescriptionList miDdataValuesList7414;
	Equipment::fcBrnData("MID7414", miDdataValuesList7414);

	int nbFields = atoi(miDdataValuesList7414.begin()->strDsRev[0].substr(7, 2).c_str());

	for (auto ii = miDdataValuesList7414.begin(); ii != miDdataValuesList7414.end(); ++ii)
	{
		if (ii->usValueIdx == 0 || ii->usValueIdx > nbFields)
			continue;

		auto im = map7414_7413.find(ii->usValueIdx);
		if (im == map7414_7413.end())
			continue;

		int reqIdx = im->second;

		if (blocMapping.count(reqIdx) == 0)
		{
			oss << std::setw(2) << std::setfill('0') << ii->usValueIdx;

			std::string::size_type pos = ii->strDsRev[0].find(',');
			std::string::size_type p = atoi(ii->strDsRev[0].substr(pos+1, ii->strDsRev[0].size() - pos - 2).c_str());
			std::string filler(p, ii->usValueType == DEVIO_DATA_STRING ? ' ' : '0');

			oss << filler;

			continue;
		}

		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[blocMapping[reqIdx]];

		oss << std::setw(2) << std::setfill('0') << ii->usValueIdx;

		DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

		std::string val;
		if (object.usType == DEVIO_DATA_FLOAT)
		{
			float v;
			object.usState = devioValue >> v;
			DevIO::kit::AutoValue value(static_cast<e_DEVIO_Objects>(DEVIO_DATA_ULONG));
			value << (v * ii->uslngValue);
			value >> val;
		}
		else
			object.usState = devioValue >> val;

		std::string::size_type pos = ii->strDsRev[0].find(',');
		std::string::size_type p = atoi(ii->strDsRev[0].substr(pos+1, ii->strDsRev[0].size() - pos - 2).c_str());
		std::string filler(p, ii->usValueType == DEVIO_DATA_STRING ? ' ' : '0');
		if (ii->usValueType == DEVIO_DATA_STRING)
			val = (val + filler).substr(0, p);
		else
		{
			val = filler + val;
			val.erase(0, val.length() - p);
		}

		oss << val;
	}

	std::string command = oss.str();

	if (m_failureReason != DEVIO_OK)
		return Failed;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : MID sent: (%s) ") % m_equipment.id % command;
	command += '\0';
	m_failureReason = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
								(PSZ) m_equipment.id.channelAddress.c_str(),
								(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( command.size() ),
								(PBYTE) command.data(),
								0 );
	
	return m_failureReason == DEVIO_OK ? StillActive : Failed;
}

Action::Result ActionWriteMID7414::processEvent(const EventChannel & evt)
{
	if (evt.isDisconnection())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Disconnected") % m_equipment.id;
		return Failed;
	}
	USHORT ExpLength = 0;
	USHORT RcvLength = 0;
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : MID received: %s") % m_equipment.id % frame;

	m_response += frame;
	
	if (m_response.length() == 0)
		return Completed;
	
	if (m_response.length()<4)
		return StillActive;

	ExpLength = atoi(m_response.substr(0, 4).c_str()) + 1;
	RcvLength = boost::numeric_cast<USHORT>(m_response.length());

	if (ExpLength > RcvLength && m_response.substr(m_response.length() - 1, 1) != "\0")
		return StillActive;

	std::string strMidcode = "MID" + m_response.substr(4,4);
	m_failureReason = parseResponse(strMidcode, m_response);
	
	if (m_failureReason == DEVIO_NO_DATA)
	{
		m_failureReason = DEVIO_OK;
		m_equipment.stopTimer();
		m_response = "";
		return Completed;
	}

	if (m_failureReason == DEVIO_OK)
	{
		std::string processed;
		m_equipment.processResponse(m_response, processed);
		m_response = processed;
		m_equipment.stopTimer();
	}
	else
	{
		m_equipment.stopTimer();
	}

	m_response = "";

	return m_failureReason == DEVIO_OK ? Completed : StillActive;
}

Action::Result ActionWriteMID0019::subActionWrite0019Completed(Result subActionResult, ActionWriteOneData& subAction)
{
	if (subActionResult == Failed || subAction.m_response.substr(4, 4) != "0005")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Invalid frame received") % m_equipment.id;
		DevIOTime now = DevIOTime::now();
		for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			auto& obj = m_readWriteRequest->sObject[i];
			if ((PSZ)obj.aucAddress != std::string("batchSize"))
				continue;

			obj.sTime = now;
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			devioValue << 0;
			break;
		}

		return Failed;
	}

	return subActionResult;
}

ActionWriteMID0019::ActionWriteMID0019(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, std::string const& id)
	: ActionData(equipment)
	, m_readWriteRequest(readWriteRequest)
	, m_revision(1)
	, m_id(id)
{
}

std::string ActionWriteMID0019::traceName() const
{
	return "writing MID0019";
}

Action::Result ActionWriteMID0019::start()
{
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		auto& obj = m_readWriteRequest->sObject[i];
		if (std::string((PSZ)obj.aucAddress) == "PSET#")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_id)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading PSET# from data") % m_equipment.id;
				return Failed;
			}
		}
		else if (std::string((PSZ)obj.aucAddress) == "batchSize")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_batchSize || m_batchSize.length() > 4)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading batchSize from data") % m_equipment.id;
				return Failed;
			}
			if (m_batchSize.length() == 4)
				m_revision = 2;
		}	
	}

	if (m_id.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : No Pset Id defined") % m_equipment.id;
		return Failed;
	}

	m_id = lrZeropadd(m_id, 3);
	memset(&m_object, 0, sizeof m_object);
	m_object.usType = DEVIO_DATA_USHORT;
	strcpy((PSZ)m_object.aucAddress, "MID0019");
	DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_object.usType), m_object.sValue);
	devioValue << m_batchSize;

	std::string parameters = (m_revision == 2) ? std::string("002/") : std::string("001/");
	parameters += m_id;
	return startSubAction(new ActionWriteOneData(m_equipment, m_object, parameters), this, &ActionWriteMID0019::subActionWrite0019Completed);
}

Action::Result ActionWriteDisplayText::subActionWrite0111Completed(Result subActionResult, ActionWriteOneData& subAction)
{
	if (subActionResult == Failed || subAction.m_response.substr(4, 4) != "0005")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Invalid frame received") % m_equipment.id;
		return Failed;
	}

	return subActionResult;
}

ActionWriteDisplayText::ActionWriteDisplayText(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionData(equipment)
	, m_readWriteRequest(readWriteRequest)
	, m_revision(1)
{
}

std::string ActionWriteDisplayText::traceName() const
{
	// If a line is shorter than 25 characters, it must be right padded with blanks (SPC 0x20)
	return "writing Text On Graph";
}

Action::Result ActionWriteDisplayText::start()
{
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		auto& obj = m_readWriteRequest->sObject[i];
		if (std::string((PSZ)obj.aucAddress) == "textDuration")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_textDuration)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading textDuration from data") % m_equipment.id;
				return Failed;
			}
			m_textDuration = lrZeropadd(m_textDuration, 4);
		}
		else if (std::string((PSZ)obj.aucAddress) == "line1")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_line1 || m_line1.length() > 25)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading line1 from data") % m_equipment.id;
				return Failed;
			}
			if (m_line1.length() < 25) m_line1 += std::string((25 - m_line1.length()), 0x20);
		}
		else if (std::string((PSZ)obj.aucAddress) == "line2")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_line2 || m_line2.length() > 25)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading line2 from data") % m_equipment.id;
				return Failed;
			}
			if (m_line2.length() < 25) m_line2 += std::string((25 - m_line2.length()), 0x20);
		}
		else if (std::string((PSZ)obj.aucAddress) == "line3")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_line3 || m_line3.length() > 25)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading line3 from data") % m_equipment.id;
				return Failed;
			}
			if (m_line3.length() < 25) m_line3 += std::string((25 - m_line3.length()), 0x20);
		}
		else if (std::string((PSZ)obj.aucAddress) == "line4")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_line4 || m_line4.length() > 25)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading line4 from data") % m_equipment.id;
				return Failed;
			}
			if(m_line4.length() < 25) m_line4 += std::string((25 - m_line4.length()), 0x20);
		}
		else if (std::string((PSZ)obj.aucAddress) == "removalCondition")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_removalCondition)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading removalCondition from data") % m_equipment.id;
				return Failed;
			}
		}
	}

	std::string text = "03" + m_line1;
	text += "04" + m_line2;
	text += "05" + m_line3;
	text += "06" + m_line4;

	memset(&m_object, 0, sizeof m_object);
	strcpy((PSZ)m_object.aucAddress, "MID0111");

	m_object.usType = DEVIO_DATA_ARRAY;
	m_object.sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	m_object.sValue.sBuffer.usLength = boost::numeric_cast<USHORT>(text.length());
	m_object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(text.length());
	m_object.sValue.sBuffer.pvData = (void*)text.c_str();

	std::string parameters = m_textDuration;
	parameters += (m_removalCondition == true) ? std::string("/1") : std::string("/0");
	return startSubAction(new ActionWriteOneData(m_equipment, m_object, parameters), this, &ActionWriteDisplayText::subActionWrite0111Completed);
}

ActionWriteJsonPset::ActionWriteJsonPset(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, std::string const& id)
	: ActionData(equipment)
	, m_readWriteRequest(readWriteRequest)
	, m_id(id)
	, m_revision(2)
	, m_validity(0)
	, m_validityUnit(0)
{
}

std::string ActionWriteJsonPset::traceName() const
{
	return "writing Json Pset " + m_id;
}

Action::Result ActionWriteJsonPset::start()
{
	std::string content;
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		auto& obj = m_readWriteRequest->sObject[i];
		if (std::string((PSZ)obj.aucAddress) == "PSET#" || std::string((PSZ)obj.aucAddress) == "01000")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_id)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading Pset# from data") % m_equipment.id;
				return Failed;
			}
		}
		else if (std::string((PSZ)obj.aucAddress) == "01001")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_programName || m_programName.length() > 25)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading program name from data") % m_equipment.id;
				return Failed;
			}
			m_programName += std::string(25, ' ');
			m_programName.erase(25);
			m_revision = m_revision == 2 ? -3 : 3;
		}
		else if (std::string((PSZ)obj.aucAddress) == "01044")
		{
			std::string value;
			ULONG nValue;
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> nValue && DEVIO_OK != devioValue >> value)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading validity date from data") % m_equipment.id;
				return Failed;
			}
			if (value.empty())
				m_validity = nValue;
			else
			{
				boost::smatch m;
				if (boost::regex_match(value, m, boost::regex("(20[2-9][0-9])-((?:0[1-9])|(?:1[0-2]))-((?:0[1-9])|(?:[12][0-9])|(?:3[01]):((?:[01][0-9])|(?:2[0-3])):([0-5][0-9]):([0-5][0-9])")))
				{
					struct tm datetime = { 0 };
					datetime.tm_year = atoi(m.str(1).c_str()) - 1900;
					datetime.tm_mon = atoi(m.str(2).c_str()) - 1;
					datetime.tm_mday = atoi(m.str(3).c_str());
					datetime.tm_hour = atoi(m.str(4).c_str());
					datetime.tm_min = atoi(m.str(5).c_str());
					datetime.tm_sec = atoi(m.str(6).c_str());
					datetime.tm_isdst = -1;

					m_validity = mktime(&datetime);
					m_validityUnit = 0;
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error decoding validity date from data (%s)") % m_equipment.id % value;
					return Failed;
				}
			}
			std::string params = (PSZ)obj.aucParameters;
			if (params == "000" || params == "200" || params == "201" || params == "203")
			{
				m_validityUnit = atoi(params.c_str());
			}
			else if (!params.empty())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Invalid validity date unit (%s)") % m_equipment.id % params;
				return Failed;
			}
			m_revision = m_revision == 2 ? -3 : 3;
		}
		else if (std::string((PSZ)obj.aucAddress) == "content" && (obj.usTypeIO == DEVIO_OUTPUT || obj.usTypeIO == DEVIO_INPUT_OUTPUT))
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> content)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading Pset data from DevIO") % m_equipment.id;
				return Failed;
			}
		}
	}

	if (m_revision == -3)
		m_revision = 2; // rollback

	if (m_id.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : No Pset Id defined") % m_equipment.id;
		return Failed;
	}

	m_id = lrZeropadd(m_id, 4);

	if (content.empty())
	{
		memset(&m_object, 0, sizeof m_object);
		m_object.usType = DEVIO_DATA_USHORT;
		strcpy((PSZ)m_object.aucAddress, "MID0006");

		std::string parameters = std::string("2501") + "002" + "07" + m_id + "201";
		m_object.sValue.s = 1; // unused

		return startSubAction(new ActionReadOneData(m_equipment, m_object, parameters), this, &ActionWriteJsonPset::subActionRead2501Completed);
	}

	try {
		m_currentPset = jsoncons::json::parse(content);

		memset(&m_object, 0, sizeof m_object);
		m_object.usType = DEVIO_DATA_ARRAY;
		m_object.sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
		m_object.sValue.sBuffer.usLength = boost::numeric_cast<USHORT>(content.length());
		m_object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(content.length());
		m_object.sValue.sBuffer.pvData = (void*)content.c_str();

		strcpy((PSZ)m_object.aucAddress, "MID2500");
		std::string parameters = computeFrameHeader(content);
		if (parameters.empty())
			return Failed;
		return startSubAction(new ActionWriteOneData(m_equipment, m_object, parameters), this, &ActionWriteJsonPset::subActionWrite2500Completed);
	}
	catch (const jsoncons::ser_error& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : JSON parsing error %s") % m_equipment.id % (PSZ)e.what();
		return Failed;
	}
}

Action::Result ActionWriteJsonPset::subActionRead2501Completed(Result subActionResult, ActionReadOneData& subAction)
{
	if (subActionResult == Failed || subAction.m_response.size() < 49 || subAction.m_response.substr(4, 4) != "2501")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Invalid frame received") % m_equipment.id;
		DevIOTime now = DevIOTime::now();
		for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			auto& obj = m_readWriteRequest->sObject[i];
			if ((PSZ)obj.aucAddress != std::string("content"))
				continue;

			obj.sTime = now;
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			devioValue << "";
			break;
		}

		return Failed;
	}

	auto lg = boost::lexical_cast<size_t>(subAction.m_response.substr(49, 4));
	std::string jsonData = subAction.m_response.substr(53);
	if (jsonData.size() < lg)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Incorrect data length") % m_equipment.id;
		return Failed;
	}
	else if (jsonData.size() > lg)
		jsonData.erase(lg);

	try {
		m_currentPset = jsoncons::json::parse(jsonData);
	}
	catch (const jsoncons::ser_error& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : JSON parsing error %s") % m_equipment.id % (PSZ)e.what();
		return Failed;
	}
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : Pset %s before changes :") % m_equipment.id % m_id;
		std::stringstream data;
		m_currentPset.dump_pretty(data);
		for (std::string line; std::getline(data, line);)
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) :   %s") % m_equipment.id% line;
	}
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		auto& obj = m_readWriteRequest->sObject[i];
		if (obj.usTypeIO == DEVIO_INPUT)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s) : <%s> is an input, not written to Pset") % m_equipment.id % (PSZ)obj.aucAddress;
			continue;
		}

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);

		std::string path = (PSZ)obj.aucAddress;

		if (path == "content" || path == "PSET#") // On ignore le point après une lecture pendant un write
			continue;


		auto qresult = jsoncons::jsonpath::json_query(m_currentPset, path);

		bool isArray = false;
		jsoncons::json_type t;
		if ((t = qresult.type()) == jsoncons::json_type::array_value)
		{
			if (qresult.array_value().empty())
				continue;
			t = qresult.array_value()[0].type();
			isArray = true;
		}

		USHORT status;
		switch (obj.usType)
		{
		case DEVIO_DATA_BOOL:
		{
			bool v;
			status = devioValue >> v;
			jsoncons::jsonpath::json_replace(m_currentPset, path, [v](std::string const&, jsoncons::json& value) { value = v; });
			break;
		}
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_LONG:
		{
			LONG v;
			status = devioValue >> v;
			jsoncons::jsonpath::json_replace(m_currentPset, path, [v](std::string const&, jsoncons::json& value) { value = v; });
			break;
		}
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_ULONG:
		{
			ULONG v;
			status = devioValue >> v;
			jsoncons::jsonpath::json_replace(m_currentPset, path, [v](std::string const&, jsoncons::json& value) { value = v; });
			break;
		}
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE:
		{
			double v;
			status = devioValue >> v;
			jsoncons::jsonpath::json_replace(m_currentPset, path, [v](std::string const&, jsoncons::json& value) { value = v; });
			break;
		}
		case DEVIO_DATA_STRING:
		{
			bool v;
			status = devioValue >> v;
			jsoncons::jsonpath::json_replace(m_currentPset, path, [v](std::string const&, jsoncons::json& value) { value = v; });
			break;
		}
		case DEVIO_DATA_ARRAY:
		{
			std::vector<uint8_t> v;
			status = devioValue >> v;
			jsoncons::jsonpath::json_replace(m_currentPset, path, [v](std::string const&, jsoncons::json& value) { value = v; });
			break;
		}
		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Unsupported DevIO data type <%s>") % m_equipment.id % DevIOObjectType2Text((e_DEVIO_Objects)obj.usType);
			return Failed;
		}
	}

	if (false)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\nEquipment(%s) : Pset %s after changes :") % m_equipment.id % m_id;
		std::stringstream data;
		m_currentPset.dump_pretty(data);
		for (std::string line; std::getline(data, line);)
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\nEquipment(%s) :   %s") % m_equipment.id% line;
	}
	std::string str;
	m_currentPset.dump(str);

	memset(&m_object, 0, sizeof m_object);
	m_object.usType = DEVIO_DATA_ARRAY;
	m_object.sValue.sBuffer.usObjectType = DEVIO_DATA_CHAR;
	m_object.sValue.sBuffer.usLength = boost::numeric_cast<USHORT>(str.length());
	m_object.sValue.sBuffer.usLengthMax = boost::numeric_cast<USHORT>(str.length());
	m_object.sValue.sBuffer.pvData = (void*)str.c_str();

	strcpy((PSZ)m_object.aucAddress, "MID2500");
	std::string parameters = computeFrameHeader(str);
	if (parameters.empty())
		return Failed;

	return startSubAction(new ActionWriteOneData(m_equipment, m_object, parameters), this, &ActionWriteJsonPset::subActionWrite2500Completed);
}

std::string ActionWriteJsonPset::computeFrameHeader(std::string const& content)
{
	std::string parameters = std::string("002/") + m_id;
	if (m_revision == 3)
	{
		std::string dateValue;
		std::ostringstream unit;
		unit << std::setw(3) << std::setfill('0') << m_validityUnit;
		if (m_validityUnit == 0)
		{
			struct tm* datetime;
			char buffer[32];
			datetime = localtime(&m_validity);
			if (datetime != 0)
			{
				strftime(buffer, 32, "%Y-%m-%d:%H:%M:%S", datetime);
				dateValue = buffer;
			}
		}
		else
		{
			std::ostringstream oss;
			oss << m_validity;
			dateValue = oss.str();
		}
		if (dateValue.empty())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error decoding validity date from data") % m_equipment.id;
			return "";
		}
		parameters = std::string("003/") + "201" + "003" +
			"01000" "004" "01" "000" "0000" + m_id +
			"01001" + lrZeropadd(m_programName, 3, false) + "04" "000" "0000" + m_programName +
			"01044" + (m_validityUnit == 0 ? "019" "05" : lrZeropadd(dateValue, 3, false) + "01") + unit.str() + "0000" + dateValue +
			"00" +
			lrZeropadd(content, 6, false);
	}

	return parameters;
}

Action::Result ActionWriteJsonPset::subActionWrite2500Completed(Result subActionResult, ActionWriteOneData& subAction)
{
	if (subActionResult == Failed || subAction.m_response.substr(4, 4) != "0005")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Invalid frame received") % m_equipment.id;
		DevIOTime now = DevIOTime::now();
		for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			auto& obj = m_readWriteRequest->sObject[i];
			if ((PSZ)obj.aucAddress != std::string("content"))
				continue;

			obj.sTime = now;
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			devioValue << "";
			break;
		}

		return Failed;
	}

	return subActionResult;
}

} }
