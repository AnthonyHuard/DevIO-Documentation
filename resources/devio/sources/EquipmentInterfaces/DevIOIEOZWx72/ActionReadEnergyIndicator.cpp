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
#include "ActionReadEnergyIndicator.h"
#include "ActionAuthentification.h"
#include "ActionHttp.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace OZWx72IE {

ActionReadEnergyIndicator::ActionReadEnergyIndicator(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, USHORT currentData)
	: ActionReadData(equipment, readWriteRequest)
	, m_currentData(currentData)
{
}

std::string ActionReadEnergyIndicator::traceName() const
{
	return "reading energy indicator";
}

Action::Result ActionReadEnergyIndicator::start()
{
	return subActionStatus();
}

Action::Result ActionReadEnergyIndicator::subActionStatus()
{
	//Request URI -> http://mydevice/api/energyindicator/status.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/energyindicator/status.json";
	s_requestURL << "?SessionId=" << m_equipment.getSessionId();

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionReadEnergyIndicator::subActionHttpGetEnergyIndicatorStatusCompleted);
}

Action::Result ActionReadEnergyIndicator::subActionHttpGetEnergyIndicatorStatusCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"IsIndicationActive": "false", or "IsIndicationActive": "true",
		"HasIndication": "false", or "HasIndication": "true",
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetEnergyIndicatorStatusCompleted HTTP Fail") % m_equipment.id;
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetEnergyIndicatorStatusCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	if(status_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetEnergyIndicatorStatusCompleted subAction.responseValue() not a object type") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = status_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetEnergyIndicatorStatusCompleted JSON Object null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetEnergyIndicatorStatusCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetEnergyIndicatorStatusCompleted Result Object null") % m_equipment.id;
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
				return startSubAction(new ActionAuthentification(m_equipment), this, &ActionReadEnergyIndicator::subActionAuthentificationCompleted);
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetEnergyIndicatorStatusCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	bool hasIndication = false;
	it = obj.find("HasIndication");
	if (it != obj.end() && (it->second.type() == json_spirit::str_type))
	{
		std::string s_hasIndication = it->second.get_str();
		if(s_hasIndication == "true")
			hasIndication = true;
	}

	if(!hasIndication)
	{
		setAllDataState(DEVIO_NO_DATA);
		return Completed;
	}

	// Request URI -> http://mydevice/api/energyindicator/list.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/energyindicator/list.json";
	s_requestURL << "?SessionId=" << m_equipment.getSessionId();

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionReadEnergyIndicator::subActionHttpGetCompleted);
}

Action::Result ActionReadEnergyIndicator::subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction)
{	
	if (subActionResult == Failed )
	{
		setAllDataState(DEVIO_NO_OK);
		return subActionResult;
	}

	return subActionStatus();
}

Action::Result ActionReadEnergyIndicator::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"Indications": ["Text": "" "Device": { "Name": "", "Addr": "", "Type": ""}, ...
		], 
		"IndicationsText": "",
		"Result": ...
	}*/ 

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetCompleted HTTP Fail") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mValue energyInd_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), energyInd_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	if(energyInd_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetCompleted subAction.responseValue() not a object type") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = energyInd_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetCompleted JSON Object null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetCompleted Result Object null") % m_equipment.id;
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

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	it = obj.find("Indications");
	if (it != obj.end() && (it->second.type() == json_spirit::array_type))
	{
		json_spirit::mArray indications = it->second.get_array();
		if(indications.size() != 0)
			return indicationMessage(indications);
	}

	setDataState(m_currentData, DEVIO_NO_DATA);
	return Completed;
}

Action::Result ActionReadEnergyIndicator::indicationMessage(json_spirit::mArray indications)
{
	for (size_t i = 0; i < indications.size(); i++)
	{
		if(indications[i].type() != json_spirit::obj_type)
			continue;

		json_spirit::mObject indication = indications[i].get_obj();
		json_spirit::mObject::const_iterator it_indication = indication.find("Device");
		if (it_indication == indication.end() || (it_indication->second.type() != json_spirit::obj_type))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetCompleted Device not found or not a JSON OBJECT_TYPE") % m_equipment.id;
			setDataState(m_currentData, DEVIO_NO_OK);
			return Failed;
		}

		json_spirit::mObject device = it_indication->second.get_obj();
		json_spirit::mObject::const_iterator it_device = device.find("Addr");
		if (it_device == device.end() || (it_device->second.type() != json_spirit::str_type))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetCompleted Addr not found or not a JSON STRING_TYPE") % m_equipment.id;
			setDataState(m_currentData, DEVIO_NO_OK);
			return Failed;
		}

		std::string deviceAddr = it_device->second.get_str();
		if(deviceAddr.empty() || deviceAddr != m_equipment.getDeviceAddr())
			continue;

		it_indication = indication.find("Text");
		if (it_indication == indication.end() || (it_indication->second.type() != json_spirit::str_type))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyIndicator::subActionHttpGetCompleted Text not found or not a JSON STRING_TYPE") % m_equipment.id;
			setDataState(m_currentData, DEVIO_NO_OK);
			return Failed;
		}

		std::string message = it_indication->second.get_str();
		if(message.empty())
			setDataState(m_currentData, DEVIO_NO_OK);
		else
		{
			m_equipment.cleanName(message);
			DevIOTime now = DevIOTime::now();
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[m_currentData].usType), m_readWriteRequest->sObject[m_currentData].sValue );
			m_readWriteRequest->sObject[m_currentData].sTime = now;
			m_readWriteRequest->sObject[m_currentData].usState = devioValue << message;
		}

		return Completed;
	}

	setDataState(m_currentData, DEVIO_NO_DATA);
	return Completed;
}

}}