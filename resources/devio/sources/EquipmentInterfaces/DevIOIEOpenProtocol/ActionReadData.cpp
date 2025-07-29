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

#include "ActionReadData.h"
#include "ActionReadOneData.h"
#include "ActionReadJsonPset.h"
#include "ActionReadToolData.h"
#include "ActionSubByBloc.h"
#include "ActionReadOldTightening.h"
#include "Equipment.h"
#include "EventChannel.h"
#include "Interface.h"
#include <DevIOKit.h>
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>
#include <boost/regex.hpp>
#include <boost/numeric/conversion/cast.hpp>
#include <jsoncons_ext/jsonpath/jsonpath.hpp>

namespace DevIO { namespace IEOpenProtocol {

// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData(equipment, readWriteRequest)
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Bad IO Type for input")
			% m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	if (strcmp((PSZ)m_readWriteRequest->aucBlocAddress, "CURRENT_VALUES") == 0)
	{
		DevIOTime now = DevIOTime::now();
		for (int i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
		{
			DEVIO_SRV_OBJECT& obj = m_readWriteRequest->sObject[i];
			boost::cmatch m;
			if (boost::regex_match((PSZ)obj.aucAddress, m, boost::regex("\\[([0-9]+)\\]")))
			{
				m_equipment.currentValuesHandle(atoi(m.str(1).c_str()), obj.hHandle);
				DevIO::kit::RefValue devioValue((e_DEVIO_Objects)obj.usType, obj.sValue);
				obj.usState = devioValue << 0.f;
				obj.sTime = now;
			}
		}
		return Completed;
	}

	Action::Result subscriptionResult = Failed;
	boost::cmatch m;
	if (Interface::global().parameters[Interface::ParamBlocSubscribe].in((PSZ)m_readWriteRequest->aucBlocParameters).isSet() && !m_equipment.isSubscribed((PSZ)m_readWriteRequest->aucBlocAddress))
		subscriptionResult = startSubAction(new ActionSubByBloc(m_equipment, m_readWriteRequest, true, true), this, &ActionReadData::subActionSubscriptionsCompleted);

	if (subscriptionResult != Failed)
		return subscriptionResult;
	else if (std::string("SUBSCRIPTIONS") == (PSZ)m_readWriteRequest->aucBlocAddress)
		return startSubAction(new ActionSubByBloc(m_equipment, m_readWriteRequest, false, true), this, &ActionReadData::subActionSubscriptionsCompleted);
	else if (boost::regex_match((PSZ)m_readWriteRequest->aucBlocAddress, m, boost::regex("MID2500(?:/([0-9][0-9][0-9][0-9]))?")))
		return startSubAction(new ActionReadJsonPset(m_equipment, m_readWriteRequest, m.str(1)), this, &ActionReadData::subActionReadJsonPsetCompleted);
	else if (std::string((PSZ)m_readWriteRequest->aucBlocAddress) == "MID0704")
		return startSubAction(new ActionReadToolData(m_equipment, m_readWriteRequest), this, &ActionReadData::subActionReadToolDataCompleted);
	else if (std::string((PSZ)m_readWriteRequest->aucBlocAddress) == "MID0061")
		return startSubAction(new ActionReadOldTightening(m_equipment, m_readWriteRequest, true), this, &ActionReadData::subActionReadOldTighteningCompleted);
	else if (std::string((PSZ)m_readWriteRequest->aucBlocAddress) == "MID0065")
		return startSubAction(new ActionReadOldTightening(m_equipment, m_readWriteRequest, false), this, &ActionReadData::subActionReadOldTighteningCompleted);


	m_currentData = 0;

	return startSubAction(new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionReadData::subActionReadOneDataCompleted);
}

Action::Result ActionReadData::subActionReadJsonPsetCompleted(Result subActionResult, ActionReadJsonPset& subAction)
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

