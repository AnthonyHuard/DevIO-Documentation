//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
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

namespace DevIO { namespace rotronicRMSIE {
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

	if (m_equipment.connected())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : already connected") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}		
	
	return subActionAuthentification();
}

Action::Result ActionConnect::subActionAuthentification()
{
	// Token Request : 
	// Parameter:
	// {UserId: 1234, Username : "Meier", Password : 12$456, RequestType : "DataHistory", ExpirationDays : 30}
	json_spirit::mObject request_data;
	request_data["UserId"] = m_equipment.getUserId();
	request_data["Username"] = m_equipment.getUser();
	request_data["Password"] = m_equipment.getPwd();
	request_data["RequestType"] = m_equipment.getRequestType();
	request_data["ExpirationDays"] = Interface::global().expirationDays();

	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return startSubAction(new ActionHttpPost(m_equipment, Interface::global().baseUrl() + "API/RequestToken.ashx", request_data, "application/json", true), this, &ActionConnect::subActionHttpPostTokenCompleted);
}

Action::Result ActionConnect::subActionHttpPostTokenCompleted(Result subActionResult, ActionHttp & subAction)
{
	// Example:
	/*{UserId: 1234, RequestType: DataHistory, Token: xxxxxxxxxxxxxxxxxxx.xxxxxxxxxxxxxxxxxxx.xxxxxxxxxxxxxxxxxxxxxxxxx, Status: OK} */
	if (subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionConnect::subActionHttpPostTokenCompleted HTTP Fail") % m_equipment.id;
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

	json_spirit::mValue jsonAccessToken;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), jsonAccessToken);
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionConnect::subActionHttpPostTokenCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if(jsonAccessToken.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionConnect::subActionHttpPostTokenCompleted subAction.responseValue() not a JSON") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mObject obj = jsonAccessToken.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : ActionConnect::subActionHttpPostTokenCompleted JSON Object null") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	std::string token = "";
	json_spirit::mObject::const_iterator it = obj.find("Token");
	if (it != obj.end())
		token = it->second.get_str();

	if (token.length())
	{
		m_equipment.setToken(token);
		return Completed;
	}

	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;
}
}}