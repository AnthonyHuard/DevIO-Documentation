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
   #pragma warning( disable : 4275 4786 4503)
#endif

#include "stdafx.h"
#include "Interface.h"
#include "Equipment.h"
#include "ActionWriteData.h"
#include "ActionAuthentification.h"

namespace DevIO { namespace OZWx72IE {
// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
	, m_currentData(0)
{
}

ActionWriteData::~ActionWriteData()
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Un input/output périodique ne fait que du read
		setAllDataState( DEVIO_NO_BD_REFRESH );
		return Completed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState(DEVIO_ILLEGAL);
		return Failed;
	}

	return subActionWriteDataPoint();
}

Action::Result ActionWriteData::subActionWriteDataPoint()
{
	DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[m_currentData];
	std::string dataAddress((PSZ)object.aucAddress);

	std::stringstream s_requestURL;
	if(m_equipment.indirectAccess())
	{
		//Request URI -> https://mydevice/api/menutree/write_datapoint.format
		s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/menutree/write_datapoint.json";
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

		//Request URI -> https://mydevice/api/menutree/write_datapoint_direct.format
		s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/menutree/write_datapoint_direct.json";
		s_requestURL << "?SessionId=" << m_equipment.getSessionId();
		s_requestURL << "&SerialNumber=" << m_equipment.id.equipmentAddress;
		s_requestURL << "&Address=" << address;
		s_requestURL << "&DpSubKey=" << dpSubKey;
	}

	std::string dataType = type(object);
	s_requestURL << "&Type=" << dataType;

	std::string dataValue = value(object, dataType);
	if(dataValue.empty())
	{
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	s_requestURL << dataValue;
	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionWriteData::subActionHttpGetWriteDataPointCompleted);
}

Action::Result ActionWriteData::subActionHttpGetWriteDataPointCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"Result":{
			"Success": "false", "Error": {Txt": "Write failed", "Nr": "3"}}   if the value could not be written, or

		"Result":{
			"Success": "true"}

	}*/


	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpGetWriteDataPointCompleted HTTP Fail") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mValue device_root_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), device_root_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpGetWriteDataPointCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	if(device_root_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpGetWriteDataPointCompleted subAction.responseValue() not a object type") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = device_root_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpGetWriteDataPointCompleted JSON Object null") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpGetWriteDataPointCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpGetWriteDataPointCompleted Result Object null") % m_equipment.id;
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
				return startSubAction(new ActionAuthentification(m_equipment), this, &ActionWriteData::subActionAuthentificationCompleted);
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpGetWriteDataPointCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		setDataState(m_currentData, DEVIO_NO_OK);
		return Failed;
	}

	m_currentData++;
	if(m_currentData < m_readWriteRequest->usNumberOfData)
		return subActionWriteDataPoint();

	setDataState(m_currentData, DEVIO_OK);
	return Completed;
}

Action::Result ActionWriteData::subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction)
{	
	if (subActionResult == Failed)
	{
		setDataState(m_currentData, DEVIO_NO_OK);		
		return subActionResult;
	}

	return subActionWriteDataPoint();
}

std::string ActionWriteData::type(DEVIO_SRV_OBJECT& sObject)
{
	std::string type = "";
	switch (sObject.usType)
	{
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			type = "Enumeration";
			break;
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:
		case DEVIO_DATA_FLOAT:
		case DEVIO_DATA_DOUBLE: 
			type = "Numeric";
			break;
		case DEVIO_DATA_STRING:
			{
				if(strstr((PSZ)sObject.aucParameters,"-DT"))
					type = "DateTime";
				else if(strstr((PSZ)sObject.aucParameters,"-TOD")) 
					type = "TimeOfDay";
				else
					type = "String";
			}
			break;
		default:
			break;
	}

	return type;
}