	return subActionResult;
}

Action::Result ActionReadData::subActionReadToolDataCompleted(Result subActionResult, ActionReadToolData& subAction)
{
	return subActionResult;
}

Action::Result ActionReadData::subActionReadOldTighteningCompleted(Result subActionResult, ActionReadOldTightening& subAction)
{
	return subActionResult;
}

Action::Result ActionReadData::subActionSubscriptionsCompleted(Result subActionResult, ActionSubByBloc& subAction)
{
	return subActionResult;
}

Action::Result ActionReadData::subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData & subAction)
{
	if (subActionResult == Failed && m_nbRetry < m_equipment.getRetryMax())
	{
		m_nbRetry += 1;
		return startSubAction(new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionReadData::subActionReadOneDataCompleted);
	}

	m_nbRetry = 0;
	m_readWriteRequest->sObject[m_currentData].usState = subAction.failureReason();
	m_currentData += 1;

	if (m_currentData >= m_readWriteRequest->usNumberOfData)
		return Completed;

	return startSubAction(new ActionReadOneData(m_equipment, m_readWriteRequest->sObject[m_currentData]), this, &ActionReadData::subActionReadOneDataCompleted);
}

ActionReadOneData::ActionReadOneData(Equipment & equipment, DEVIO_SRV_OBJECT & sObject, bool top, bool wait, bool process)
	: ActionData(equipment)
	, m_object(sObject)
	, m_top(top)
	, m_wait(wait)
	, m_process(process)
{
}

ActionReadOneData::ActionReadOneData(Equipment& equipment, DEVIO_SRV_OBJECT& sObject, std::string const& parameters, bool process)
	: ActionData(equipment)
	, m_object(sObject)
	, m_parameters(parameters)
	, m_top(false)
	, m_wait(true)
	, m_process(process)
{
}

std::string ActionReadOneData::traceName() const
{
	return "reading one data";
}

Action::Result ActionReadOneData::start()
{
	std::string command;

	m_failureReason = parseAddress(true, m_object, command, m_midCodeResponse, m_parameters);

	if (m_failureReason != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : invalid address: %s") % m_equipment.id % (PSZ)m_object.aucAddress;
		return Failed;
	}
	command += '\0';
	m_midCode = command.substr(4, 4);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : MID sent: (%s)") % m_equipment.id % command.substr(0, command.length()-1);
	m_failureReason = DevIOLnkSend((PSZ)m_equipment.id.channelInterface.c_str(),
		(PSZ)m_equipment.id.channelAddress.c_str(),
		(PSZ)m_equipment.id.equipmentCallAddress.c_str(),
		DEVIO_RID_SEND_WITH_NO_ACK,
		static_cast<ULONG>(command.size()),
		(PBYTE)command.data(),
		0);

	m_equipment.startTimer();
	return m_failureReason == DEVIO_OK ? (m_wait ? StillActive : Completed) : Failed;
}

Action::Result ActionReadOneData::processEvent(const EventChannel & evt)
{
	if (evt.isDisconnection())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Disconnected") % m_equipment.id;
		if (std::string((char*)m_object.aucAddress) != "MID0003")
			return Failed;
		else
			return Completed;
	}
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);

	m_response += frame; // on a besoin de la trame pour certaines actions appelantes (connect)

	if (m_response.length() == 0) // !!!!!!!!!!!!!!!!!!!!!!!!!!
		return Completed;

	if (m_response.length() < 4)
		return StillActive;

	USHORT expectedLength = atoi(m_response.substr(0, 4).c_str()) + 1;
	USHORT receivedLength = boost::numeric_cast<USHORT>(m_response.length());

	if (expectedLength > receivedLength && m_response.substr(m_response.length() - 1, 1) != "\0")
		return StillActive;

	std::string midCodeReceived = "MID" + m_response.substr(4, 4);
	m_failureReason = parseResponse(midCodeReceived, m_response);
	if (m_failureReason == DEVIO_NO_DATA)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : MID received: %s") % m_equipment.id % frame;
		m_failureReason = DEVIO_OK;
		m_equipment.stopTimer();
		m_response = "";
		return Completed;
	}

	if (m_failureReason == DEVIO_OK && (m_midCodeResponse.empty() || m_midCodeResponse == midCodeReceived))
	{
		m_equipment.appendResponseData(m_response);
		if (m_process)
			m_equipment.processResponse();
		m_equipment.stopTimer();
		return Completed;
	}
	else if (m_failureReason == DEVIO_OK && midCodeReceived == "MID0004" && m_response.length() > 24
		&& m_midCode == m_response.substr(20, 4))
	{
		m_equipment.appendResponseData(m_response);
		if (m_process)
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
			m_response.erase(0, p + 1);
		return StillActive;
	}
	else
	{
		m_equipment.stopTimer();
	}

	return m_failureReason == DEVIO_OK || m_failureReason == DEVIO_ILLEGAL ? Completed : StillActive;
}

