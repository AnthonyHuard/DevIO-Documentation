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
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "stdafx.h"
#include "ActionReadData.h"
#include "Equipment.h"
#include "interface.h"

namespace DevIO { namespace GeneriqueIE {

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	if ((_stricmp (Interface::global().mode().c_str(),"ATLANTIC") == 0)) // mode atlantic
		return "Read States";
	else if((m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC) || m_equipment.isCnxIn())
		return "Read data but just do NOTHINGS";
	else
		return "Get file data";
}
Action::Result ActionReadData::start()
{
	if (_stricmp (Interface::global().mode().c_str(),"ATLANTIC") == 0)
	{
		if(m_equipment.pushdata().size())
			return readPushData();
		
		if(!m_equipment.isCnxIn())
		{
			setAllDataState(DEVIO_NO_BD_REFRESH);
			return atlanticReadData();
		}
	}
	else if(m_equipment.pushdata().size() && m_equipment.isCnxIn())
	{
		setAllDataState(DEVIO_NO_BD_REFRESH);	
		return readPushData();
	}
	else // mode générique
	{
		setAllDataState(DEVIO_NO_BD_REFRESH);	
		if((m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC)||m_equipment.isCnxIn())
			return Completed;

		Interface::ideviceService it = Interface::global().m_deviceServiceMap.find((PSZ) m_readWriteRequest->aucEquipmentAddress);
		if(it != Interface::global().m_deviceServiceMap.end())
		{
			std::string url = it->second.url;
			std::string httpMethod = it->second.httpMethod;
			std::string contentType = it->second.contentType;
			std::string bodytemplate = it->second.bodytemplate;

			if(httpMethod =="POST")
			{
				replace(bodytemplate, "{sensor}", "100");
				replace(bodytemplate, "{value}", "1");
				return startSubAction( new ActionHttpPost(m_equipment,url,bodytemplate,contentType), this, &ActionReadData::subActionHttpGetPostCompleted);
			}
			else if(httpMethod =="GET")
			{
				replace(url, "{sensor}", "100");
				replace(url, "{value}", "1");
				return startSubAction(new ActionHttpGet(m_equipment, url,contentType), this, &ActionReadData::subActionHttpGetPostCompleted);
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad httpMethod %s") % m_equipment.id  %httpMethod;
				return Failed;
			}
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): callback not found ") % m_equipment.id ;
			if(m_equipment.getDefaultCallAdd() != "")
			{
				std::string url = "http://" + m_equipment.getDefaultCallAdd() + "/MONITORING?100=1";
				return startSubAction(new ActionHttpGet(m_equipment, url,"application/json"), this, &ActionReadData::subActionHttpGetPostCompleted);
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): DefaultCallAdd not found ") % m_equipment.id ;
			return Failed;
		}
	
	}

