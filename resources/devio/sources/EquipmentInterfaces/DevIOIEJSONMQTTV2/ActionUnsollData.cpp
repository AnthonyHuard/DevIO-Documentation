//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "stdafx.h"
#include "ActionUnsollData.h"
#include "Interface.h"


namespace DevIO { namespace JsonMQTTIE {

const std::set<std::string> ActionUnsollData::systemNames = boost::assign::list_of<std::string>("_CNX")("_CNX_IN")("_CNX_OUT")("_CNX_CMD")("_CNX_CHANNEL")("_ChannelName")
	("_ChannelState")("_IOCTRL")("_IOCTRL_STATE")("_IOCTRL_STATE_H")("_Polling")("_State");

ActionUnsollData::ActionUnsollData(Equipment& equipment, Equipment::s_msgInfo& msgInfo)
	: Action( equipment )
	, m_msgInfo(msgInfo)
{
}

std::string ActionUnsollData::traceName() const
{
	return "unsollicited Data";
}

Action::Result ActionUnsollData::start()
{
	bool readHisto = false;
	if(!readData(readHisto))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionUnsollData :: read data from message id %s failed") 
					% m_equipment.id
					% m_msgInfo.msgid;
		return Failed;
	}

	if(readHisto)
	{
		m_equipment.pushBackMsgInfo(m_msgInfo);
		USHORT unsollicitedIoCtrl = DevIOReqUnsollicitedIoCtrl((PSZ) Interface::global().serverName().c_str(),
										(PSZ) m_equipment.id.equipmentAddress.c_str(),
										m_equipment.getEquipmentHandle(),
										Interface::global().ioctrl()); //demande de lecture de l'historique
		if ( unsollicitedIoCtrl!= DEVIO_OK )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionUnsollData :: DevIOReqUnsollicitedIoCtrl( %s,%s) failed %s")
				% m_equipment.id
				% m_equipment.id.equipmentAddress
				% Interface::global().ioctrl()	
				% DevIOStatus2Text((e_DEVIO_Status) unsollicitedIoCtrl);
		}
	}
	
	sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, "Acknowledge (Read data completed)");
	return Completed;
}

bool ActionUnsollData::readData(bool& readHisto)
{
	std::list<Equipment::s_dataArray> dataArrayList = m_msgInfo.dataArrayList;
	for (auto i = dataArrayList.begin(); i != dataArrayList.end(); i++)
	{
		std::string blocAddress = i->blocAddress;
		json_spirit::mArray dataArray = i->dataArray;

		json_spirit::mArray::iterator it = dataArray.begin();
		for (; it != dataArray.end(); ++it)
		{
			json_spirit::mObject obj = it->get_obj();
			if (obj.empty())
			{
				std::string acknowledgeMsg = "object data empty";
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionUnsollData :: %s")
					% m_equipment.id
					% acknowledgeMsg;
				sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, acknowledgeMsg);
				return false;
			}

			json_spirit::mObject::iterator it = obj.find(Interface::global().histoValue());
			bool histoValue = (it != obj.end() && it->second.type() == json_spirit::bool_type && !it->second.is_null()) ? it->second.get_bool() : false;
			if(histoValue)
			{
				if(!readHisto) readHisto = true;
				continue;
			}

			// get data address
			std::string dataAddress = "";
			it = obj.find(Interface::global().sensorIdKey());
			if (it != obj.end())
				dataAddress = it->second.get_str();
			else
				continue;

			if (!dataAddress.empty() && !setItems(dataAddress, blocAddress, obj))
				return false;
		}
	}

	return true;
}