Action::Result ActionReadOneData::processEvent(const EventTimerEquipment & evt)
{
	if (m_top)
	{
		m_equipment.unsollicitedDisconnect();
		return Failed;
	}

	return ActionData::processEvent(evt);
}

Action::Result ActionReadOneData::processEvent(const EventBLM& evt)
{
	m_equipment.processEvent(evt, true);
	return StillActive;
}

ActionReadJsonPset::ActionReadJsonPset(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, std::string const& id)
	: ActionData(equipment)
	, m_readWriteRequest(readWriteRequest)
	, m_id(id)
	, m_revision("002")
{
	boost::cmatch m;
	//if (boost::regex_search((PSZ)m_readWriteRequest->aucBlocParameters, m, boost::regex("-REV +([0-9]{1,3})"))
	//	&& (m.prefix().length() == 0 || m.prefix().str().substr(m.prefix().length() - 1) == " ")
	//	&& (m.suffix().length() == 0 || m.suffix().str().substr(0, 1) == " "))

	if (boost::regex_search((PSZ)m_readWriteRequest->aucBlocParameters, m, boost::regex("(^| )-REV +([0-9]{1,3})( |$)")))
	{
		m_revision = lrZeropadd(m.str(2), 3);
	}
}

std::string ActionReadJsonPset::traceName() const
{
	return "reading Json Pset " + m_id;
}

Action::Result ActionReadJsonPset::start()
{
	if (m_revision != "002"/* && m_revision != "003" unsupported for now*/)
		return Failed;

	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		auto& obj = m_readWriteRequest->sObject[i];
		if (std::string((PSZ)obj.aucAddress) == "PSET#")
		{
			DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
			if (DEVIO_OK != devioValue >> m_id)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Error reading Pset# from data") % m_equipment.id;
				return Failed;
			}
		}
	}

	if (m_id.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : No Pset# defined") % m_equipment.id;
		return Failed;
	}

	m_id = lrZeropadd(m_id, 4);

	memset(&m_object, 0, sizeof m_object);
	m_object.usType = DEVIO_DATA_USHORT;
	strcpy((PSZ)m_object.aucAddress, "MID0006");
	strcpy((PSZ)m_object.aucParameters, (std::string("2501") + m_revision + "07" + lrZeropadd(m_id, 4) + "201").c_str());
	m_object.sValue.s = 1; // unused

	return startSubAction(new ActionReadOneData(m_equipment, m_object), this, &ActionReadJsonPset::subActionRead2501Completed);
}

Action::Result ActionReadJsonPset::subActionRead2501Completed(Result subActionResult, ActionReadOneData& subAction)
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

	//DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) : Pset %s received :") % m_equipment.id % m_id;
	//std::stringstream data;
	//m_currentPset.dump_pretty(data);
	//for (std::string line; std::getline(data, line);)
	//	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s) :   %s") % m_equipment.id% line;

	DevIOTime now = DevIOTime::now();
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		auto& obj = m_readWriteRequest->sObject[i];
		if (obj.usTypeIO == DEVIO_OUTPUT)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s) : <%s> is an output, not updated from Pset") % m_equipment.id % (PSZ)obj.aucAddress;
			continue;
		}

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
		std::string path = (PSZ)obj.aucAddress;

		if (path == "content" && (obj.usTypeIO == DEVIO_INPUT || obj.usTypeIO == DEVIO_INPUT_OUTPUT))
		{
			std::string content;
			m_currentPset.dump(content);
			obj.usState = devioValue << content;
			continue;
		}
		else if (path == "PSET#")
			continue;


		auto qresult = jsoncons::jsonpath::json_query(m_currentPset, path);

		bool isArray = false;
		jsoncons::json_type t = jsoncons::json_type::null_value;
		if ((t = qresult.type()) == jsoncons::json_type::array_value)
		{
			if (qresult.array_value().empty())
				continue;
			t = qresult.array_value()[0].type();
			isArray = true;
		}

		switch (t)
		{
		case jsoncons::json_type::bool_value:
			obj.usState = devioValue << qresult.array_value()[0].as_bool();
			break;
		case jsoncons::json_type::int64_value:
			obj.usState = devioValue << qresult.array_value()[0].as_int();
			break;
		case jsoncons::json_type::uint64_value:
			obj.usState = devioValue << qresult.array_value()[0].as_uint();
			break;
		case jsoncons::json_type::half_value:
		case jsoncons::json_type::double_value:
			obj.usState = devioValue << qresult.array_value()[0].as_double();
			break;
		case jsoncons::json_type::string_value:
			obj.usState = devioValue << qresult.array_value()[0].as_string();
			break;
		case jsoncons::json_type::byte_string_value:
		case jsoncons::json_type::null_value:
			continue;
		case jsoncons::json_type::array_value:
		case jsoncons::json_type::object_value:
		default:
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Unsupported Json data type") % m_equipment.id;
			return Failed;
		}
		obj.sTime = now;
	}

	return Completed;
}

