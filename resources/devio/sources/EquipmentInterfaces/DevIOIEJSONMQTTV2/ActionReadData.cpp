//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadData.h"
#include "interface.h"
#include "EventIncomingCall.h"

namespace DevIO { namespace JsonMQTTIE {

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "register data";
}

Action::Result ActionReadData::start()
{
	if (!checkEquipmentConnected())
	{
		setAllDataState(DEVIO_EQUIPMENT_DISCONNECTION);
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	if (!Interface::global().unsollData())
	{
		size_t blocNo = m_equipment.registerBloc(m_readWriteRequest.data());
		for (USHORT usCmp = 0; usCmp < m_readWriteRequest->usNumberOfData; ++usCmp)
		{
			DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[usCmp];
			std::string dataAddress((PSZ)object.aucAddress);
			USHORT type = object.usType;
			USHORT usLengthMax = 0, usObjectType = DEVIO_MAX_OBJECTS;
			if (type == DEVIO_DATA_ARRAY || type == DEVIO_DATA_STRING)
			{
				usLengthMax = object.sValue.sBuffer.usLengthMax;
				usObjectType = object.sValue.sBuffer.usObjectType;
			}

			registerData(dataAddress, blocAddress, blocNo, type, usObjectType, usCmp, usLengthMax);
		}
	}
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): registerData :: [%s] registration of data not needed(UD)") % m_equipment.id % blocAddress;

	if (!m_equipment.synchronizationData().empty())
	{
		m_equipment.restartInactivityTimer();
		return readData(m_equipment.synchronizationData(), true);
	}

	if (Interface::global().readData())
	{
		!blocAddress.empty() ? requestReadData(blocAddress) : requestReadOneData(blocAddress, std::string((PSZ)m_readWriteRequest->sObject[0].aucAddress));
		m_equipment.restartInactivityTimer();
		m_equipment.startTimer();
		return StillActive;
	}
	
	m_equipment.restartInactivityTimer();
	return Completed;
}

void ActionReadData::registerData(const std::string& dataAddress, const std::string& blocAddress, UINT blocNo, USHORT type, USHORT usObjectType, USHORT index, USHORT usLengthMax)
{
	Equipment::registrationInfo  registrationInfo;
	registrationInfo.dataAddress = dataAddress;
	registrationInfo.index = index;
	registrationInfo.blocAddress = blocAddress;
	registrationInfo.blocNo = blocNo;
	registrationInfo.type = type;
	registrationInfo.usObjectType = usObjectType;
	registrationInfo.usLengthMax = usLengthMax;
	registrationInfo.hHandle = m_readWriteRequest->sObject[index].hHandle;
	registrationInfo.hBlocHandle = m_readWriteRequest->hBlocHandle;
	registrationInfo.hEquipmentHandle = m_readWriteRequest->hEquipmentHandle;
	registrationInfo.ack = std::string((PSZ) m_readWriteRequest->sHeader.sPassport.sId.aucName);

	auto it = m_equipment.registereData().find(blocAddress);
	if (it != m_equipment.registereData().end())
	{
		 auto it1 = std::find_if(std::begin(it->second), std::end(it->second), [=] (Equipment::registrationInfo & item) { 
					return item.dataAddress == dataAddress;
					});
		if(it1 != std::end(it->second))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s):  registerData :: [%s][%s] already registered") % m_equipment.id %dataAddress %blocAddress;
			return;
		}

		it->second.push_back(registrationInfo);
	}
	else
	{
		Equipment::RegistrationDataList registrationDataList;
		registrationDataList.push_back(registrationInfo);
		m_equipment.registereData().insert(std::make_pair(blocAddress, registrationDataList));
		registrationDataList.clear();
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nEquipment(%s): registerData :: [%s][%s] registred") %m_equipment.id %dataAddress %blocAddress;
}

void ActionReadData::requestReadData(const std::string& blocAddress)
{
	requestReadOneData(blocAddress, "");
}