	return Completed;
}
Action::Result ActionReadData::readPushData()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): Read States") % m_equipment.id;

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

	for(USHORT i=0; i < m_readWriteRequest->usNumberOfData; i++)
	{
		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[i];
		std::string dataAddress((PSZ)object.aucAddress);
	
		Equipment::lineData::iterator it = std::find_if ( m_equipment.pushdata().begin (), m_equipment.pushdata().end (), 
											boost::bind ( &Equipment::s_LINE_DATA::sensorId, _1 ) == dataAddress );
		if(it == m_equipment.pushdata().end())
			continue;
		
		Equipment::s_LINE_DATA sample = *it;
		m_equipment.pushdata().erase(it);
		if ((_stricmp (Interface::global().mode().c_str(),"ATLANTIC") == 0) && sample.error) // Seulement en mode atlantic.
			setDataState(i, DEVIO_NO_OK);
		else
		{
			objectsValue(sample.value, object);
			if(!objectsTime(sample.timestamp, object))
				return Failed;
		}
	}

	return Completed;
}
Action::Result ActionReadData::atlanticReadData()
{
	/*{
		"readDevices": [
			{
				"deviceId":1,
				"states": [58765,58764]
			}
		],
		"callBackUrl":"http://testCallback.com"}*/
		
	std::string url = Interface::global().baseUrl();
	std::string contentType = "application/json";
	std::string uniqueId((PSZ)m_readWriteRequest->sHeader.sPassport.sId.aucName);
	std::string dataAddress = std::string((PSZ) m_readWriteRequest->sObject[0].aucAddress);	
	if((m_readWriteRequest->usNumberOfData == 1) && strstr(dataAddress.c_str(),"connectivityDiagnostic"))
	{

		url += "gam/b2b/device/devices/" + m_equipment.id.equipmentAddress + "/connectivityDiagnostic";
		return startSubAction(new ActionHttpGet(m_equipment, url, contentType, m_equipment.getToken(), uniqueId, "clientId"), this, &ActionReadData::subActionHttpGetCompleted);
	}
	else
	{
		json_spirit::mArray states;
		std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
		if((m_readWriteRequest->usNumberOfData == 1) 
			&& (blocAddress.empty())) // c'est une donnée unitaire
		{
			bool cached = false;
			std::string dataParameters = (PCSTR)m_readWriteRequest->sObject[0].aucParameters;
			cached = Interface::global().parameters[Interface::ParamCached].in((PCSTR)dataParameters.c_str()).isSet();
	
			if(cached)
				url += "gam/wcfservice/remoteservicerest/exec/readCachedStates";
			else
				url += "gam/wcfservice/remoteservicerest/exec/readStates";	

			std::string dataAddress((PSZ)m_readWriteRequest->sObject[0].aucAddress);
			states.push_back(dataAddress);
		
		}
		else
		{
			bool cached = false;
			std::string blocParameters = (PCSTR)m_readWriteRequest->aucBlocParameters;
			cached = Interface::global().parameters[Interface::ParamCached].in((PCSTR)blocParameters.c_str()).isSet();
	
			if(cached)
				url += "gam/wcfservice/remoteservicerest/exec/readCachedStates";
			else
				url += "gam/wcfservice/remoteservicerest/exec/readStates";	

			for(USHORT i=0; i < m_readWriteRequest->usNumberOfData; i++)
			{
				std::string dataAddress((PSZ)m_readWriteRequest->sObject[i].aucAddress);
				states.push_back(dataAddress);
			}
		}

		json_spirit::mObject readDevices_Obj;
		readDevices_Obj["deviceId"] = m_equipment.id.equipmentAddress;
		readDevices_Obj["states"] = states;

		json_spirit::mArray readDevices;
		readDevices.push_back(readDevices_Obj);

		json_spirit::mObject callBack_Obj;
		callBack_Obj["readDevices"] = readDevices;
		callBack_Obj["callBackUrl"] = Interface::global().listenUrl() + "/DevIO/api/v1/devices/pushdata";
		try 
		{
			std::string body = json_spirit::write_string( (const json_spirit::mValue &) callBack_Obj );
			return startSubAction( new ActionHttpPost(m_equipment, url, body, contentType, 
													false, m_equipment.getToken(), uniqueId), this, &ActionReadData::subActionHttpPostCompleted);
		} 
		catch(const std::exception&) 
		{
		}
	}

	return Failed;
}
Action::Result ActionReadData::subActionHttpGetPostCompleted(Result subActionResult, ActionHttp & subAction)
{	
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		return Failed;
	}
	return Completed;
}