ActionReadToolData::ActionReadToolData(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionData(equipment)
	, m_readWriteRequest(readWriteRequest)
{
}

std::string ActionReadToolData::traceName() const
{
	return "reading tool data";
}

Action::Result ActionReadToolData::start()
{
	std::ostringstream extraData;
	extraData << std::setw(2) << std::setfill('0') << (m_readWriteRequest->usNumberOfData * 6 + 7) << "0001" << std::setw(3) << std::setfill('0') << m_readWriteRequest->usNumberOfData;
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		auto& obj = m_readWriteRequest->sObject[i];
		std::string address = (PSZ)obj.aucAddress;
		if (boost::regex_match(address, boost::regex("[0-9]{1,5}")))
		{
			address = std::string(6 - address.length(), '0') + address;
			extraData << address;
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Invalid parameter address (%s)") % m_equipment.id% address;
			return Failed;
		}
	}

	memset(&m_object, 0, sizeof m_object);
	m_object.usType = DEVIO_DATA_USHORT;
	strcpy((PSZ)m_object.aucAddress, "MID0006");
	std::string parameters = std::string("0704" "001") + extraData.str();
	m_object.sValue.s = 1; // unused

	return startSubAction(new ActionReadOneData(m_equipment, m_object, parameters, false), this, &ActionReadToolData::subActionRead0704Completed);
}

Action::Result ActionReadToolData::subActionRead0704Completed(Result subActionResult, ActionReadOneData& subAction)
{
	if (subActionResult == Failed || /*subAction.m_response.size() < 49 ||*/ subAction.m_response.substr(4, 4) != "0704")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Invalid frame received") % m_equipment.id;
		return Failed;
	}

	m_equipment.processResponse("MID0704", *m_readWriteRequest.data(), "", subAction.m_response);
	m_equipment.stopTimer();

	return Completed;
}

ActionSubByBloc::ActionSubByBloc(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, bool whole, bool read)
	: ActionData(equipment)
	, m_readWriteRequest(readWriteRequest)
	, m_wholeBloc(whole)
	, m_read(read)
{
}

std::string ActionSubByBloc::traceName() const
{
	return "subscriptions";
}