void ActionReadData::requestReadOneData(const std::string& blocAddress, const std::string& dataAddress)
{
	std::string dataName = dataAddress;
	if (!dataName.empty() && dataName.find("REMOTE") == 0 && ActionReadWriteData::systemNames.count(dataName.substr(6)) != 0)
		dataName.erase(0, 6);

	json_spirit::mObject data;
	data[Interface::global().deviceIdKey()] = m_equipment.id.equipmentAddress;
	data[Interface::global().blocIdKey()] = blocAddress;
	data[Interface::global().sensorIdKey()] = dataName;
	data["read"] = true;
	data["responseTopic"] = Interface::global().replyTopic();

	std::string dataToChannel;
	std::string topic = Interface::global().requestTopic();
	dataToChannel = std::string(topic.c_str(), topic.length() + 1);
	dataToChannel += std::string("Qos1", 5);
	dataToChannel += json_spirit::write_string<json_spirit::mValue>(data);
	USHORT ackResult = DevIOLnkSend((PSZ)m_equipment.id.channelInterface.c_str(),
		(PSZ)m_equipment.id.channelAddress.c_str(),
		(PSZ)m_equipment.id.equipmentCallAddress.c_str(),
		DEVIO_RID_SEND_WITH_NO_ACK,
		static_cast<ULONG>(dataToChannel.size()),
		(PBYTE)dataToChannel.data(),
		0);
	if (ackResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send discovered request") % m_equipment.id;
		return;
	}
}

Action::Result ActionReadData::readData(json_spirit::mObject& data, bool connSynch)
{
	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	auto it = data.find(blocAddress);
	if (it == data.end())
	{
		m_equipment.restartInactivityTimer();
		return Completed;
	}

	if (it->second.type() != json_spirit::array_type && it->second.is_null())
	{
		m_equipment.restartInactivityTimer();
		return Completed;
	}

	json_spirit::mArray& discoveredArray = it->second.get_array();
	for (unsigned short i = 0; i < m_readWriteRequest->usNumberOfData; ++i)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);

		std::string dataAddress((PSZ)object.aucAddress);
		for (auto j = discoveredArray.begin(); j != discoveredArray.end(); ++j)
		{
			json_spirit::mObject dataObj = j->get_obj();
			std::string name = dataObj[Interface::global().sensorIdKey()].get_str();
			if (ActionReadWriteData::systemNames.count(name) != 0)
				name = "REMOTE" + name;

			if (name != dataAddress)
				continue;

			if (connSynch && blocAddress.empty())
				j = discoveredArray.erase(j);
				
			// Data value
			auto it = dataObj.find(Interface::global().valueKey());
			if (it == dataObj.end())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionReadData :: value not found in json file")
					% m_equipment.id.equipmentAddress;
				return Failed;
			}

			switch (it->second.type())
			{
				case json_spirit::bool_type:
					object.usState = devioValue << it->second.get_bool();
					break;
				case json_spirit::int_type:
					{
						int64_t v = it->second.get_int64();
						if (((uint64_t)v >> 32) != 0)
							object.usState = devioValue << (double)v;
						else
							object.usState = devioValue << (long)v;
					}
					break;
				case json_spirit::real_type:
					object.usState = devioValue << it->second.get_real();
					break;
				case json_spirit::str_type:
					object.usState = devioValue << it->second.get_str().c_str();
					break;
				case json_spirit::array_type:
					{
						// suivant le type d'objet
						if(!dataReadArray(it->second.get_array(), devioValue, object))
							return Failed;
					}
					break;
				default:
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionReadData :: data type of %s not supported")
						% m_equipment.id.equipmentAddress
						% dataAddress;
					return Failed;
				}
			}

			// Data state
			it = dataObj.find(Interface::global().stateKey());
			if (it != dataObj.end() && it->second.type() == json_spirit::int_type)
			{
				USHORT opcState = USHORT(it->second.get_int());
				e_DEVIO_Status devioState;
				Interface::global().opcState2DevioState(devioState, opcState);
				object.usState = devioState;
			}
			// Data timestamp
			it = dataObj.find(Interface::global().timestampKey());
			if (it != dataObj.end() && it->second.type() == json_spirit::int_type)
			{
				ULONG64 ts = ULONG64(it->second.get_uint64());
				object.sTime.ulTimeT = ULONG(ts / 1000);
				object.sTime.usMs = ts % 1000;
			}
			else if (it != dataObj.end() && it->second.type() == json_spirit::str_type)
				Interface::global().getTime(it->second.get_str(), object.sTime);
			else
				object.sTime = DevIOTime::now();

			break;
		}
	}

	if ((connSynch && blocAddress.empty() && discoveredArray.size() == 0) 
		|| (connSynch && !blocAddress.empty()))
		m_equipment.synchronizationData().erase(blocAddress);

	return Completed;
}