Action::Result ActionReadData::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{	
	if (subActionResult == Failed || subAction.httpStatus() != 200)
	{
		setAllDataState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	json_spirit::mValue JsondeviceExecutions;
	try {
		json_spirit::read_string_or_throw(subAction.responseValue(), JsondeviceExecutions);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpPostCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	if(JsondeviceExecutions.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpPostCompleted subAction.responseValue() not a JSON") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mArray deviceExecutions;
	json_spirit::mObject obj = JsondeviceExecutions.get_obj();
	json_spirit::mObject::const_iterator it = obj.find("deviceExecutions");
	if (it != obj.end())
	{
		if(it->second.type() != json_spirit::array_type)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpPostCompleted deviceExecutions not a JSON ARRAY_TYPE") % m_equipment.id;
			setAllDataState(DEVIO_NO_OK);
			return Failed;
		}

		deviceExecutions = it->second.get_array();
	}

	json_spirit::mArray stateExecutions;
	for (size_t id = 0; id < deviceExecutions.size(); id++)
	{
		json_spirit::mObject deviceExecutions_mObject = deviceExecutions[id].get_obj(); // Normalement un seul object par équipement
		it = deviceExecutions_mObject.find(Interface::global().deviceIdKey());
		if (it != deviceExecutions_mObject.end())
		{
			std::stringstream ss;
			if (it->second.type() == json_spirit::int_type)
				ss << it->second.get_int();	
			else if(it->second.type() == json_spirit::str_type)
				ss << it->second.get_str();	

			if (_stricmp (ss.str().c_str(), m_equipment.id.equipmentAddress.c_str()) != 0)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpPostCompleted %s(%s) not found") 
					% m_equipment.id
					% Interface::global().deviceIdKey()
					% ss.str();
				setAllDataState(DEVIO_NO_OK);
				return Failed;
			}
		}

		it = deviceExecutions_mObject.find("stateExecutions");
		if (it != deviceExecutions_mObject.end())
		{
			if(it->second.type() != json_spirit::array_type)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpPostCompleted stateExecutions not a JSON ARRAY_TYPE") % m_equipment.id;
				setAllDataState(DEVIO_NO_OK);
				return Failed;
			}

			stateExecutions = it->second.get_array();
			break;
		}
	}

	for (size_t is = 0; is < stateExecutions.size(); is++)
	{
		if(stateExecutions[is].type() != json_spirit::obj_type)
		{
			setAllDataState(DEVIO_NO_OK);
			return Failed;
		}

		json_spirit::mObject state_mObject = stateExecutions[is].get_obj();
		it = state_mObject.find("isError");
		if (it != state_mObject.end())
		{
			if(it->second.type() != json_spirit::bool_type)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpPostCompleted errorName not a JSON BOOL_TYPE") % m_equipment.id;
				setAllDataState(DEVIO_NO_OK);
				return Failed;
			}

			if(!it->second.get_bool())
				continue;
		}

		USHORT usIndex = 0;
		bool found = false;
		std::string satateId = "";
		it = state_mObject.find("stateId");
		if (it != state_mObject.end())
		{
			std::stringstream ss;
			if (it->second.type() == json_spirit::int_type)
				ss << it->second.get_int();	
			else if(it->second.type() == json_spirit::str_type)
				ss << it->second.get_str();	

			satateId = ss.str();
			for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
			{
				std::string dataAddress((PSZ)m_readWriteRequest->sObject[usDataIndex].aucAddress);
				if (_stricmp (dataAddress.c_str(),satateId.c_str()) == 0)
				{
					found = true;
					usIndex = usDataIndex;
					break;
				}
			}

			if(!found)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpPostCompleted stateId(%s) not found") 
					% m_equipment.id
					% satateId;
				setAllDataState(DEVIO_NO_OK);
				return Failed;
			}
		}

		it = state_mObject.find("errorName");
		if (it != state_mObject.end())
		{
			if(it->second.type() != json_spirit::str_type)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpPostCompleted errorName not a JSON STR_TYPE") % m_equipment.id;
				setAllDataState(DEVIO_NO_OK);
				return Failed;
			}

			std::string errorName = it->second.get_str();
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpPostCompleted errorName(%s/%s)") 
				% m_equipment.id
				% satateId
				% errorName;
			setDataState(usIndex, atlanticErrorNameToDevioStatus(errorName));
		}
	}

	return Completed;
}