Action::Result ActionSubByBloc::start()
{
	if (m_readWriteRequest->usNumberOfData == 0)
		return Failed;

	if (m_wholeBloc)
	{
		std::string parameters;
		std::string address = (PSZ)m_readWriteRequest->aucBlocAddress;
		if (address == "MID0704")
		{
			std::ostringstream extraData;
			extraData << std::setw(2) << std::setfill('0') << (m_readWriteRequest->usNumberOfData * 9 + 7) << "0001" << std::setw(3) << std::setfill('0') << m_readWriteRequest->usNumberOfData;
			strcpy((PSZ)m_object.aucAddress, "MID0008");
			for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
			{
				auto& obj = m_readWriteRequest->sObject[i];
				std::string address = (PSZ)obj.aucAddress;
				if (boost::regex_match(address, boost::regex("[0-9]{1,5}")))
				{
					address = std::string(6 - address.length(), '0') + address;
					extraData << address << "000";
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Invalid parameter address (%s)") % m_equipment.id% address;
					return Failed;
				}
			}

			m_object.usType = DEVIO_DATA_USHORT;
			DevIO::kit::RefValue devioValue((e_DEVIO_Objects)m_object.usType, m_object.sValue);
			devioValue << 1;
			parameters = std::string("0704" "001") + extraData.str();
		}
		else
			return Failed;

		return startSubAction(new ActionReadOneData(m_equipment, m_object, parameters), this, &ActionSubByBloc::subActionBlocSubCompleted);
	}

	m_index = 0;
	while (m_index < m_readWriteRequest->usNumberOfData)
	{
		auto& obj = m_readWriteRequest->sObject[m_index];
		m_object = obj;
		m_subscribe = true;
		if (!m_read)
		{
			DevIO::kit::RefValue devioValue((e_DEVIO_Objects)obj.usType, obj.sValue);
			devioValue >> m_subscribe;
		}

		if (m_subscribe || !m_read)
			return startSubAction(new ActionReadOneData(m_equipment, m_object, buildParameters(m_index, m_subscribe)), this, &ActionSubByBloc::subActionDataSubCompleted);

		m_index += 1;
	}
	return Completed;
}

Action::Result ActionSubByBloc::subActionBlocSubCompleted(Result subActionResult, ActionReadOneData& subAction)
{
	return subActionResult;
}

Action::Result ActionSubByBloc::subActionDataSubCompleted(Result subActionResult, ActionReadOneData& subAction)
{
	if (subActionResult == Completed)
	{
		DEVIO_SRV_OBJECT& obj = m_readWriteRequest->sObject[m_index];
		obj.sTime = DevIOTime::now();
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(obj.usType), obj.sValue);
		obj.usState = devioValue << m_subscribe;

		m_equipment.setSubscribed((PSZ)obj.aucAddress);
	}

	try
	{
		m_index += 1;
		while (m_index < m_readWriteRequest->usNumberOfData)
		{
			auto& obj = m_readWriteRequest->sObject[m_index];
			m_object = obj;
			m_subscribe = true;
			if (!m_read)
			{
				DevIO::kit::RefValue devioValue((e_DEVIO_Objects)obj.usType, obj.sValue);
				devioValue >> m_subscribe;
			}

			if (m_subscribe || !m_read)
				return startSubAction(new ActionReadOneData(m_equipment, m_object, buildParameters(m_index, m_subscribe)), this, &ActionSubByBloc::subActionDataSubCompleted);

			m_index += 1;
		}
	}
	catch (std::exception& )
	{
		return Failed;
	}
	return Completed;
}

const std::map<std::string, std::string> unsubscribeMap = {
	{"MID0008", "MID0009"},
	{"MID0014", "MID0017"},
	{"MID0060", "MID0063"},
	{"MID0216", "MID0219"},
};

