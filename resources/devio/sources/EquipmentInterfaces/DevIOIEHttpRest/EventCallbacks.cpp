//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 4482)
#endif

#include "stdafx.h"
#include "EventCallBacks.h"
#include "Interface.h"

namespace DevIO { namespace GeneriqueIE {
// EventServiceCallback
EventServiceCallback::EventServiceCallback(unsigned long ctx,std::string data,std::string deviceId)
	: m_deviceId( deviceId )
	, m_data(data)
	, m_ctx(ctx)
{

}
void EventServiceCallback::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventServiceCallback");
	Interface::s_SERVICE service;
	json_spirit::mValue Jsondata;
	try
	{
		auto success = json_spirit::read_string(m_data, Jsondata);

		if(success)
		{
			json_spirit::mObject response = Jsondata.get_obj();
			service.url = response["url"].get_str();
			service.httpMethod = response["httpMethod"].get_str();
			service.contentType = response["contentType"].get_str();
			try
			{
				service.bodytemplate = response["bodytemplate"].get_str();
			}
			catch(...)
			{
				service.bodytemplate = "";
			}
			Interface::ideviceService it = Interface::global().m_deviceServiceMap.find(m_deviceId);
			if(it != Interface::global().m_deviceServiceMap.end())
				it->second = service;
			else
				Interface::global().m_deviceServiceMap.insert(Interface::deviceService_Pair(m_deviceId,service));
			Interface::global().SetHttpResponse(m_ctx,200);
		}
		else
		{
			Interface::global().SetHttpResponse(m_ctx,400);
		}
	}
	catch(...)
	{
		Interface::global().SetHttpResponse(m_ctx,400);
	}

}
// EventFileCallback
EventFileCallback::EventFileCallback(unsigned long ctx,std::string data,std::string deviceId)
	: m_deviceId( deviceId )
	, m_data(data)
	, m_ctx(ctx)
{

}
int EventFileCallback::SaveFileInfo(Equipment & equipment)
{
	std::istringstream iss(m_data);
	std::string line;
	unsigned int linenumber=0;
	while (std::getline(iss, line,'\n'))
	{
		linenumber++;
		Equipment::s_LINE_DATA lineData;
		const boost::regex itemInfoFilter("(.+);(.+);(.+);(.+)");
		boost::smatch what;
		if (boost::regex_search(line, what, itemInfoFilter))
		{
			lineData.deviceId  = what[1].str();
			lineData.sensorId  = what[2].str();
			lineData.value     = what[3].str();
			lineData.timestamp = what[4].str();
			if(lineData.deviceId != m_deviceId)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nEventFileCallback SaveFileInfo Ctx[%d] line[%d] deviceId[%s]!=addEquipment[%s]") % m_ctx % lineData.deviceId % m_deviceId;	
				return 400;
			}
			equipment.filedata().push_back( lineData );
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\nEventFileCallback::SaveFileInfo Ctx[%d] invalid line[%d]") % m_ctx % linenumber;	
			return 400;
		}
	}
	if(linenumber < 1)
		return 400;