std::string ActionWriteData::value(DEVIO_SRV_OBJECT& sObject, const std::string& type)
{
	std::stringstream s_ozwValue;
	switch(sObject.usType)
	{
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			s_ozwValue << "&Value=" << (int)sObject.sValue.by;
			return s_ozwValue.str();
		case DEVIO_DATA_USHORT:
		case DEVIO_DATA_SHORT: 
			s_ozwValue << "&Value=" << (int)sObject.sValue.s << "&IsValid=true";
			return s_ozwValue.str();
		case DEVIO_DATA_UINT:
		case DEVIO_DATA_INT:
		case DEVIO_DATA_ULONG:
		case DEVIO_DATA_LONG:	
			s_ozwValue << "&Value=" << sObject.sValue.l << "&IsValid=true";
			return s_ozwValue.str();
		case DEVIO_DATA_DOUBLE:	
			s_ozwValue << "&Value=" << sObject.sValue.d << "&IsValid=true";
			return s_ozwValue.str();
		case DEVIO_DATA_FLOAT:
			s_ozwValue << "&Value=" << (double)sObject.sValue.f << "&IsValid=true";
			return s_ozwValue.str();
		case DEVIO_DATA_STRING: // String
			{
				std::auto_ptr<char> buffer(new char[sObject.sValue.sBuffer.usLengthMax]);
				size_t s = wcstombs(buffer.get(), reinterpret_cast<const wchar_t *>(sObject.sValue.sBuffer.pvData), sObject.sValue.sBuffer.usLength);
				if (s != (size_t)-1)
					buffer.get()[s] = '\0';

				if(type == "TimeOfDay") // "DD hh:mm:ss"
				{
					std::string timeOfDay = std::string(buffer.get());
					if( timeOfDay.substr( 2, 1 ) == " " && timeOfDay.substr( 5, 1 ) == ":" 
						&& timeOfDay.substr( 8, 1 ) == ":" && timeOfDay.length() == 11)
					{
						// Value_DD=...&Value_hh=...&Value_mm=...&Value_ss=...&IsValid=true
						s_ozwValue << "&Value_DD=" << std::setw(2) << std::setfill( '0' ) << atoi( timeOfDay.substr( 0, 2 ).c_str());
						s_ozwValue << "&Value_hh=" << std::setw(2) << std::setfill( '0' ) << atoi( timeOfDay.substr( 3, 2 ).c_str());
						s_ozwValue << "&Value_mm=" << std::setw(2) << std::setfill( '0' ) << atoi( timeOfDay.substr( 6, 2 ).c_str());
						s_ozwValue << "&Value_ss=" << std::setw(2) << std::setfill( '0' ) << atoi( timeOfDay.substr( 9, 2 ).c_str());
						s_ozwValue << "&IsValid=true";
						return s_ozwValue.str();
					}
					else
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpGetWriteDataPointCompleted Wrong Time of Day Format(DD hh:mm:ss)") % m_equipment.id;
				}
				else if(type == "DateTime") // "DD/MM/YY hh:mm"
				{
					std::string dateTime = std::string(buffer.get());
					if( dateTime.substr( 2, 1 ) == "/" && dateTime.substr( 5, 1 ) == "/" 
						&& dateTime.substr( 8, 1 ) == " " && dateTime.substr( 11, 1 ) == ":" && dateTime.length() == 14)
					{
						//Value_hh=...&Value_mm=...&Value_DD=...&Value_MM=...&Value_YY=...&IsValid=true
						s_ozwValue << "&Value_hh=" << std::setw(2) << std::setfill( '0' ) << atoi( dateTime.substr( 9, 2 ).c_str());
						s_ozwValue << "&Value_mm=" << std::setw(2) << std::setfill( '0' ) << atoi( dateTime.substr( 12, 2 ).c_str());
						s_ozwValue << "&Value_DD=" << std::setw(2) << std::setfill( '0' ) << atoi( dateTime.substr( 0, 2 ).c_str());
						s_ozwValue << "&Value_MM=" << std::setw(2) << std::setfill( '0' ) << atoi( dateTime.substr( 3, 2 ).c_str());
						s_ozwValue << "&Value_YY=" << std::setw(2) << std::setfill( '0' ) << atoi( dateTime.substr( 6, 2 ).c_str());
						s_ozwValue << "&IsValid=true";
						return s_ozwValue.str();
					}
					else
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpGetWriteDataPointCompleted Wrong Date and Time Format(DD/MM/YY hh:mm)") % m_equipment.id;
				}
				else
				{
					s_ozwValue << "&Value=" << std::string(buffer.get());
					return s_ozwValue.str();
				}
			}
		case DEVIO_DATA_ARRAY: //Array
			break;
		default:
			break;
	}

	return std::string("");
}
}}