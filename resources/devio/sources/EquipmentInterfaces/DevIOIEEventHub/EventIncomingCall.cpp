//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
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
#include "EventIncomingCall.h"
#include "Interface.h"
#include "Equipments.h"
#include "ActionUnsollData.h"

namespace DevIO { namespace EventHubIE {
/*
{ 
	"equipmentName":"equipment address", 
	"blocName":"bloc address",(optional)
	"bloc address/ free chain":  [
				{ "dataName":"data name", "dataValue":"data value","dataState":"data state(optional)" }, 
				{ "dataName":"data name", "dataValue":"data value","dataState":"data state(optional)"}....]
}
*/
EventIncomingCall::EventIncomingCall(const std::string& data)
	: m_data( data )
	, m_equipmentAddress("")
{
}

void EventIncomingCall::process()
{
	if(!decodeProcessData())
		return;

	EquipmentId equipmentId(reinterpret_cast<const unsigned char *>(m_equipmentAddress.c_str()));
	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if(!equipment)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected (eventIncomingCall)" ) % equipmentId;
		return;
	}

	if(Interface::global().histo()) //save data
		equipment->pushBackMsgInfo(m_msgInfo);
	
	equipment->startAction( new ActionUnsollData(*equipment, m_msgInfo) );
}

bool EventIncomingCall::decodeProcessData()
{
	m_msgInfo.frame = m_data;
	if (m_msgInfo.frame.empty())
		return false;
	
	json_spirit::mValue jsonData;
	if(!json_spirit::read_string(m_msgInfo.frame, jsonData))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Json data error");
		return false;
	}

	if(jsonData.is_null())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Json data is_null !!");
		return false;
	}

	 json_spirit::mObject obj = jsonData.get_obj();
	//Get equipment name
	if(!getEquipmentAddress(obj))
		return false;

	//Get bloc name
	getBlocAddress(obj);

	getArrayOfData(m_msgInfo.dataArray, obj);
	if(m_msgInfo.blocAddress.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Bloc address not found");
		return false;
	}

	if(m_msgInfo.dataArray.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Json data error(data array not found)");
		return false;
	}
	
	return true;
}

bool EventIncomingCall::getEquipmentAddress(json_spirit::mObject& obj)
{
	json_spirit::mObject::iterator it = obj.find(Interface::global().deviceIdKey());
	if (it  == obj.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment address not found");
		return false;
	}	
	m_equipmentAddress = it->second.get_str();

	return true;
}

void EventIncomingCall::getBlocAddress(json_spirit::mObject& obj)
{
	json_spirit::mObject::iterator it = obj.find(Interface::global().blocIdKey());
	if (it != obj.end())
		m_msgInfo.blocAddress = it->second.get_str();
}

void EventIncomingCall::getArrayOfData(json_spirit::mArray& a, json_spirit::mObject& obj)
{
	json_spirit::mObject::iterator it = obj.begin();
	for (; it != obj.end(); it++)
	{

		if (it->second.type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObj = it->second.get_obj();
			getArrayOfData(a, dataObj);
		}
		else if (it->second.type() == json_spirit::array_type)
		{
			// get bloc address!!
			if(m_msgInfo.blocAddress.empty())
			{
				std::string blocAddress = it->first;
				if(blocAddress.empty())
					continue;

				m_msgInfo.blocAddress = blocAddress;
			}

			json_spirit::mArray dataArray = it->second.get_array();
			if(dataArray.empty())
				continue;
			else
			{
				// save array & break
				a = dataArray;
				break;	
			}
		} // sinon str_type, bool_type, int_type, real_type --> continue
	}
}
}}