bool ActionReadData::dataReadArray(json_spirit::mArray values, DevIO::kit::RefValue& devioValue, DEVIO_SRV_OBJECT& object)
{
	switch (devioValue.value().sBuffer.usObjectType)
	{
		case DEVIO_DATA_BOOL:
			{
				std::vector<bool> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back(v->get_bool());

				object.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_BYTE:
			{
				std::vector<BYTE> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back(v->get_int());

				object.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_SHORT:
			{
				json_spirit::mArray values;
				std::vector<int16_t> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back(v->get_int());

				object.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_LONG:
			{
				json_spirit::mArray values;
				std::vector<int32_t> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back(v->get_int());

				object.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_ULONG:
			{
				std::vector<long> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back((long)v->get_int64());
			
				object.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_FLOAT:
			{
				std::vector<float> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back((float)v->get_real());

				object.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_DOUBLE:
			{
				std::vector<double> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back(v->get_real());

				object.usState = devioValue << data;
				return true;
			}
		default:
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionReadData :: data type of %s not supported") 
					% m_equipment.id
					% (PSZ)object.aucAddress;
			}
	}

	return false;
}

Action::Result ActionReadData::processEvent(const EventIncomingCall& evnt)
{
	json_spirit::mValue message;
	try
	{
		json_spirit::read_string_or_throw(evnt.m_msgInfo.frame, message);
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();

		setAllDataState(DEVIO_ILLEGAL);
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	if (message.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not a JSON object") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	json_spirit::mObject discoveredObj = message.get_obj();
	json_spirit::mObject::const_iterator it = discoveredObj.find("data");
	if (it == discoveredObj.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): data not found") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	if (it->second.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) data not a JSON OBJ_TYPE") % m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	json_spirit::mObject data = it->second.get_obj();
	sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
	return readData(data);
}

void ActionReadData::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid)
{
	// Envoyer l'acquittement.
	std::string AcknowledgeMsg = "Acknowledge received data for equipment name: " + m_equipment.id.equipmentAddress;
	std::string ack = std::string(topicName.c_str(), topicName.size() + 1) + std::string(qos.c_str(), qos.size() + 1)
		+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + msgid;

	USHORT ackResult = DevIOLnkSend((PSZ)m_equipment.id.channelInterface.c_str(),
		(PSZ)m_equipment.id.channelAddress.c_str(),
		(PSZ)m_equipment.id.equipmentCallAddress.c_str(),
		DEVIO_RID_SEND_WITH_NO_ACK,
		static_cast<ULONG>(ack.size()),
		(PBYTE)ack.data(),
		0);
	if (ackResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send ack(msgId %s)")
			% m_equipment.id
			% msgid;
		m_equipment.stopTimer();
	}

	m_equipment.restartInactivityTimer();
	m_equipment.stopTimer();
}

Action::Result ActionReadData::processEvent(const EventTimerEquipment& event)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): action time out (ActionReadData)")
		% m_equipment.id.equipmentAddress;

	m_equipment.restartInactivityTimer();
	m_equipment.stopTimer();
	return Failed;
}
}}