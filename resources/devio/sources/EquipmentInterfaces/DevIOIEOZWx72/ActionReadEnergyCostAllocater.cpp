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
#include "ActionReadEnergyCostAllocater.h"
#include "ActionAuthentification.h"
#include "ActionHttp.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace OZWx72IE {

ActionReadEnergyCostAllocater::ActionReadEnergyCostAllocater(Equipment & equipment,DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: ActionReadHistorical(equipment, historicalRequest)
{
}

std::string ActionReadEnergyCostAllocater::traceName() const
{
	return "reading energy cost allocater";
}

Action::Result ActionReadEnergyCostAllocater::start()
{
	return subActionEnergyCostAllocater();
}

Action::Result ActionReadEnergyCostAllocater::subActionEnergyCostAllocater()
{
	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	// Request URI ->  http://mydevice/api/eca/download.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/eca/download.json";
	s_requestURL << "?SessionId=" << m_equipment.getSessionId();
	s_requestURL << "&Type=csv";

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionReadEnergyCostAllocater::subActionHttpGetCompleted);
}

Action::Result ActionReadEnergyCostAllocater::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"Download": {},
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted HTTP Fail") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mValue download_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), download_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setState(DEVIO_NO_OK);
		return Failed;
	}

	if(download_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted subAction.responseValue() not a object type") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = download_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted JSON Object null") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted Result Object null") % m_equipment.id;
		setState(DEVIO_NO_OK);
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
				return startSubAction(new ActionAuthentification(m_equipment), this, &ActionReadEnergyCostAllocater::subActionAuthentificationCompleted);
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	it = obj.find("Download ");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted Download not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject download = it->second.get_obj();
	if (download.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted Download JSON Object null") % m_equipment.id;
		setState(DEVIO_NO_DATA);
		return Completed;
	}

	json_spirit::mObject::const_iterator it_data = download.find("Data");
	if (it_data == obj.end() || (it_data->second.type() != json_spirit::str_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted Data not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}

	std::string data = it_data->second.get_str();
	if(data.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadEnergyCostAllocater::subActionHttpGetCompleted no data found") % m_equipment.id;
		setState(DEVIO_NO_DATA);
		return Completed;
	}

	return subActionReadData(data);
}

Action::Result ActionReadEnergyCostAllocater::subActionReadData(const std::string& data)
{
	/*	
	Linge 1		;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	Linge 2		;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	Linge 3		Plant information;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;; 
	Linge 4		;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	Linge 5		Plant name;Device address;Device type;Serial number;IP address;File created on;;File version;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;; 
	Linge 6		OZW772.16;1.0.4;OZW772.16;00FD00FF67C9;172.24.76.132;11:46;26.05.2020;1.00;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	Linge 7		;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	Linge 8		Meter data;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	Linge 9		;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	Linge 10	Device information;;;;Meter information;;;;;Current values;;;;Meter state;;;Last due day;;Last but one due day;;Calendar monthly values;;;;;;;;;;;;;;;;;;;;;;;;Start value Web server;; 
	Linge 11    Device name;Device address;Device type;Serial number;Meter name;Medium;Production number;Identification number;Unit;Current value;Time of day;Date;Operating hours;Meter state;Time of day;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Current value;Time of day;Date
	Linge 12	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	Linge 13	{values}
	Linge N		Meter replacement;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;; 
	Linge N+1	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	Linge N+2	Device information;;;;Meter information;;;;;Last values;;;;Meter state;;;Last due day;;Last but one due day;;Calendar monthly values;;;;;;;;;;;;;;;;;;;;;;;;Start value Web server;; 
	Linge N+3	Device name;Device address;Device type;Serial number;Meter name;Medium;Production number;Identification number;Unit;Current value;Time of day;Date;Operating hours;Meter state;Time of day;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Value;Date;Current value;Time of day;Date*/

	return readHistorical();
}

Action::Result ActionReadEnergyCostAllocater::readHistorical()
{
	setState( DEVIO_NO_DATA);
	return Completed;
}

Action::Result ActionReadEnergyCostAllocater::subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction)
{	
	if (subActionResult == Failed )
	{
		setState(DEVIO_NO_OK);
		return subActionResult;
	}

	return subActionEnergyCostAllocater();
}
}}