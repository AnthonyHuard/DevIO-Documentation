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
#include "Interface.h"
#include "ActionUnsollData.h"


namespace DevIO { namespace EventHubIE {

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
	if(!readData())
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): read data failed(ActionUnsollData)") 
					% m_equipment.id;

	return Completed;
}

bool ActionUnsollData::readData()
{
	json_spirit::mArray dataArray = m_msgInfo.dataArray;
	json_spirit::mArray::iterator it = dataArray.begin();
	for (; it!= dataArray.end(); ++it)
	{
		json_spirit::mObject obj = it->get_obj();
		if(obj.empty())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): object data empty(ActionUnsollData)") 
					% m_equipment.id;
			return false;
		}

		// get data address
		std::string dataAddress = "";
		json_spirit::mObject::iterator it = obj.find(Interface::global().sensorIdKey());
		if (it  != obj.end())
			dataAddress = it->second.get_str();
		else
			continue;

		 if(!dataAddress.empty() && !setIthems(dataAddress, obj))
			 return false;
	}

	return true;
}

bool ActionUnsollData::setIthems(const std::string& dataAddress, json_spirit::mObject& dataObject)
{
	Equipment::registrationInfo item;
	Equipment::registrationDataMap registration = m_equipment.m_registrationDataMap;
	if (registration.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): no data found in registration map(ActionUnsollData)") 
					% m_equipment.id;
		return false;
	}

	Equipment::iregistrationDataMap it = registration.find(m_msgInfo.blocAddress);
	if (it == registration.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): no data registred for %s(ActionUnsollData)") 
					% m_equipment.id
					% m_msgInfo.blocAddress;
		return false;
	}
	
	DevIOTime now = DevIOTime::now();
	Equipment::registrationDataList registrationList = it->second;
	Equipment::iregistrationDataList it1 = registrationList.begin();
	for (;it1 != registrationList.end(); ++it1)
	{
		if (dataAddress != it1->dataAddress)
			continue;

		json_spirit::mObject::iterator it2 = dataObject.find(Interface::global().valueKey());
		if (it2  == dataObject.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): value not found in json file(ActionUnsollData)") 
						% m_equipment.id;
			return false;
		}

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
				item.usState = devioValue << it2->second.get_int();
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
			default:
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): data type of %s not supported(ActionUnsollData)") 
						% m_equipment.id
						% item.dataAddress;
					return false;
				}
		}


		it2 = dataObject.find(Interface::global().stateKey());
		if (it2 != dataObject.end() && it2->second.type() == json_spirit::int_type)
		{
			USHORT opcState = USHORT(it2->second.get_int());
			e_DEVIO_Status devioState;
			opcState2DevioState(devioState, opcState);
			item.usState = devioState;
		}

		m_equipment.unsollicitedRead(item);
	}
	
	return true;
}

void ActionUnsollData::opcState2DevioState(enum e_DEVIO_Status & usDevioStatus, USHORT usOPCState)
{
	switch(usOPCState)
	{
		case OPCDEVIO_QUALITY_BAD:
			usDevioStatus = DEVIO_NO_OK;  
			break;
		case OPCDEVIO_QUALITY_UNCERTAIN:
			usDevioStatus = DEVIO_ILLEGAL;  
			break;
		case OPCDEVIO_QUALITY_GOOD:
			usDevioStatus = DEVIO_OK;      
			break;
		case OPCDEVIO_QUALITY_CONFIG_ERROR:
			usDevioStatus = DEVIO_BAD_CONFIG;
			break;
		case OPCDEVIO_QUALITY_NOT_CONNECTED:
			usDevioStatus = DEVIO_DISCONNECTION;
			break;
		case OPCDEVIO_QUALITY_OUT_OF_SERVICE:
			usDevioStatus = DEVIO_BAD_OBJECT;  
			break;
		case OPCDEVIO_QUALITY_LAST_USABLE:
			usDevioStatus = DEVIO_TEMPORIZE;  
			break;
		default: 
			 usDevioStatus = DEVIO_NO_OK; 
			break;
	}
}
}}