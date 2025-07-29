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
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "stdafx.h"
#include "ActionConnect.h"
#include "ActionAuthentification.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace OZWx72IE {

// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::start()
{
	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);
	m_equipment.setEquipmentHandle( m_connectRequest->sEquipment[0].hHandle);

	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}
	else
	{
		m_equipment.setConnected(true);
		return startSubAction(new ActionAuthentification(m_equipment), this, &ActionConnect::subActionAuthentificationCompleted);
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionConnect::subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction)
{
	if (subActionResult == Failed)
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return subActionResult;
	}

	//Request URI -> https://mydevice/api/devicelist/list.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/devicelist/list.json";
	s_requestURL << "?SessionId=" << m_equipment.getSessionId();
	
	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionConnect::subActionHttpGetDevicesCompleted);	
}

Action::Result ActionConnect::subActionHttpGetDevicesCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"Devices":
		[
			{
				"Name": "", 
				"Addr": "", 
				"Type": "", 
				"FabNr": "", 
				"SerialNr": "", 
				"FwVersion": "", 
				"SysDefVersion": ""
			}, ...
		], 
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted HTTP Fail") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mValue devices_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), devices_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if(devices_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted subAction.responseValue() not a object type") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mObject obj = devices_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted JSON Object null") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted Result Object null") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	std::string success = "";
	json_spirit::mObject::const_iterator it_success = result.find("Success");
	if (it_success != result.end() && (it_success->second.type() == json_spirit::str_type))
		success = it_success->second.get_str();

	if(success == "false")
	{
		json_spirit::mObject err;
		it_success = result.find("Error");
		if (it_success != result.end() && (it_success->second.type() == json_spirit::obj_type))
			err = it_success->second.get_obj();

		std::string txt = "";
		std::string nr = "";
		if(err.size() != 0)
		{
			json_spirit::mObject::const_iterator it_txt = err.find("Txt");
			if (it_txt != err.end() && (it_txt->second.type() == json_spirit::str_type))
				txt = it_txt->second.get_str();

			it_txt = err.find("Nr");
			if (it_txt != err.end() && (it_txt->second.type() == json_spirit::str_type))
				nr = it_txt->second.get_str();
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	it = obj.find("Devices");
	if (it == obj.end() || (it->second.type() != json_spirit::array_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted Devices not found or not a JSON ARRAY_TYPE") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mArray devices = it->second.get_array();
	if(devices.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted Devices JSON Array null") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	for (size_t i = 0; i < devices.size(); i++)
	{
		if(devices[i].type() != json_spirit::obj_type)
		{
			m_equipment.setConnected(false);
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}

		json_spirit::mObject device = devices[i].get_obj();

		// get serial number
		std::string serialNr = "";
		json_spirit::mObject::const_iterator it_device = device.find("SerialNr");
		if (it_device != device.end() && (it_device->second.type() == json_spirit::str_type))
			serialNr = it_device->second.get_str();

		if(serialNr != m_equipment.id.equipmentAddress)
			continue;

		// get device address
		std::string deviceAddress = "";
		it_device  = device.find("Addr");
		if (it_device != device.end() && (it_device->second.type() == json_spirit::str_type))
			deviceAddress = it_device->second.get_str();

		if (deviceAddress.empty())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted Addr value null") % m_equipment.id;
			m_equipment.setConnected(false);
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}
		
		m_equipment.setDeviceAddr(deviceAddress);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted equipment address %s not found") 
		% m_equipment.id %m_equipment.id.equipmentAddress;
	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
}
} }