	return 202;
}
void EventFileCallback::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventFileCallback ");
	
	Interface::ideviceService it = Interface::global().m_deviceServiceMap.find(m_deviceId);
	if(it == Interface::global().m_deviceServiceMap.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n EventFileCallback Device[%d] callback not found ") % m_deviceId;
		Interface::global().SetHttpResponse(m_ctx,404);
		return;
	}
	EquipmentId equipmentId(m_deviceId);
	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\nProcessing EventFileCallback Equipment(%s) not connected " )% equipmentId;	
		USHORT unsollicitedCnx = DevIOReqUnsollicitedCall(
			(PSZ) Interface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_CONNECTION,
			"",
			"",
			(PSZ) equipmentId.equipmentAddress.c_str(),
			""
			);

		if ( unsollicitedCnx!= DEVIO_OK )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error:%s Processing EventFileCallback in DevIOReqUnsollicitedCall(UNSOLLICITED_CONNECTION, %s)")
				% DevIOStatus2Text((e_DEVIO_Status) unsollicitedCnx)
				% equipmentId.equipmentAddress;
			return;
		}
		equipment = Interface::global().equipments.findOrCreate( equipmentId );
		equipment->setInactivityTimeout(10);
		equipment->setConnected(true);
	}
	else
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\nProcessing EventFileCallback Equipment(%s) connected " )% equipmentId;	
		USHORT unsollicitedIoCtrl = DevIOReqUnsollicitedIoCtrl((PSZ) Interface::global().serverName().c_str(),
									(PSZ) equipmentId.equipmentAddress.c_str(),
									equipment->getEquipmentHandle(),
									20); //demande de lecture des historiquse d'alarme
		if ( unsollicitedIoCtrl!= DEVIO_OK )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error:%s Processing EventFileCallback in DevIOReqUnsollicitedIoCtrl( %s,20)")
				% DevIOStatus2Text((e_DEVIO_Status) unsollicitedIoCtrl)
				% equipmentId.equipmentAddress;
			return;
		}
	}
	int ret=SaveFileInfo(*equipment);
	Interface::global().SetHttpResponse(m_ctx,ret);
}
// EventDataCallback
EventDataCallback::EventDataCallback(unsigned long ctx,std::string data,std::string deviceId)
	: m_deviceId( deviceId )
	, m_data(data)
	, m_ctx(ctx)
{

}
void EventDataCallback::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventDataCallback ");

	json_spirit::mValue Jsondata;
	try {
		json_spirit::read_string_or_throw(m_data, Jsondata);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventDataCallback : json format error line[%d] column[%d], reason[%s]")
			% e.line_
			% e.column_
			% e.reason_.c_str();
		Interface::global().SetHttpResponse(m_ctx,400);
		return;
	}

	if (Jsondata.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventDataCallback : not a JSON object");
		Interface::global().SetHttpResponse(m_ctx,400);
		return;
	}

	json_spirit::mObject response = Jsondata.get_obj();
	std::string deviceId = ""; 
	getDeviceIdFromObject(response, deviceId);
	if(deviceId.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n EventDataCallback : Ctx[%d] deviceId[%s] empty") % m_ctx % deviceId;	
		Interface::global().SetHttpResponse(m_ctx,400);
		return;
	}

	if(m_deviceId.empty()) // URL sans deviveId .*/DevIO/api/v1/devices/pushdata
	{
		m_deviceId = deviceId;
	}
	else if(deviceId != m_deviceId)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n EventDataCallback : Ctx[%d] deviceId[%s]!=addEquipment[%s]") % m_ctx % deviceId % m_deviceId;	
		Interface::global().SetHttpResponse(m_ctx,400);
		return;
	}

	EquipmentId equipmentId(m_deviceId);
	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\nProcessing EventDataCallback Equipment(%s) not connected " )% equipmentId;	
		USHORT unsollicitedCnx = DevIOReqUnsollicitedCall(
			(PSZ) Interface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_CONNECTION,
			"",
			"",
			(PSZ) equipmentId.equipmentAddress.c_str(),
			""
			);

		if ( unsollicitedCnx!= DEVIO_OK )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error:%s Processing EventDataCallback in DevIOReqUnsollicitedCall(UNSOLLICITED_CONNECTION, %s)")
				% DevIOStatus2Text((e_DEVIO_Status) unsollicitedCnx)
				% equipmentId.equipmentAddress;
			return;
		}
		equipment = Interface::global().equipments.findOrCreate( equipmentId );
		equipment->setInactivityTimeout(10);
		equipment->setConnected(true);

		saveData(*equipment, response, m_deviceId);
		if(!equipment->pushdata().size())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventDataCallback : no data found");
			Interface::global().SetHttpResponse(m_ctx,400);
			return;
		}
	}
	else
	{
		// Éviter de faire la demande de lecture temps réels, si aucune donnée n'est enregistrée.
		// Ceci est très importent dans le cas d'une connexion sortante(mode atlantic).
		saveData(*equipment, response, m_deviceId);
		if(!equipment->pushdata().size()) 
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventDataCallback : no data found");
			Interface::global().SetHttpResponse(m_ctx,400);
			return;
		}

		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\nProcessing EventDataCallback Equipment(%s) connected " )% equipmentId;	
		USHORT unsollicitedIoCtrl = DevIOReqUnsollicitedIoCtrl((PSZ) Interface::global().serverName().c_str(),
																(PSZ) equipmentId.equipmentAddress.c_str(),
																equipment->getEquipmentHandle(),
																16); //demande de lecture des donnés temps réels
		if ( unsollicitedIoCtrl!= DEVIO_OK )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error:%s Processing EventDataCallback in DevIOReqUnsollicitedIoCtrl( %s,16)")
				% DevIOStatus2Text((e_DEVIO_Status) unsollicitedIoCtrl)
				% equipmentId.equipmentAddress;
			return;
		}
	}

	Interface::global().SetHttpResponse(m_ctx,200);
}
void EventDataCallback::saveValue(const std::string& keyValue, std::string& value, Equipment::s_LINE_DATA& lineData)
{
	if(boost::iequals(keyValue, Interface::global().sensorIdKey()))
		lineData.sensorId  = value;
	else if(boost::iequals(keyValue, Interface::global().valueKey()))
		lineData.value    = value;
	else if(boost::iequals(keyValue, Interface::global().tsmpKey()))
		lineData.timestamp = value;
}
void EventDataCallback::parseData(Equipment & equipment, json_spirit::mArray& arrayResponse, const std::string& deviceId)
{
	for (size_t i = 0; i < arrayResponse.size(); i++)
	{
		std::stringstream ss;
		if (arrayResponse[i].type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObj = arrayResponse[i].get_obj();
			saveData(equipment, dataObj, deviceId);
		}
		else if (arrayResponse[i].type() == json_spirit::array_type)
		{
			json_spirit::mArray dataArray = arrayResponse[i].get_array();
			parseData(equipment, dataArray, deviceId);
		}// sinon str_type, bool_type, int_type, real_type --> continue
	}
}
void EventDataCallback::saveData(Equipment & equipment, json_spirit::mObject& response, const std::string& deviceId)
{
	Equipment::s_LINE_DATA lineData;
	lineData.error = false;
	json_spirit::mObject::iterator it = response.begin();
	for (; it != response.end(); it++)
	{
		//"error":{"description":"Unknown_error","type":0} si error,
		//"error": null sinon.
		if((boost::iequals(it->first, "error")) && (it->second.type() == json_spirit::obj_type))
		{
			lineData.error = true;
			continue;
		}

		std::stringstream ss;
		if (it->second.type() == json_spirit::str_type)
		{
			ss << response[it->first].get_str();
			saveValue(it->first, ss.str(), lineData);
		}
		else if (it->second.type() == json_spirit::int_type)
		{
			if(boost::iequals(it->first, Interface::global().tsmpKey()))
				ss << response[it->first].get_uint64();
			else
				ss << response[it->first].get_int();

			saveValue(it->first, ss.str(), lineData);
		}
		else if (it->second.type() == json_spirit::real_type)
		{
			ss << response[it->first].get_real();
			saveValue(it->first, ss.str(), lineData);
		}
		else if(it->second.type() == json_spirit::bool_type)
		{
			ss << response[it->first].get_bool() ? "1":"0";
			saveValue(it->first, ss.str(), lineData);
		}
		else if (it->second.type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObj = it->second.get_obj();
			saveData(equipment, dataObj, deviceId);
		}
		else if (it->second.type() == json_spirit::array_type)
		{
			json_spirit::mArray dataArray = it->second.get_array();
			parseData(equipment, dataArray, deviceId);
		}
	}

	lineData.deviceId = deviceId;
	if(!lineData.sensorId.empty())
		equipment.pushdata().push_back( lineData );	
}
void EventDataCallback::getDeviceIdFromArray(json_spirit::mArray& arrayResponse, std::string& deviceId)
{
	for (size_t i = 0; i < arrayResponse.size(); i++)
	{
		std::stringstream ss;
		if (arrayResponse[i].type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObj = arrayResponse[i].get_obj();
			getDeviceIdFromObject(dataObj, deviceId);
		}
		else if (arrayResponse[i].type() == json_spirit::array_type)
		{
			json_spirit::mArray dataArray = arrayResponse[i].get_array();
			getDeviceIdFromArray(dataArray, deviceId);
		}// sinon str_type, bool_type, int_type, real_type --> continue
	}
}
void EventDataCallback::getDeviceIdFromObject(json_spirit::mObject& response, std::string& deviceId)
{
	json_spirit::mObject::iterator it = response.begin();
	for (; it != response.end(); it++)
	{
		if(boost::iequals(it->first, Interface::global().deviceIdKey()))
		{
			std::stringstream ss;
			if (it->second.type() == json_spirit::str_type)
			{
				ss << response[it->first].get_str();
				deviceId = ss.str();
				break;
			}
			else if (it->second.type() == json_spirit::int_type)
			{
				ss << response[it->first].get_int();
				deviceId = ss.str();
				break;
			}
			else if (it->second.type() == json_spirit::real_type)
			{
				ss << response[it->first].get_real();
				deviceId = ss.str();
				break;
			}
			else if(it->second.type() == json_spirit::bool_type)
			{
				ss << response[it->first].get_bool() ? "1":"0";
				deviceId = ss.str();
				break;
			}
		}
		else if (it->second.type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObj = it->second.get_obj();
			getDeviceIdFromObject(dataObj, deviceId);
		}
		else if (it->second.type() == json_spirit::array_type)
		{
			json_spirit::mArray dataArray = it->second.get_array();
			getDeviceIdFromArray(dataArray, deviceId);
		}
	}
}
// EventHistoricalCallback
EventHistoricalCallback::EventHistoricalCallback(unsigned long ctx,std::string data,std::string deviceId)
	: m_deviceId( deviceId )
	, m_data(data)
	, m_ctx(ctx)
{

}
void EventHistoricalCallback::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventHistoricalCallback ");

	json_spirit::mValue Jsondata;
	try {
		json_spirit::read_string_or_throw(m_data, Jsondata);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventHistoricalCallback : json format error line[%d] column[%d], reason[%s]")
			% e.line_
			% e.column_
			% e.reason_.c_str();
		Interface::global().SetHttpResponse(m_ctx,400);
		return;
	}

	if (Jsondata.type() != json_spirit::array_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventHistoricalCallback : not a JSON array");
		Interface::global().SetHttpResponse(m_ctx,400);
		return;
	}

	json_spirit::mArray response = Jsondata.get_array();
	saveHistoricalData(response); // sauvragredr les données

	for (historicalDataMap::iterator it = m_historicalDataMap.begin(); it!= m_historicalDataMap.end(); ++it)
	{
		std::string deviceId = it->first; 
		if(!m_deviceId.empty() && deviceId != m_deviceId) // URL avec deviveId .*/DevIO/api/v2/devices/{deviceId}/pushdata
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n EventHistoricalCallback : Ctx[%d] deviceId[%s]!=addEquipment[%s]") % m_ctx % deviceId % m_deviceId;	
			Interface::global().SetHttpResponse(m_ctx,400);
			break;
		}
	
		EquipmentId equipmentId(deviceId);
		EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
		if ( !equipment )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\nProcessing EventHistoricalCallback Equipment(%s) not connected " )% equipmentId;	
			USHORT unsollicitedCnx = DevIOReqUnsollicitedCall(
				(PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_CONNECTION,
				"",
				"",
				(PSZ) equipmentId.equipmentAddress.c_str(),
				""
				);

			if ( unsollicitedCnx!= DEVIO_OK )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error:%s Processing EventHistoricalCallback in DevIOReqUnsollicitedCall(UNSOLLICITED_CONNECTION, %s)")
					% DevIOStatus2Text((e_DEVIO_Status) unsollicitedCnx)
					% equipmentId.equipmentAddress;
				return;
			}

			equipment = Interface::global().equipments.findOrCreate( equipmentId );
			equipment->setInactivityTimeout(10);
			equipment->setConnected(true);

			if(!it->second.size())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventHistoricalCallback : no data found");
				Interface::global().SetHttpResponse(m_ctx,400);
				return;
			}

			for (historicalDataList::iterator it1= it->second.begin(); it1!= it->second.end(); ++it1)
				equipment->historicaldata().push_back(*it1);
		}
		else
		{
			// Éviter de faire la demande de lecture d'historique, si aucune donnée n'est enregistrée.
			// Ceci est très importent dans le cas d'une connexion sortante(mode atlanticv2).
			if(!it->second.size())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventHistoricalCallback : no data found");
				Interface::global().SetHttpResponse(m_ctx,400);
				return;
			}

			for (historicalDataList::iterator it1= it->second.begin(); it1!= it->second.end(); ++it1)
				equipment->historicaldata().push_back(*it1);

			DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\nProcessing EventHistoricalCallback Equipment(%s) connected " )% equipmentId;	
			USHORT unsollicitedIoCtrl = DevIOReqUnsollicitedIoCtrl((PSZ) Interface::global().serverName().c_str(),
										(PSZ) equipmentId.equipmentAddress.c_str(),
										equipment->getEquipmentHandle(),
										20); //demande de lecture des historiquse d'alarme
			if ( unsollicitedIoCtrl!= DEVIO_OK )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error:%s Processing EventHistoricalCallback in DevIOReqUnsollicitedIoCtrl( %s,20)")
					% DevIOStatus2Text((e_DEVIO_Status) unsollicitedIoCtrl)
					% equipmentId.equipmentAddress;
				return;
			}
		}
	}

	Interface::global().SetHttpResponse(m_ctx,200);
}
void EventHistoricalCallback::saveHistoricalData(json_spirit::mArray& arrayResponse)
{
	for (size_t i = 0; i < arrayResponse.size(); i++)
	{
		std::stringstream ss;
		if (arrayResponse[i].type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObj = arrayResponse[i].get_obj();
			parseHistoricalData(dataObj);
		}
		else if (arrayResponse[i].type() == json_spirit::array_type)
		{
			json_spirit::mArray dataArray = arrayResponse[i].get_array();
			saveHistoricalData(dataArray);
		}// sinon str_type, bool_type, int_type, real_type --> continue
	}
}
void EventHistoricalCallback::parseHistoricalData(json_spirit::mObject& response)
{
	Equipment::s_LINE_DATA lineData;
	json_spirit::mObject::iterator it = response.begin();
	for (; it != response.end(); it++)
	{
		std::stringstream ss;
		if (it->second.type() == json_spirit::str_type)
		{
			ss << response[it->first].get_str();
			saveValue(it->first, ss.str(), lineData);
		}
		else if (it->second.type() == json_spirit::int_type)
		{
			if(boost::iequals(it->first, Interface::global().tsmpKey()))
				ss << response[it->first].get_uint64();
			else
				ss << response[it->first].get_int();

			saveValue(it->first, ss.str(), lineData);
		}
		else if (it->second.type() == json_spirit::real_type)
		{
			ss << response[it->first].get_real();
			saveValue(it->first, ss.str(), lineData);
		}
		else if(it->second.type() == json_spirit::bool_type)
		{
			ss << response[it->first].get_bool() ? "1":"0";
			saveValue(it->first, ss.str(), lineData);
		}
		else if (it->second.type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObj = it->second.get_obj();
			parseHistoricalData(dataObj);
		}
		else if (it->second.type() == json_spirit::array_type)
		{
			json_spirit::mArray dataArray = it->second.get_array();
			saveHistoricalData(dataArray);
		}
	}

	if(lineData.deviceId.empty())
		return ;

	historicalDataMap::iterator it1 = m_historicalDataMap.find(lineData.deviceId);
	if (it1 != m_historicalDataMap.end())
		it1->second.push_back(lineData);
	else
	{
		historicalDataList historicalData;
		historicalData.push_back(lineData);
		m_historicalDataMap.insert(std::make_pair(lineData.deviceId, historicalData));
	}
}
void EventHistoricalCallback::saveValue(const std::string& keyValue, std::string& value, Equipment::s_LINE_DATA& lineData)
{
	if(boost::iequals(keyValue, Interface::global().deviceIdKey()))
		lineData.deviceId  = value;
	else if(boost::iequals(keyValue, Interface::global().sensorIdKey()))
		lineData.sensorId  = value;
	else if(boost::iequals(keyValue, Interface::global().valueKey()))
		lineData.value    = value;
	else if(boost::iequals(keyValue, Interface::global().tsmpKey()))
		lineData.timestamp = value;
}
} }