bool ActionUnsollData::setItems(const std::string& dataAddress, const std::string& blocAddress, json_spirit::mObject& dataObject)
{
	Equipment::RegistrationDataMap registration = m_equipment.registereData();
	if (registration.empty())
	{
		std::string acknowledgeMsg = "no data found in registration map";
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionUnsollData :: %s") 
					% m_equipment.id
					% acknowledgeMsg;
		sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, acknowledgeMsg);
		return false;
	}

	auto it = registration.find(blocAddress);
	if (it == registration.end())
	{
		std::string acknowledgeMsg = (boost::format("no data registred for %1%")
				% blocAddress).str();
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionUnsollData :: %s") 
					% m_equipment.id
					% acknowledgeMsg;
		sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, acknowledgeMsg);
		return false;
	}
	
	DevIOTime now = DevIOTime::now();
	bool remote = systemNames.find(dataAddress) != systemNames.end();
	Equipment::RegistrationDataList registrationList = it->second;
	auto it1 = registrationList.begin();
	for (;it1 != registrationList.end(); ++it1)
	{
		if (remote && (("REMOTE" + dataAddress) != it1->dataAddress))
			continue;

		if (!remote && (dataAddress != it1->dataAddress))
			continue;

		json_spirit::mObject::iterator it2 = dataObject.find(Interface::global().valueKey());
		if (it2  == dataObject.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionUnsollData :: value not found in json file") % m_equipment.id;
			std::string acknowledgeMsg = "value not found in json file";
			sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, acknowledgeMsg);
			return false;
		}

		Equipment::registrationInfo item;
		item.dataAddress = it1->dataAddress;
		item.type = it1->type;
		item.usLengthMax = it1->usLengthMax;
		item.usObjectType = it1->usObjectType;
		item.hHandle = it1->hHandle;
		item.index = it1->index;
		item.blocNo = it1->blocNo;
		item.blocAddress = it1->blocAddress;
		item.hBlocHandle = it1->hBlocHandle;
		item.hEquipmentHandle = it1->hEquipmentHandle;
		item.usState = DEVIO_OK;

		if (it1->type == DEVIO_DATA_ARRAY || it1->type == DEVIO_DATA_STRING) 
		{
			item.arrayMemory.reset(new BYTE[item.usLengthMax]);
			item.sValue.sBuffer.pvData = item.arrayMemory.get();
			memset(item.sValue.sBuffer.pvData, 0, item.usLengthMax);
		}

		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(item.type), item.sValue);
		switch (it2->second.type())
		{
			case json_spirit::bool_type:
				item.usState = devioValue << it2->second.get_bool();
				break;
			case json_spirit::int_type:
				{
					int64_t v = it2->second.get_int64();
					if (((uint64_t)v >> 32) != 0)
						item.usState = devioValue << (double)v;
					else
						item.usState = devioValue << (long)v;
				}	
				break;
			case json_spirit::real_type:
				 item.usState = devioValue << it2->second.get_real();
				break;
			case json_spirit::str_type:
				{
					devioValue.value().sBuffer.usObjectType = it1->usObjectType;
					devioValue.value().sBuffer.usLength = 0;
					devioValue.value().sBuffer.usLengthMax = it1->usLengthMax;
					item.usState = devioValue << it2->second.get_str();
				}
				break;
			case json_spirit::array_type:
				{
					devioValue.value().sBuffer.usObjectType = it1->usObjectType;
					devioValue.value().sBuffer.usLength = 0;
					devioValue.value().sBuffer.usLengthMax = it1->usLengthMax;
					// suivant le type d'objet
					if(!dataReadArray(it2->second.get_array(), devioValue, item))
						return false;
				}
				break;
			default:
				{
					std::string acknowledgeMsg = (boost::format("data type of %1% not supported")
						% item.dataAddress).str();
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionUnsollData :: %s") 
						% m_equipment.id
						% acknowledgeMsg;
					sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, acknowledgeMsg);
					return false;
				}
		}

		it2 = dataObject.find(Interface::global().stateKey());
		if (it2 != dataObject.end() && it2->second.type() == json_spirit::int_type)
		{
			USHORT opcState = USHORT(it2->second.get_int());
			e_DEVIO_Status devioState;
			Interface::global().opcState2DevioState(devioState, opcState);
			item.usState = devioState;
		}

		it2 = dataObject.find(Interface::global().timestampKey());
		if (it2 != dataObject.end() && it2->second.type() == json_spirit::int_type)
		{
			ULONG64 ts = ULONG64(it2->second.get_uint64());
			item.sTime.ulTimeT = ULONG(ts / 1000);
			item.sTime.usMs = ts % 1000;
		}
		else if (it2 != dataObject.end() && it2->second.type() == json_spirit::str_type)
		{
			Interface::global().getTime(it2->second.get_str(), item.sTime);
		}
		else
			item.sTime = DevIOTime::now();

		item.qos = m_msgInfo.qos;
		item.topicName = m_msgInfo.topicName;
		item.msgid = m_msgInfo.msgid;
		item.ack = it1->ack;
		m_equipment.unsollicitedRead(item);
	}
	
	return true;
}

bool ActionUnsollData::dataReadArray(json_spirit::mArray values, DevIO::kit::RefValue& devioValue, Equipment::registrationInfo& item)
{
	switch (devioValue.value().sBuffer.usObjectType)
	{
		case DEVIO_DATA_BOOL:
			{
				std::vector<bool> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back(v->get_bool());

				item.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_BYTE:
			{
				std::vector<BYTE> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back(v->get_int());

				item.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_SHORT:
			{
				json_spirit::mArray values;
				std::vector<int16_t> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back(v->get_int());

				item.usState = devioValue << data;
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

				item.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_ULONG:
			{
				std::vector<long> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back((long)v->get_int64());
			
				item.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_FLOAT:
			{
				std::vector<float> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back((float)v->get_real());

				item.usState = devioValue << data;
				return true;
			}
		case DEVIO_DATA_DOUBLE:
			{
				std::vector<double> data;
				for (auto v = values.begin(); v!= values.end(); ++v)
					data.push_back(v->get_real());

				item.usState = devioValue << data;
				return true;
			}
		default:
			{
				std::string acknowledgeMsg = (boost::format("data type of %1% not supported")
						% item.dataAddress).str();
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): ActionUnsollData :: %s") 
						% m_equipment.id
						% acknowledgeMsg;
				sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, acknowledgeMsg);
			}
	}

	return false;
}

void ActionUnsollData::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& acknowledgeMsg)
{
	// Envoyer l'acquittement.
	std::string ack = std::string(topicName.c_str(), topicName.size() + 1) + std::string(qos.c_str(), qos.size() + 1)  
							+ "ack" + std::string(acknowledgeMsg.c_str(), acknowledgeMsg.size() + 1) + msgid;

	USHORT ackResult = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
							(PSZ) m_equipment.id.channelAddress.c_str(),
							(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
							DEVIO_RID_SEND_WITH_NO_ACK,
							static_cast<ULONG>( ack.size() ),
							(PBYTE) ack.data(),
							0 );
	if(ackResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send ack(msgId %s)") 
				% m_equipment.id
				% msgid;
	}
	m_equipment.restartInactivityTimer();
}
}}