std::string ActionSubByBloc::buildParameters(int index, bool subscribe)
{
	auto& obj = m_readWriteRequest->sObject[index];
	std::string address = (PSZ)obj.aucAddress;
	std::string parameters, input = (PSZ)obj.aucParameters;

	std::vector<std::string> tokens;
	while (!input.empty())
	{
		std::string token;
		size_t p = input.find(' ');
		if (p == std::string::npos)
			token.swap(input);
		else
		{
			token = input.substr(0, p);
			input.erase(0, p + 1);
		}

		tokens.push_back(token);
	}

	std::string revision = "001";
	if (tokens.size() > 0)
		revision = ActionData::lrZeropadd(tokens[0], 3);

	if (subscribe)
		strcpy((PSZ)m_object.aucAddress, address.c_str());
	else
	{
		auto ii = unsubscribeMap.find(address);
		if (ii != unsubscribeMap.end())
			strcpy((PSZ)m_object.aucAddress, ii->second.c_str());
		else
			strcpy((PSZ)m_object.aucAddress, address.c_str());
	}
	m_object.usType = DEVIO_DATA_USHORT;
	DevIO::kit::RefValue devioValue((e_DEVIO_Objects)m_object.usType, m_object.sValue);
	devioValue << revision;

	if (tokens.size() > 1)
	{
		if (address == "MID0008")
		{
			if (subscribe)
				parameters = tokens[1];
			else
			{
				strcpy((PSZ)m_object.aucAddress, "MID0009");

				if (tokens.size() > 2)
					parameters = tokens[2];
				else
					return parameters;
			}
		}
		else if (address == "MID0704" && tokens.size() > 2)
		{
			if (subscribe)
			{
				USHORT numberPid = tokens.size() - 2;
				std::ostringstream extraData;
				extraData << std::setw(2) << std::setfill('0') << (numberPid * 9 + 7) << ActionData::lrZeropadd(tokens[1], 4) << std::setw(3) << std::setfill('0') << numberPid;
				strcpy((PSZ)m_object.aucAddress, "MID0008");
				for (USHORT i = 2; i < tokens.size(); ++i)
				{
					std::string pid = tokens[i];
					if (boost::regex_match(pid, boost::regex("[0-9]{1,5}")))
					{
						pid = std::string(6 - pid.length(), '0') + pid;
						extraData << pid << "000";
					}
					else
						throw std::exception("Invalid parameter address for MID0704");
				}
				parameters = std::string("0704" "001") + extraData.str();
			}
			else
			{
				strcpy((PSZ)m_object.aucAddress, "MID0009");
				parameters = std::string("0704" "001" "04") + ActionData::lrZeropadd(tokens[1], 4);
			}
		}
	}

	return parameters;
}

ActionReadOldTightening::ActionReadOldTightening(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, bool last)
	: ActionData(equipment)
	, m_readWriteRequest(readWriteRequest)
	, m_tighteningId(-1)
	, m_last(last)
{
}

std::string ActionReadOldTightening::traceName() const
{
	return "reading old tightening";
}

Action::Result ActionReadOldTightening::start()
{
	m_object = { 0 };
	bool wait = false;
	for (USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		auto& obj = m_readWriteRequest->sObject[i];
		std::string parameters = (PSZ)obj.aucParameters;
		boost::smatch m;
		if (m_tighteningId == -1 && boost::regex_search(parameters, m, boost::regex( "(?:^| )-ID( ([0-9]{1,3}))?(?:$| )")))
		{
			DevIO::kit::RefValue value(static_cast<e_DEVIO_Objects>( obj.usType), obj.sValue);
			value >> m_tighteningId;
			if (m.length(2) > 0)
				strcpy((PSZ)m_object.aucParameters, lrZeropadd(m.str(2), 3).c_str());
			else
				strcpy((PSZ)m_object.aucParameters, "001");

			if (boost::regex_search(parameters, m, boost::regex("(?:^| )-W(?:$| )")))
				wait = true;

			m_last ? m_equipment.lastLastTighteningId(m_tighteningId) : m_equipment.lastOldTighteningId(m_tighteningId);
		}

		obj.usState = DEVIO_NO_BD_REFRESH;
	}
	if ((!wait || m_last) && m_tighteningId <= 0)
		return Completed;

	int otherId = -1;
	if (wait && (otherId = m_last ? m_equipment.lastOldTighteningId() : m_equipment.lastLastTighteningId()) == -1)
		return Completed;

	m_tighteningId = std::max(m_tighteningId, otherId);

	m_object.usType = DEVIO_DATA_INT;
	strcpy((PSZ)m_object.aucAddress, "MID0064");
	m_object.sValue.i = m_tighteningId + 1;

	return startSubAction(new ActionReadOneData(m_equipment, m_object), this, &ActionReadOldTightening::subActionReadOneDataCompleted);
}

Action::Result ActionReadOldTightening::subActionReadOneDataCompleted(Result subActionResult, ActionReadOneData& subAction)
{
	if (subActionResult == Failed || subAction.m_response.length() < 32 || subAction.m_response.substr(4, 4) != "0065")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Invalid frame received") % m_equipment.id;
		return Completed;
	}

	auto tid = std::stoi(subAction.m_response.substr(22, 10));
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\nEquipment(%s) : Current tightening id: %s/%s") % m_equipment.id % tid % m_tighteningId;
	m_object.sValue.i = tid + 1;

	return startSubAction(new ActionReadOneData(m_equipment, m_object), this, &ActionReadOldTightening::subActionReadOneDataCompleted);
}

} }
