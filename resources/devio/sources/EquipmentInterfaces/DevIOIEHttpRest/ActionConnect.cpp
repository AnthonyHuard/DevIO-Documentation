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
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "stdafx.h"
#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace GeneriqueIE {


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
void ActionConnect::replace(std::string& str, const std::string& from, const std::string& to) 
{
	if(from.empty())
		return;
	size_t pos = 0;
	if((pos = str.find(from, pos)) != std::string::npos) 
		str.replace(pos, from.length(), to);
} 
Action::Result ActionConnect::start()
{
	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);
	m_equipment.setEquipmentHandle( m_connectRequest->sEquipment[0].hHandle);

	if(m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED)
		m_equipment.setCnxIn(true);
	else
		m_equipment.setCnxIn(false);

	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}

	if(!m_equipment.isCnxIn() && Interface::global().parameters[ Interface::ParamEqCnxGetFile ].in((PSZ) m_connectRequest->sEquipment[0].aucParameters).isSet())
	{
		Interface::ideviceService it = Interface::global().m_deviceServiceMap.find((PSZ) m_connectRequest->sEquipment[0].aucAddress);
		if(it != Interface::global().m_deviceServiceMap.end())
		{
			m_equipment.setConnected(true);
			std::string url = it->second.url;
			std::string httpMethod = it->second.httpMethod;
			std::string contentType = it->second.contentType;
			std::string bodytemplate = it->second.bodytemplate;

			if(httpMethod =="POST")
			{
				replace(bodytemplate, "{sensor}", "100");
				replace(bodytemplate, "{value}", "1");
				return startSubAction( new ActionHttpPost(m_equipment,url,bodytemplate,contentType), this, &ActionConnect::subActionHttpGetPostCompleted);
			}
			else if(httpMethod =="GET")
			{
				replace(url, "{sensor}", "100");
				replace(url, "{value}", "1");
				return startSubAction(new ActionHttpGet(m_equipment, url,contentType), this, &ActionConnect::subActionHttpGetPostCompleted);
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad httpMethod %s") % m_equipment.id  %httpMethod;
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				return Failed;
			}
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): callback not found ") % m_equipment.id ;
			if(strlen((PSZ) m_connectRequest->sEquipment[0].aucEquipmentCallAddress)&& (_stricmp((PSZ) m_connectRequest->sEquipment[0].aucEquipmentCallAddress,"null") != 0))
			{
				m_equipment.setConnected(true);
				CHAR			szTCP[DEVIO_LEN_CALL_ADDRESS + 1];
				CHAR			szS[DEVIO_LEN_CALL_ADDRESS + 1];
				CHAR			szHost[DEVIO_LEN_CALL_ADDRESS + 1];
				CHAR			szPort[DEVIO_LEN_CALL_ADDRESS + 1];
				std::string callAddress="";
				if( sscanf((PSZ) m_connectRequest->sEquipment[0].aucEquipmentCallAddress,"%s%s%s%s",szTCP,szS,szHost,szPort) != 4)
				{
					callAddress = std::string((PSZ) m_connectRequest->sEquipment[0].aucEquipmentCallAddress);
				}
				else
				{
					callAddress = std::string(szHost) + ':' + std::string(szPort);
				}
				m_equipment.setDefaultCallAdd(callAddress);
				std::string url = "http://" + m_equipment.getDefaultCallAdd() + "/MONITORING?100=1";
				return startSubAction(new ActionHttpGet(m_equipment, url,"application/json"), this, &ActionConnect::subActionHttpGetPostCompleted);
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): DefaultCallAdd not found ") % m_equipment.id;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}
	}

	if(!m_equipment.isCnxIn() && _stricmp (Interface::global().mode().c_str(),"ATLANTIC") == 0)
	{ 
		m_equipment.setConnected(true);
		
		//Get access token.
		std::string contentType = "application/x-www-form-urlencoded";
		std::string body = "grant_type=client_credentials";
		return startSubAction( new ActionHttpPost(m_equipment,Interface::global().baseUrl() + "token",body,contentType, true), this, &ActionConnect::subActionHttpPostTokenCompleted);	
	}

	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionConnect::subActionHttpGetPostCompleted(Result subActionResult, ActionHttp & subAction)
{	
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}
	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionConnect::subActionHttpPostTokenCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpPostTokenCompleted HTTP Fail") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if (subAction.httpStatus() != 200 )
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = httpStatusToDevioStatus(subAction.httpStatus());
		return Failed;
	}

	json_spirit::mValue JsonAccessToken;
	try {
		json_spirit::read_string_or_throw(subAction.responseValue(), JsonAccessToken);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if(JsonAccessToken.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpPostTokenCompleted subAction.responseValue() not a JSON") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	std::string token;
	json_spirit::mObject obj = JsonAccessToken.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpPostTokenCompleted JSON Object null") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("access_token");
	if (it != obj.end())
		token = it->second.get_str();

	if (token.length())
	{
		m_equipment.setToken(token);
		std::string uniqueId((PSZ)m_connectRequest->sHeader.sPassport.sId.aucName);
		std::string contentType = "application/json";
		return startSubAction( new ActionHttpGet(m_equipment,Interface::global().baseUrl() + "gam/wcfservice/remoteservicerest/devices", contentType, 
			token, uniqueId), this, &ActionConnect::subActionHttpGetDeviceCompleted);	
	}

	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
	
}

Action::Result ActionConnect::subActionHttpGetDeviceCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted HTTP Fail") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if (subAction.httpStatus() != 200 )
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = httpStatusToDevioStatus(subAction.httpStatus());
		return Failed;
	}

	json_spirit::mValue JsonDevices;
	try {
		json_spirit::read_string_or_throw(subAction.responseValue(), JsonDevices);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if(JsonDevices.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted subAction.responseValue() not a JSON") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mObject obj = JsonDevices.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted JSON Object null") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mArray devices;
	json_spirit::mObject::const_iterator it = obj.find("devices");
	if (it != obj.end())
	{
		if(it->second.type() != json_spirit::array_type)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted devices not a JSON ARRAY_TYPE") % m_equipment.id;
			m_equipment.setConnected(false);
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}

		devices = it->second.get_array();
	}

	std::string deviceId = "";
	for (size_t i = 0; i < devices.size(); i++)
	{
		if(devices[i].type() != json_spirit::obj_type)
		{
			m_equipment.setConnected(false);
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}

		json_spirit::mObject device_object = devices[i].get_obj();
		it = device_object.find("id");
		if (it != device_object.end())
		{
			std::stringstream ss;
			if (it->second.type() == json_spirit::str_type)
			{
				ss << it->second.get_str();
				deviceId = ss.str();
			}
			else if (it->second.type() == json_spirit::int_type)
			{
				ss << it->second.get_int();
				deviceId = ss.str();
			}
		}

		if(deviceId == m_equipment.id.equipmentAddress)
		{
			m_equipment.setConnected(true);
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			return Completed;
		}
	}

	
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpGetDeviceCompleted equipment address not found") % m_equipment.id;
	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
}
} }