Action::Result ActionReadData::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		setAllDataState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	json_spirit::mValue JsonConnectivityDiagnostic;
	try {
		json_spirit::read_string_or_throw(subAction.responseValue(), JsonConnectivityDiagnostic);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	if(JsonConnectivityDiagnostic.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpGetCompleted subAction.responseValue() not a JSON") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = JsonConnectivityDiagnostic.get_obj();
	json_spirit::mObject::const_iterator it = obj.find("errorCode");
	if (it != obj.end())
	{
		DevIO::kit::RefValue devioConnectivityDiagnosticValue( static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[0].usType), m_readWriteRequest->sObject[0].sValue);	
		USHORT usState = devioConnectivityDiagnosticValue << it->second.get_int();
		setAllDataState(usState);
	}

	return Completed;
}

bool ActionReadData::objectsTime(std::string& timestamp, DEVIO_SRV_OBJECT& object)
{
	const boost::regex itemISO("([0-9]{4})-([0-9]{2})-([0-9]{2})T([0-9]{2}):([0-9]{2}):([0-9]{2}).([0-9]{3})Z");
	boost::smatch what;
	if(timestamp.size() == 10) // UNIX timestamp.
	{
		unsigned long ultimestamp;
		if( !StringToValue<unsigned long>(timestamp.c_str(), ultimestamp))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad time, format(UNIX timestamp)") % m_equipment.id;
			setAllDataState( DEVIO_NO_OK );
			return false;
		}
			
		object.sTime.ulTimeT = ultimestamp;
		object.sTime.usMs = 0; // 0 milliseconde
	}
	else if(timestamp.size() == 13)// Timestamp in milliseconds
	{
		unsigned long long ultimestamp;
		if( !StringToValue<unsigned long long>(timestamp.c_str(), ultimestamp))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad time, format(Timestamp in milliseconds)") % m_equipment.id;
			setAllDataState( DEVIO_NO_OK );
			return false;
		}

		//1000 milliseconds in a second
		object.sTime.ulTimeT = ULONG(ultimestamp / 1000);
		object.sTime.usMs = USHORT(ultimestamp - 1000 * object.sTime.ulTimeT);
	}	
	else if(boost::regex_search(timestamp, what, itemISO)) // ISO : AAAA-mm-qqThh:mi:ss.msZ 
	{
		struct tm Tm;
		Tm.tm_year	= atoi(what[1].str().c_str()) - 1900;
		Tm.tm_mon	= atoi(what[2].str().c_str()) - 1;
		Tm.tm_mday	= atoi(what[3].str().c_str());
		Tm.tm_hour	= atoi(what[4].str().c_str());
		Tm.tm_min	= atoi(what[5].str().c_str());
		Tm.tm_sec	= atoi(what[6].str().c_str());
		Tm.tm_isdst = -1;
		object.sTime.ulTimeT = (ULONG)mktime(&Tm);
		object.sTime.usMs = (USHORT) atoi(what[7].str().c_str());
	} 
	else // Current Timestamp
	{
		DevIOTime now = DevIOTime::now();
		object.sTime = now;
	}

	return true;
}

void ActionReadData::objectsValue(std::string& value, DEVIO_SRV_OBJECT& object)
{
	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
	if(value.empty())
	{
		object.usState = DEVIO_NO_DATA;
		return;
	}

	if ((_stricmp(Interface::global().mode().c_str(), "ATLANTIC") != 0))
	{
		object.usState = devioValue << value;
		return;
	}

	// mode atlantic
	if(boost::regex_match( value, boost::regex("^[+|-]?[0-9]+(\\.[0-9]+)?([e|E][-|+]?[0-9]+)?")))
		object.usState = devioValue << value;
	else if(!_stricmp(value.c_str(), "NaN"))
		object.usState = devioValue << std::numeric_limits<double>::quiet_NaN();
	else if(!_stricmp(value.c_str(), "INF"))
		object.usState = devioValue << std::numeric_limits<double>::infinity();
	else if(!_stricmp(value.c_str(), "-INF"))
		object.usState = devioValue << std::numeric_limits<double>::infinity() * -1;
	else
	{
		int index = Interface::global().findAtlanticString(value);
		if(index == -1)
			object.usState = DEVIO_NOT_SUPPORTED;
		else
			object.usState = devioValue << index;
	}
}
}}