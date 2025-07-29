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
#include "ActionReadFault.h"
#include "ActionAuthentification.h"
#include "ActionHttp.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace OZWx72IE {

ActionReadFault::ActionReadFault(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, USHORT currentData)
	: ActionReadData(equipment, readWriteRequest)
	, m_currentData(currentData)
{
}

std::string ActionReadFault::traceName() const
{
	return "reading fault";
}

Action::Result ActionReadFault::start()
{
	return subActionStatus();
}

Action::Result ActionReadFault::subActionStatus()
{
	//Request URI -> https://mydevice/api/fault/status.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/fault/status.json";
	s_requestURL << "?SessionId=" << m_equipment.getSessionId();

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionReadFault::subActionHttpGetFaultStatusCompleted);
}

Action::Result ActionReadFault::subActionHttpGetFaultStatusCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"HasFault": "false", or "HasFault": "true"
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetFaultStatusCompleted HTTP Fail") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mValue status_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), status_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetFaultStatusCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	if(status_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetFaultStatusCompleted subAction.responseValue() not a object type") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = status_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetFaultStatusCompleted JSON Object null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetFaultStatusCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetFaultStatusCompleted Result Object null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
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

			// Session not valid, get new SessionId.
			if(nr == "2")	
				return startSubAction(new ActionAuthentification(m_equipment), this, &ActionReadFault::subActionAuthentificationCompleted);
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetFaultStatusCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	bool hasFault = false;
	it = obj.find("HasFault");
	if (it != obj.end() && (it->second.type() == json_spirit::str_type))
	{
		std::string s_hasFault = it->second.get_str();
		if(s_hasFault == "true")
			hasFault = true;
	}

	if(!hasFault)
	{
		setAllDataState(DEVIO_NO_DATA);
		return Completed;
	}

	//Request URI -> http://mydevice/api/fault/device.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/fault/device.json";
	s_requestURL << "?SessionId=" << m_equipment.getSessionId();
	s_requestURL << "&SerialNumber=" << m_equipment.id.equipmentAddress;

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionReadFault::subActionHttpGetCompleted);
}

Action::Result ActionReadFault::subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction)
{	
	if (subActionResult == Failed )
	{
		setAllDataState(DEVIO_NO_OK);
		return subActionResult;
	}

	return subActionStatus();
}

Action::Result ActionReadFault::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"Fault": { "Text": "", "Date": "", "Time": "", "Id": "" "Device": { "Name": "", "Addr": "", "Type": ""}}
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetCompleted HTTP Fail") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mValue faults_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), faults_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	if(faults_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetCompleted subAction.responseValue() not a object type") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = faults_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetCompleted JSON Object null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetCompleted Result Object null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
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

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadFault::subActionHttpGetCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject fault_obj;
	it = obj.find("Fault");
	if (it != obj.end() && (it->second.type() == json_spirit::obj_type))
		fault_obj = it->second.get_obj();

	if(!fault_obj.empty())
	{
		json_spirit::mObject::const_iterator it_fault = fault_obj.find("Text");
		if (it_fault != fault_obj.end() && (it_fault->second.type() == json_spirit::str_type))
		{
			std::string fault = it_fault->second.get_str();
			if(fault.empty())
				setDataState(m_currentData, DEVIO_NO_OK);
			else
			{
				m_equipment.cleanName(fault);
				DevIOTime now = DevIOTime::now();
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[m_currentData].usType), m_readWriteRequest->sObject[m_currentData].sValue );
				m_readWriteRequest->sObject[m_currentData].sTime = now;
				m_readWriteRequest->sObject[m_currentData].usState = devioValue << fault;
			}
			return Completed;
		}
	}
	
	setDataState(m_currentData, DEVIO_NO_DATA);
	return Completed;
}
}}