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
#include "ActionReadData.h"
#include "ActionReadFault.h"
#include "ActionReadEnergyIndicator.h"
#include "ActionAuthentification.h"
#include "Equipment.h"
#include "interface.h"

namespace DevIO { namespace OZWx72IE {
const std::map<std::string, unsigned short> ActionReadData::nameOfMonth = boost::assign::map_list_of<std::string, unsigned short>
	("janvier", 1)("fevrier", 2)("mars", 3)("avril", 4)("mai", 5)("juin", 6)("juillet", 7)("aout", 8)("septembre", 9)("octobre", 10)("novembre", 11)("decembre", 12)
	("janv", 1)("fevr", 2)("avr", 4)("juil", 7)("juill", 7)("sept", 9)("oct", 10)("nov", 11)("dec", 12)
	("january", 1)("february", 2)("march", 3)("april", 4)("may", 5)("june", 6)("july", 7)("august", 8)("september", 9)("october", 10)("november", 11)("december", 12)
	("jan", 1)("feb", 2)("mar", 3)("apr", 4)("jun", 6)("jul", 7)("aug", 8)("sep", 9);

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
	, m_currentData(0)
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") % m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	if(blocAddress == INFO)
		return subActionReadInfo();

	return subActionReadDataPoint();
}

Action::Result ActionReadData::subActionReadInfo()
{
	DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[m_currentData];
	std::string dataAddress((PSZ)object.aucAddress);

	if( dataAddress == FAULT_MESSAGE)
		return startSubAction(new ActionReadFault(m_equipment, m_readWriteRequest, m_currentData), this, &ActionReadData::subActionReadFaultCompleted);

	if(dataAddress == INDICATION_MESSAGE)
		return startSubAction(new ActionReadEnergyIndicator(m_equipment, m_readWriteRequest, m_currentData), this, &ActionReadData::subActionReadEnergyIndicatorCompleted);

	setDataState(m_currentData, DEVIO_BAD_CONFIG);
	return Completed;
}

Action::Result ActionReadData::subActionReadDataPoint()
{
	DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[m_currentData];
	std::string dataAddress((PSZ)object.aucAddress);

	std::stringstream s_requestURL;
	if(m_equipment.indirectAccess())
	{
		//Request URI -> https://mydevice/api/menutree/read_datapoint.format
		s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/menutree/read_datapoint.json";
		s_requestURL << "?SessionId=" << m_equipment.getSessionId();
		s_requestURL << "&Id=" << dataAddress;
	}
	else
	{
		boost::smatch mr;	
		if (!boost::regex_match(dataAddress, mr, boost::regex("([^ ]+)\\/([0-9]+)")))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) data address %") % m_equipment.id %dataAddress;
			setDataState(m_currentData, DEVIO_BAD_CONFIG);
			return Failed;
		}

		std::string address = mr[1].str(); // Data point address
		std::string dpSubKey= mr[2].str(); // Supplement data point identification

		//Request URI -> https://mydevice/api/menutree/read_datapoint_direct.format
		s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/menutree/read_datapoint_direct.json";
		s_requestURL << "?SessionId=" << m_equipment.getSessionId();
		s_requestURL << "&SerialNumber=" << m_equipment.id.equipmentAddress;
		s_requestURL << "&Address=" << address;
		s_requestURL << "&DpSubKey=" << dpSubKey;
	}

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionReadData::subActionHttpGetReadDataPointCompleted);
}

