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
//----------------------------------------------------------------------------|

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionWriteData.h"
#include "interface.h"

namespace DevIO { namespace GeneriqueIE {

// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	if ((_stricmp (Interface::global().mode().c_str(),"ATLANTIC") == 0)) // mode atlantic
		return "Write States";
	else
		return "write data";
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

	if ((_stricmp (Interface::global().mode().c_str(),"ATLANTIC") == 0) &&
		!m_equipment.isCnxIn()) // mode atlantic
	{
		return atlanticWriteData();
	}
	else // mode générique
	{
		Interface::ideviceService it = Interface::global().m_deviceServiceMap.find((PSZ) m_readWriteRequest->aucEquipmentAddress);
		if(it != Interface::global().m_deviceServiceMap.end())
		{
			std::string url = it->second.url;
			std::string httpMethod = it->second.httpMethod;
			std::string contentType = it->second.contentType;
			std::string bodytemplate = it->second.bodytemplate;
			for(USHORT i=0;i < m_readWriteRequest->usNumberOfData;i++)
			{
				std::string addr((PSZ) m_readWriteRequest->sObject[i].aucAddress);
				if(httpMethod =="POST")
				{
					replace(bodytemplate, "{sensor}", addr);
					replace(bodytemplate, "{value}", convertValueToWrite(m_readWriteRequest->sObject[i]));
					return startSubAction( new ActionHttpPost(m_equipment,url,bodytemplate,contentType), this, &ActionWriteData::subActionHttpGetPostCompleted);
				}
				else if(httpMethod =="GET")
				{
					replace(url, "{sensor}", addr);
					replace(url, "{value}", convertValueToWrite(m_readWriteRequest->sObject[i]));
					return startSubAction(new ActionHttpGet(m_equipment, url,contentType), this, &ActionWriteData::subActionHttpGetPostCompleted);
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionWriteData Equipment(%s): Bad httpMethod %s") % m_equipment.id %httpMethod;
					setAllDataState(DEVIO_BAD_PARAMETERS);
					return Failed;
				}
			}
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nActionWriteData Equipment(%s): callback not found ") % m_equipment.id;
			if(m_equipment.getDefaultCallAdd() != "")
			{
				for(USHORT i=0;i < m_readWriteRequest->usNumberOfData;i++)
				{
					std::string url = "http://" + m_equipment.getDefaultCallAdd() + "/MONITORING?" + std::string((PSZ) m_readWriteRequest->sObject[i].aucAddress) + '=' + convertValueToWrite(m_readWriteRequest->sObject[i]);
					return startSubAction(new ActionHttpGet(m_equipment, url,"application/json"), this, &ActionWriteData::subActionHttpGetPostCompleted);
				}
			}
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nActionWriteData Equipment(%s): DefaultCallAdd not found ") % m_equipment.id;
			setAllDataState(DEVIO_NO_BD_REFRESH);
			return Failed;
		}
	}

	setAllDataState( DEVIO_NO_BD_REFRESH );
	return Completed;
}

Action::Result ActionWriteData::atlanticWriteData()
{
	/*{
		"writeDevices": [
			{
				"deviceId":1,
				"states": [
					{
						"stateId":58774,
						"value":"19.5"
					}
				]
			}
		],
		"callBackUrl":"http://testCallback.com"}*/

	json_spirit::mArray states;
	json_spirit::mObject value_Obj;
	std::string stateId((PSZ) m_readWriteRequest->sObject[0].aucAddress);

	//Vérifier si la donnée est de type string(Utilisation de AtlanticString.ini).
	std::string dataParameters = (PCSTR)m_readWriteRequest->sObject[0].aucParameters;
	bool sdata = Interface::global().parameters[Interface::ParamStringData].in((PCSTR)dataParameters.c_str()).isSet();
	if(!sdata)
		value_Obj["value"] = convertValueToWrite(m_readWriteRequest->sObject[0]);
	else
	{
		int index =  m_readWriteRequest->sObject[0].sValue.i;
		std::string atlanticString = Interface::global().findAtlanticStringByIndex(index);
		if(atlanticString.empty())
		{
			setAllDataState(DEVIO_NOT_SUPPORTED);
			return Failed;
		}
		else
			value_Obj["value"] = atlanticString;
	}

	value_Obj["stateId"] = stateId;
	states.push_back(value_Obj);
	
	json_spirit::mObject writeDevices_Obj;
	writeDevices_Obj["deviceId"] = m_equipment.id.equipmentAddress;
	writeDevices_Obj["states"] = states;

	json_spirit::mArray writeDevices;
	writeDevices.push_back(writeDevices_Obj);

	json_spirit::mObject callBack_Obj;
	callBack_Obj["writeDevices"] = writeDevices;
	callBack_Obj["callBackUrl"] = Interface::global().listenUrl() + "/DevIO/api/v1/devices/pushdata";
	std::string contentType = "application/json";
	try 
	{
		std::string uniqueId((PSZ)m_readWriteRequest->sHeader.sPassport.sId.aucName);
		std::string body = json_spirit::write_string( (const json_spirit::mValue &) callBack_Obj );
		return startSubAction( new ActionHttpPost(m_equipment,Interface::global().baseUrl() + "gam/wcfservice/remoteservicerest/exec/writeStates", body, contentType, 
												false, m_equipment.getToken(), uniqueId), this, &ActionWriteData::subActionHttpPostCompleted);
    } 
	catch(const std::exception&) 
	{
    }
	
	setAllDataState( DEVIO_NO_BD_REFRESH );
	return Failed;
}

Action::Result ActionWriteData::subActionHttpGetPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		setAllDataState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}
	setAllDataState( DEVIO_OK);
	return Completed;
}

