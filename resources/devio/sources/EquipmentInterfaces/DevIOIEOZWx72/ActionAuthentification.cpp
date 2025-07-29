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
#include "ActionAuthentification.h"
#include "ActionHttp.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace OZWx72IE {

ActionAuthentification::ActionAuthentification(Equipment & equipment)
	: Action( equipment )
{
}

std::string ActionAuthentification::traceName() const
{
	return "getting session id";
}

Action::Result ActionAuthentification::start()
{
	//Get Session ID.
	//requestURI -> https://mydevice/api/auth/login.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/auth/login.json";
	s_requestURL << "?user=" << m_equipment.user();
	s_requestURL <<"&pwd=";

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL, m_equipment.pwd()), this, &ActionAuthentification::subActionHttpGetCompleted);
}

Action::Result ActionAuthentification::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"SessionId": "", 
		"Result": { "Success": "true" } or "Result": { "Success": "false", "Error": {"Txt": "", "Nr": ""}}
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionAuthentification::subActionHttpGetCompleted HTTP Fail") % m_equipment.id;
		return Failed;
	}

	json_spirit::mValue sessionId_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), sessionId_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionAuthentification::subActionHttpGetCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		return Failed;
	}

	if(sessionId_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionAuthentification::subActionHttpGetCompleted subAction.responseValue() not a object type") % m_equipment.id;
		return Failed;
	}

	json_spirit::mObject obj = sessionId_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionAuthentification::subActionHttpGetCompleted JSON Object null") % m_equipment.id;
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionAuthentification::subActionHttpGetCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionAuthentification::subActionHttpGetCompleted Result Object null") % m_equipment.id;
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

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionAuthentification::subActionHttpGetCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		return Failed;
	}

	std::string sessionId = "";
	it = obj.find("SessionId");
	if (it != obj.end() && (it->second.type() == json_spirit::str_type))
		sessionId = it->second.get_str();

	if (sessionId.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionAuthentification::subActionHttpGetCompleted SessionId value null") % m_equipment.id;
		return Failed;
	}

	// Une session a un délai d'expiration relatif de 15 minutes pour l'inactivité
	// de l'utilisateur, et un délai d'expiration absolu de 24 heures -> Error Text : sessionnotvalid, Error Number : 2.
	m_equipment.setSessionId(sessionId);
	return Completed;
}
}}