Action::Result ActionReadData::subActionHttpGetReadDataPointCompleted(Result subActionResult, ActionHttp & subAction)
{ 
	/*{
		"Data":
		{
			"Type": ", "Value": "", "Unit": "", "EnumValue": ""
		},
		"Result": ...
		}
	*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted HTTP Fail") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

		return Failed;
	}

	json_spirit::mValue data_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), data_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

		return Failed;
	}

	if(data_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted subAction.responseValue() not a object type") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

		return Failed;
	}

	json_spirit::mObject obj = data_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted JSON Object null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted Result Object null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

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
				return startSubAction(new ActionAuthentification(m_equipment), this, &ActionReadData::subActionAuthentificationCompleted);	
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

		return Failed;
	}

	it = obj.find("Data");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted Data not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

		return Failed;
	}

	json_spirit::mObject data = it->second.get_obj();
	if(data.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted Data JSON Object null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

		return Failed;
	}

	it = data.find("Type");
	if (it == data.end() || (it->second.type() != json_spirit::str_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted Type not found or not a JSON STRING_TYPE") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

		return Failed;
	}

	std::string type = it->second.get_str();
	if(type.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetReadDataPointCompleted type JSON STRING null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		m_currentData++;
		if(m_currentData < m_readWriteRequest->usNumberOfData)
			return subActionReadDataPoint();

		return Failed;
	}

	std::string value = "";
	DevIOTime now = DevIOTime::now();
	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[m_currentData].usType), m_readWriteRequest->sObject[m_currentData].sValue );
	m_readWriteRequest->sObject[m_currentData].sTime = now;
	if(type == "DateTime")
	{
		value = dateTimeValue(data);
		if(value.empty())
			m_readWriteRequest->sObject[m_currentData].usState = DEVIO_NOT_SUPPORTED;
		else
			m_readWriteRequest->sObject[m_currentData].usState = devioValue << value;
	}
	else if(type == "TimeOfDay")
	{
		value = timeOfDayValue(data);
		if(value.empty())
			m_readWriteRequest->sObject[m_currentData].usState = DEVIO_NOT_SUPPORTED;
		else
			m_readWriteRequest->sObject[m_currentData].usState = devioValue << value;
	}
	else if(type == "Enumeration")
	{
		it = data.find("EnumValue");
		if (it != data.end() && (it->second.type() == json_spirit::str_type))
			value = it->second.get_str();

		if(strstr(value.c_str(),"---"))
			m_readWriteRequest->sObject[m_currentData].usState = m_equipment.noData()? (devioValue << "0") : DEVIO_NO_DATA;
		else
			m_readWriteRequest->sObject[m_currentData].usState = devioValue << value;
	}
	else
	{
		it = data.find("Value");
		if (it != data.end() && (it->second.type() == json_spirit::str_type))
			value = it->second.get_str();

		if(strstr(value.c_str(),"----"))
			m_readWriteRequest->sObject[m_currentData].usState = m_equipment.noData()? (devioValue << "0") : DEVIO_NO_DATA;
		else
			m_readWriteRequest->sObject[m_currentData].usState = devioValue << value;
	}
	
	m_currentData++;
	if(m_currentData < m_readWriteRequest->usNumberOfData)
		return subActionReadDataPoint();

	return Completed;
}

Action::Result ActionReadData::subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction)
{	
	if (subActionResult == Failed)
	{
		setDataState(m_currentData, DEVIO_NO_OK);
		return subActionResult;
	}

	return subActionReadDataPoint();
}

std::string ActionReadData::dateTimeValue(json_spirit::mObject data)
{
	/*	...
		"Value": "", // Mardi, 15. Septembre 2020 09:51 
					//	15. Septembre 2020 09:51
	*/

	// "DD/MM/YY hh:mm"
	std::stringstream s_value;
	json_spirit::mObject::const_iterator it = data.find("Value");
	if(it == data.end() || (it->second.type() != json_spirit::str_type))
		return "";

	struct tm date_time = {0};
	std::string tm_day, tm_mon;
	unsigned short month = 0;
	std::istringstream iss(it->second.get_str());
	iss >> tm_day >>std::get_time(&date_time, "%d.") >> tm_mon >> std::get_time( &date_time, "%Y %H:%M");
	if(iss.fail())
	{
		iss.clear();
		iss.str(it->second.get_str());
		iss >> std::get_time(&date_time, "%d.") >> tm_mon >> std::get_time( &date_time, "%Y %H:%M");
		if(iss.fail())
			return "";
	}

	m_equipment.cleanName(tm_mon);
	std::transform(tm_mon.begin(), tm_mon.end(), tm_mon.begin(), ::tolower);
	size_t pos_e = tm_mon.find_last_not_of("_", tm_mon.size());
	if (pos_e < tm_mon.length() - 1 && pos_e != std::string::npos)
		tm_mon.erase(pos_e + 1, tm_mon.size());

	auto i = nameOfMonth.find(tm_mon);
	if(i != nameOfMonth.end())
		month = i->second;

	s_value << std::setw(2) << std::setfill( '0' ) << date_time.tm_mday	<< "/";
	s_value << std::setw(2) << std::setfill( '0' ) << month	<< "/";
	s_value << std::setw(2) << std::setfill( '0' ) << (date_time.tm_year + 1900) % 100 << " "; // Année, deux derniers chiffres
	s_value << std::setw(2) << std::setfill( '0' ) << date_time.tm_hour	<< ":";
	s_value << std::setw(2) << std::setfill( '0' ) << date_time.tm_min;
	return s_value.str();
}

std::string ActionReadData::timeOfDayValue(json_spirit::mObject data)
{
	// "DD hh:mm:ss"
	std::string unit = "";
	json_spirit::mObject::const_iterator it = data.find("Unit");
	if(it == data.end() || (it->second.type() != json_spirit::str_type))
		return "";

	unit = it->second.get_str();
	replace(unit, "d", "%d");
	replace(unit, "h", "%H");
	replace(unit, "m", "%M");
	replace(unit, "s", "%S");
	
	std::stringstream s_value;
	it = data.find("Value");
	if(it == data.end() || (it->second.type() != json_spirit::str_type))
		return "";

	struct tm time_of_day = {0};
	std::istringstream iss(it->second.get_str());
	iss >> std::get_time( &time_of_day, unit.c_str() );
	
	s_value << std::setw(2) << std::setfill( '0' ) << time_of_day.tm_mday	<< " ";
	s_value << std::setw(2) << std::setfill( '0' ) << time_of_day.tm_hour	<< ":";
	s_value << std::setw(2) << std::setfill( '0' ) << time_of_day.tm_min	<< ":";
	s_value << std::setw(2) << std::setfill( '0' ) << time_of_day.tm_sec;
	return s_value.str();
}

void ActionReadData::replace(std::string& str, const std::string& from, const std::string& to) 
{
	if(from.empty())
		return;
	size_t pos = 0;
	if((pos = str.find(from, pos)) != std::string::npos)
		str.replace(pos, from.length(), to);
}
Action::Result ActionReadData::subActionReadFaultCompleted(Result subActionResult, ActionReadFault & subAction)
{
	m_currentData++;
	if(m_currentData < m_readWriteRequest->usNumberOfData)
		return subActionReadInfo();

	return subActionResult;
}

Action::Result ActionReadData::subActionReadEnergyIndicatorCompleted(Result subActionResult, ActionReadEnergyIndicator & subAction)
{
	m_currentData++;
	if(m_currentData < m_readWriteRequest->usNumberOfData)
		return subActionReadInfo();

	return subActionResult;
}
}}