Action::Result ActionWriteData::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpPostCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	if(JsondeviceExecutions.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpPostCompleted subAction.responseValue() not a JSON") % m_equipment.id;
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
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpPostCompleted deviceExecutions not a JSON ARRAY_TYPE") % m_equipment.id;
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

			if (_stricmp (ss.str().c_str(),m_equipment.id.equipmentAddress.c_str()) != 0)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpPostCompleted %s(%s) not found") 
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
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpPostCompleted stateExecutions not a JSON ARRAY_TYPE") % m_equipment.id;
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
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpPostCompleted errorName not a JSON BOOL_TYPE") % m_equipment.id;
				setAllDataState(DEVIO_NO_OK);
				return Failed;
			}

			if(!it->second.get_bool())
				continue;
		}

		it = state_mObject.find("stateId");
		if (it != state_mObject.end())
		{
			std::stringstream ss;
			if (it->second.type() == json_spirit::int_type)
				ss << it->second.get_int();	
			else if(it->second.type() == json_spirit::str_type)
				ss << it->second.get_str();	

			std::string stateId((PSZ) m_readWriteRequest->sObject[0].aucAddress);
			if (_stricmp (stateId.c_str(),ss.str().c_str()) != 0)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpPostCompleted stateId(%s) not found") 
					% m_equipment.id
					% ss.str();
				setAllDataState(DEVIO_NO_OK);
				return Failed;
			}
		}

		it = state_mObject.find("errorName");
		if (it != state_mObject.end())
		{
			if(it->second.type() != json_spirit::str_type)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpPostCompleted errorName not a JSON STR_TYPE") % m_equipment.id;
				setAllDataState(DEVIO_NO_OK);
				return Failed;
			}

			std::string errorName = it->second.get_str();
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpPostCompleted errorName(%s)") 
				% m_equipment.id
				% errorName;
			setAllDataState(atlanticErrorNameToDevioStatus(errorName));
			return Failed;
		}
	}

	setAllDataState( DEVIO_OK);
	return Completed;
}
std::string ActionWriteData::convertValueToWrite(DEVIO_SRV_OBJECT sObject)
{
	std::stringstream ss;
	switch(sObject.usType)
	{
		case DEVIO_DATA_BOOL:
			ss << sObject.sValue.b ? "1":"0";
			break;
		case DEVIO_DATA_BYTE:
			ss << sObject.sValue.by;	
			break;
		case DEVIO_DATA_UCHAR:
			ss << sObject.sValue.uc;
			break;
		case DEVIO_DATA_CHAR:
			ss << sObject.sValue.c;
			break;
		case DEVIO_DATA_USHORT:
			ss << sObject.sValue.us;
			break;
		case DEVIO_DATA_SHORT: 
			ss << sObject.sValue.s;
			break;
		case DEVIO_DATA_UINT:
			ss << sObject.sValue.ui;
			break;
		case DEVIO_DATA_INT:
			ss << sObject.sValue.i;
			break;
		case DEVIO_DATA_ULONG:
			ss << sObject.sValue.ul;
			break;
		case DEVIO_DATA_LONG:	
			ss << sObject.sValue.l;
			break;
		case DEVIO_DATA_DOUBLE:	
			ss << sObject.sValue.d;
			break;
		case DEVIO_DATA_FLOAT:
			ss << sObject.sValue.f;
			break;
		case DEVIO_DATA_STRING: // String
			{
				std::auto_ptr<char> buffer(new char[sObject.sValue.sBuffer.usLengthMax]);
				size_t s = wcstombs(buffer.get(), reinterpret_cast<const wchar_t *>(sObject.sValue.sBuffer.pvData), sObject.sValue.sBuffer.usLength);
				if (s != (size_t)-1)
				{
					buffer.get()[s] = '\0';
					ss << std::string(buffer.get());
				}
			}
			break;
		case DEVIO_DATA_ARRAY:
			break;
		default:
			break;
	}
	return ss.str();
}
}}