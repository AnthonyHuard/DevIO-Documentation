//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4996 4005)
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "Interface.h"
#include "ActionReadWriteData.h"


namespace DevIO { namespace AMDPIE {

const ActionData::MethodList ActionData::methodList = 
	boost::assign::list_of<AMDPMethod>(0, false," Retrieve tool basic infos ", "AME.Tool.Info.Get", "")
	(1, false, "Retrieve tool model infos ", "AME.Tool.Model.Get", "")
	(2, false, "Set leds on ", "", "AME.Led.Set")
	(3, false, "Disable the tool ", "", "AME.Tool.Disable")
	(4, false, "Select the num program and enable the tool ", "", "AME.Tool.Enable")
	(5, false, "Clear all saved results ", "", "AME.Result.Clear")
	(6, false, "Reset the user cycle ", "", "AME.Cycle.User.Reset")
	(7, false, "Reset user calibration to factory calibration ","", "AME.Calibration.User.Reset")
	(8, false, "Emit a short bip  ", "", "AME.Bip")
	(9, true, "Get saved result ", "", "AME.Result.Get")
	(10, true, "Get program parameters ", "AME.Program.Get", "AME.Program.Set")
	(11, false, "Get user calibration ", "AME.Calibration.User.Get", "AME.Calibration.User.Set")
	(12, false, "Get factory calibration ", "AME.Calibration.Factory.Get", "AME.Calibration.Factory.Set")
	(13, false, "receive general setup config from the tool ", "AME.Tool.Config.Get", "AME.Tool.Config.Set")
	(14, true, "step configuration from a specified program number ", "AME.Step.Get", "AME.Step.Set")
	(15, false, "command to send when an accessory is installed on tool ", "", "AME.Accessory.Add")	
	(16, false, " command to send when an accessory is removed ", "", "AME.Accessory.Remove")
	(17, true, " data from specific address ", "AME.Page.Read", "")
	(18, false, " get alarms ", "AME.Alarm.Get", "AME.Alarm.Set")
;

const ActionData::RecordList ActionData::toolInfoRecord =
	boost::assign::list_of<AMDPRecord>(0,  DEVIO_DATA_INT, "tool_id")
	(1, DEVIO_DATA_FLOAT, "max_torque")
	(2, DEVIO_DATA_INT, "motor_speed")
	(3, DEVIO_DATA_INT, "life_cycle")
	(4, DEVIO_DATA_INT, "user_cycle")
	(5, DEVIO_DATA_INT, "nb_results")
;

const ActionData::RecordList ActionData::toolModelRecord =
	boost::assign::list_of<AMDPRecord>(0,  DEVIO_DATA_STRING, "serial")
	(1, DEVIO_DATA_STRING, "model")
	(2, DEVIO_DATA_STRING, "transducer_serial")
	(3, DEVIO_DATA_STRING, "motor_serial")
;

const ActionData::RecordList ActionData::resultRecord =
	boost::assign::list_of<AMDPRecord>(0,  DEVIO_DATA_INT, "tool_id")
	(1, DEVIO_DATA_INT, "life_cycle")
	(2, DEVIO_DATA_INT, "user_cycle")
	(3, DEVIO_DATA_INT, "current_gang_count")
	(4, DEVIO_DATA_INT, "total_gang_count")
	(5, DEVIO_DATA_INT, "prog_num")
	(6, DEVIO_DATA_INT, "step_num")
	(7, DEVIO_DATA_FLOAT, "peak_torque")
	(8, DEVIO_DATA_INT, "peak_angle")
	(9, DEVIO_DATA_FLOAT, "peak_current")
	(10,DEVIO_DATA_FLOAT, "target")
	(11,DEVIO_DATA_FLOAT, "hi_torque")
	(12,DEVIO_DATA_FLOAT, "lo_torque")
	(13,DEVIO_DATA_INT, "hi_angle")
	(14,DEVIO_DATA_INT, "lo_angle")
	(15,DEVIO_DATA_BYTE, "step_type")
	(16,DEVIO_DATA_BYTE, "torque_unit")
	(17,DEVIO_DATA_ARRAY,"error_status")
	(18,DEVIO_DATA_INT,"result_num")
	(19,DEVIO_DATA_STRING,"date")
;

const ActionData::RecordList ActionData::configRecord =
	boost::assign::list_of<AMDPRecord>(0,  DEVIO_DATA_INT, "tool_id")
	(1, DEVIO_DATA_INT, "sleep_timeout")
	(2, DEVIO_DATA_BOOL, "headlight")
	(3, DEVIO_DATA_INT, "headlight_timeout")
	(4, DEVIO_DATA_BYTE, "config_mode")
	(5, DEVIO_DATA_BOOL, "interlock")
	(6, DEVIO_DATA_BOOL, "keypad_lockout")
	(7, DEVIO_DATA_BOOL, "result_buffering")
	(8, DEVIO_DATA_BOOL, "result_retry")
	(9, DEVIO_DATA_INT, "max_results")
	(10,DEVIO_DATA_BOOL, "invert_led")
	(11,DEVIO_DATA_BOOL, "wireless_retry")
	(12,DEVIO_DATA_BOOL, "smart_socket")
;

const ActionData::RecordList ActionData::programRecord =
	boost::assign::list_of<AMDPRecord>(0,  DEVIO_DATA_INT, "num")
	(1, DEVIO_DATA_INT, "gang_count")
	(2, DEVIO_DATA_BYTE, "torque_unit")
	(3, DEVIO_DATA_INT, "ST_num")
	(4, DEVIO_DATA_BYTE, "ST_direction")
	(5, DEVIO_DATA_BYTE, "ST_type")
	(6, DEVIO_DATA_INT, "ST_timeout")
	(7, DEVIO_DATA_BYTE, "ST_join_type")
	(8, DEVIO_DATA_INT, "ST_target")
	(9, DEVIO_DATA_FLOAT, "ST_hi_torque")
	(10,DEVIO_DATA_FLOAT, "ST_lo_torque")
	(11,DEVIO_DATA_INT, "ST_hi_angle")
	(12,DEVIO_DATA_INT, "ST_lo_angle")
	(13,DEVIO_DATA_INT, "ST_shiftdown_speed")
	(14,DEVIO_DATA_INT, "ST_free_speed")
	(15,DEVIO_DATA_FLOAT, "ST_acceleration")
	(16,DEVIO_DATA_INT, "ST_counting_angle_threshold_torque")
	(17,DEVIO_DATA_INT, "ST_shiftdown_threshold_torque")
	(18,DEVIO_DATA_INT, "RS_num")
	(19,DEVIO_DATA_BYTE, "RS_direction")
	(20,DEVIO_DATA_BYTE, "RS_type")
	(21,DEVIO_DATA_INT, "RS_timeout")
	(22,DEVIO_DATA_BYTE, "RS_join_type")
	(23,DEVIO_DATA_INT, "RS_target")
	(24,DEVIO_DATA_FLOAT, "RS_hi_torque")
	(25,DEVIO_DATA_FLOAT, "RS_lo_torque")
	(26,DEVIO_DATA_INT, "RS_hi_angle")
	(27,DEVIO_DATA_INT, "RS_lo_angle")
	(28,DEVIO_DATA_INT, "RS_shiftdown_speed")
	(29,DEVIO_DATA_INT, "RS_free_speed")
	(30,DEVIO_DATA_FLOAT, "RS_acceleration")
	(31,DEVIO_DATA_INT, "RS_counting_angle_threshold_torque")
	(32,DEVIO_DATA_INT, "RS_shiftdown_threshold_torque")
;

const ActionData::RecordList ActionData::calibrationRecord =
	boost::assign::list_of<AMDPRecord>(0,  DEVIO_DATA_STRING,"date")
	(1, DEVIO_DATA_FLOAT, "torque")
	(2, DEVIO_DATA_FLOAT, "angle")
;

const ActionData::RecordList ActionData::alarmRecord =
	boost::assign::list_of<AMDPRecord>(0,  DEVIO_DATA_BOOL,"enabled")
	(1, DEVIO_DATA_INT, "mode")
;

const ActionData::RecordList ActionData::stepRecord =
	boost::assign::list_of<AMDPRecord>(0,  DEVIO_DATA_INT,"num")
	(1, DEVIO_DATA_BYTE,"direction")
	(2, DEVIO_DATA_BYTE, "type")
	(3, DEVIO_DATA_INT, "timeout")
	(4, DEVIO_DATA_BYTE, "join_type")
	(5, DEVIO_DATA_INT, "target")
	(6, DEVIO_DATA_INT, "hi_torque")
	(7, DEVIO_DATA_INT, "lo_torque")
	(8, DEVIO_DATA_INT, "hi_angle")
	(9, DEVIO_DATA_INT, "lo_angle")
	(10, DEVIO_DATA_INT, "shiftdown_speed")
	(11,DEVIO_DATA_INT, "free_speed")
	(12,DEVIO_DATA_INT, "acceleration")
	(13,DEVIO_DATA_INT, "counting_angle_threshold_torque")
	(14,DEVIO_DATA_INT, "shiftdown_threshold_torque")
;

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionData( equipment )
	, m_readWriteRequest( readWriteRequest )
	, m_nbRetry(0)
{
	MethodList& mthList = const_cast<MethodList&>(methodList);
	mthList[0].amdpRecord = &toolInfoRecord;
	mthList[1].amdpRecord = &toolModelRecord;
	mthList[9].amdpRecord = &resultRecord;
	mthList[10].amdpRecord = &programRecord;
	mthList[11].amdpRecord = &calibrationRecord;
	mthList[12].amdpRecord = &calibrationRecord;
	mthList[13].amdpRecord = &configRecord;
	mthList[14].amdpRecord = &stepRecord;
	mthList[18].amdpRecord = &alarmRecord;
}

void ActionReadWriteData::clean()
{
	Action::clean();
	setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if(m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_TEMPORIZE)
		{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
		}
	}
}
ActionData::ActionData(Equipment & equipment)
	: Action( equipment )
{
	
}

USHORT ActionData::decodeRpcJSON(json_spirit::mObject& obj,json_spirit::mObject& result,bool& isError)
{
	try
	{
		json_spirit::mObject::iterator it = obj.find("error");
		if (it != obj.end())
		{
			isError = true;
			return DEVIO_NO_OK;
		}

		it = obj.find("result");
		if (it != obj.end())
		{
			switch(it->second.type()) 
			{
				case json_spirit::str_type:
					DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n DecodeRpcJSON : result -> %s") %it->second.get_str();
					break;
				case json_spirit::int_type:
					DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n DecodeRpcJSON : result -> %d") %it->second.get_int();
					break;
				case json_spirit::obj_type:
					{
						result = it->second.get_obj();
						DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n DecodeRpcJSON : result -> %s") 
							%json_spirit::write_string( (const json_spirit::mValue &) result );
					}
					break;
				case json_spirit::null_type:
					DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n DecodeRpcJSON : result -> null");
					break;
				default:
					break;
			}
		}
	}
	catch(...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n DecodeRpcJSON : Json data error");
		return DEVIO_NO_OK;
	}

	return DEVIO_OK;
}
void ActionData::getError(json_spirit::mObject& obj)
{
	try
	{
		int code = 0;
		std::string message = "";
		json_spirit::mObject::iterator it = obj.find("error");
		if (it != obj.end())
		{
			json_spirit::mObject::iterator it1 = it->second.get_obj().find("code");
			if (it1 != it->second.get_obj().end())
				code = it1->second.get_int();

			it1 = it->second.get_obj().find("message");
			if (it1 != it->second.get_obj().end())
				message = it1->second.get_str();

			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n error -> %s(%d)")
					% message
					% code;
		}
	}
	catch(...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n getError : Json data error");
		return ;
	}

	return ;
}
USHORT ActionData::parseAddressOneBloc(std::string & s_jsonrpc, size_t amdpNo, USHORT num, USHORT stepnum)
{
	json_spirit::mObject jsonParamName; //by-name: params MUST be an Object
	json_spirit::mArray	 jsonParamPosition; //by-position: params MUST be an Array
	json_spirit::mObject jsonrpc;
	jsonrpc["jsonrpc"] = "2.0";

	if (amdpNo < 0 || amdpNo > methodList.size())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Address(#%d) not supported") 
			% m_equipment.id
			% amdpNo;
		return DEVIO_BAD_CONFIG;
	}

	std::string rpcMethod = "";
	rpcMethod = methodList[amdpNo].rpcGetMethod;

	jsonrpc["method"] = rpcMethod;
	jsonrpc["src"] =  m_equipment.id.equipmentAddress + "/" + rpcMethod;

	std::ostringstream ss;
	ss << amdpNo;
	switch(amdpNo)
	{
		case 10: // Program
			{
				ss << "_N" << num;
				jsonParamName["num"] = (int)num; 
				jsonrpc["args"] = jsonParamName;
			}
			break;
		case 14: // Step
			{
				ss << "_N" << num << "_S" << stepnum;
				jsonParamName["prog_num"] = (int)num;
				jsonParamName["step_num"] = (int)stepnum;
				jsonrpc["args"] = jsonParamName;
			}
			break;
		default:
			jsonrpc["args"] = jsonParamPosition;
			break;
	}

	

	jsonrpc["id"] =  generateID(ss.str());
	s_jsonrpc = json_spirit::write_string( (const json_spirit::mValue &) jsonrpc );
	return DEVIO_OK;

}
USHORT ActionData::parseAddressOneData(DEVIO_SRV_OBJECT & object, std::string & s_jsonrpc, size_t amdpNo,USHORT num, USHORT stepnum)
{
	json_spirit::mObject jsonParamName; //by-name: params MUST be an Object
	json_spirit::mArray	 jsonParamPosition; //by-position: params MUST be an Array
	json_spirit::mObject jsonrpc;

	if (amdpNo < 0 || amdpNo > methodList.size())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Address(#%d) not supported") 
			% m_equipment.id
			% amdpNo;
		return DEVIO_BAD_CONFIG;
	}

	std::string rpcMethod = "";
	rpcMethod = methodList[amdpNo].rpcSetMethod;
	
	switch(amdpNo)
	{
		case 2: // Set leds on
			{	
				std::vector<byte> ledColor;
				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
				USHORT status = devioValue >> ledColor;
				if (status != DEVIO_OK)
					return status;
			
				for(USHORT by =0; by< ledColor.size();by++)
				{
					switch(ledColor[by])
					{ 
						case 1:
							jsonParamPosition.push_back("RED");
							break;
						case 2:
							jsonParamPosition.push_back("GREEN");
							break;
						case 3:
							jsonParamPosition.push_back("BLUE");
							break;
						case 4:
							jsonParamPosition.push_back("ORANGE");
							break;
						default:
							break;
					}
				}
			
				jsonrpc["args"] = jsonParamPosition;
			}
			break;
		case 10: // program 
		case 11: // user calibration
		case 12: // factory calibration
		case 13: // tool config
		case 14: // step
			{
				rpcJsonMap jsonMap;
				m_equipment.getRpcJsonMap(jsonMap);
				irpcJsonMap it = jsonMap.find(amdpNo);
				if (it != jsonMap.end())
				{
					if( amdpNo == 10)
					{
						json_spirit::mObject jsonprog;
						jsonprog["num"] = num;
						jsonprog["program"] = it->second;
						jsonrpc["args"] = jsonprog;
					}
					else if( amdpNo == 14)
					{
						json_spirit::mObject jsonprog;
						jsonprog["prog_num"] = num;
						jsonprog["step_num"] = stepnum;
						jsonprog["step"] = it->second;
						jsonrpc["args"] = jsonprog;
					}
					else
						jsonrpc["args"] = it->second;
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Empty parameters") % m_equipment.id;
					return DEVIO_NO_DATA;
				}
			}
			break;
		default:
			{
				if(object.usType == DEVIO_DATA_BOOL)
				{
					jsonrpc["args"] = jsonParamPosition;
					object.sValue.b = FALSE;
				}
				else if(object.usType == DEVIO_DATA_INT)
				{
					if(amdpNo == 9)
						num = object.sValue.i;
					jsonParamName["num"] = object.sValue.i;
					jsonrpc["args"] = jsonParamName;
				}
				else if(object.usType == DEVIO_DATA_BYTE)
				{
					jsonParamName["num"] = object.sValue.by;
					jsonrpc["args"] = jsonParamName;
				}
				else
					return DEVIO_BAD_CONFIG;
			}
			break;
	}
	
	std::ostringstream ss;
	ss << amdpNo;

	if(amdpNo == 9 || amdpNo == 10 )
		ss << "_N" << num;
	else if(amdpNo == 14)
		ss << "_N" << num << "_S" << stepnum;


	jsonrpc["id"] =  generateID(ss.str());
	jsonrpc["jsonrpc"] = "2.0";
	jsonrpc["method"] = rpcMethod;
	jsonrpc["src"] =  m_equipment.id.equipmentAddress + "/" + rpcMethod;
	s_jsonrpc = json_spirit::write_string( (const json_spirit::mValue &) jsonrpc );

	return DEVIO_OK;
}
USHORT ActionData::setRPCArgs(DEVIO_SRV_OBJECT & object, size_t amdpNo)
{
	rpcJsonMap jsonMap;
	m_equipment.getRpcJsonMap(jsonMap);

	std::string address = std::string((PSZ)object.aucAddress);
	std::string obj_name = "";
	if(strstr(address.c_str(),"ST_") && amdpNo == 10) //program
	{
		address = address.erase(0,strlen("ST_"));
		obj_name = "steps";
	}
	else if(strstr(address.c_str(),"RS_"))
	{
		address = address.erase(0,strlen("RS_"));
		obj_name = "reverse_step";
	}

	setRpcJsonMap(amdpNo, address , object, jsonMap, obj_name);
	m_equipment.setRpcJsonMap(jsonMap);
	return DEVIO_OK;
}
void ActionData::setRpcJsonMap(size_t amdpNo, const std::string& jsonParam,DEVIO_SRV_OBJECT & object,rpcJsonMap & jsonMap, const std::string& obj_name)
{
	json_spirit::mObject jsonParamName;
	if(!obj_name.empty())
	{
		json_spirit::mObject obj;
		irpcJsonMap it = jsonMap.find(amdpNo);
		if (it != jsonMap.end())
		{
			json_spirit::mObject::iterator it1 = it->second.find(obj_name);
			if (it1 != it->second.end())
			{
				if( it1->second.type() == json_spirit::obj_type)
					getjsonParamName(object, it1->second.get_obj(), jsonParam);
				else if( it1->second.type() ==json_spirit::array_type)
				{
					json_spirit::mArray& js_array = it1->second.get_array();
					if(!js_array.empty())
						getjsonParamName(object, js_array[0].get_obj(), jsonParam);
				}
				jsonParamName = it->second;
			}
			else
			{
				getjsonParamName(object, obj, jsonParam);
				if(obj_name == "steps")
				{
					json_spirit::mArray js_array;
					js_array.push_back(obj);
					it->second[obj_name] = js_array;
				}
				else
					it->second[obj_name] = obj;
				jsonParamName = it->second;
			}
		}
		else
		{
			getjsonParamName(object, obj, jsonParam);
			if(obj_name == "steps")
			{
				json_spirit::mArray js_array;
				js_array.push_back(obj);
				jsonParamName[obj_name] = js_array;
			}
			else
				jsonParamName[obj_name] = obj;
			
			jsonMap.insert(rpcJsonMap_Pair(amdpNo, jsonParamName));
		}
	}
	else
	{
		irpcJsonMap it = jsonMap.find(amdpNo);
		if (it != jsonMap.end())
		{
			getjsonParamName(object, it->second, jsonParam);
			jsonParamName = it->second;
		}
		else
		{
			getjsonParamName(object, jsonParamName, jsonParam);
			jsonMap.insert(rpcJsonMap_Pair(amdpNo, jsonParamName));
		}
	}

	std::string s_jsonParamName = json_spirit::write_string( (const json_spirit::mValue &) jsonParamName );
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Saved parameters: %s ") % m_equipment.id % s_jsonParamName;
}
void ActionData::getjsonParamName(DEVIO_SRV_OBJECT & object, json_spirit::mObject& jsonParamName,const std::string& jsonParam)
{
	switch(object.usType)
	{
		case DEVIO_DATA_BYTE:
			m_equipment.amdpBytetoString(jsonParamName, jsonParam, object.sValue.by);
			break;
		case DEVIO_DATA_INT:
			jsonParamName[jsonParam] = object.sValue.i;
			break;
		case DEVIO_DATA_USHORT:
			jsonParamName[jsonParam] = object.sValue.us;
			break;
		case DEVIO_DATA_FLOAT:
			jsonParamName[jsonParam]= object.sValue.f;
			break;
		case DEVIO_DATA_BOOL:
			jsonParamName[jsonParam]= object.sValue.b ? true:false; // amdp boolean true or false
			break;
		case DEVIO_DATA_STRING:
			{
				if(jsonParam == "date")
					jsonParamName[jsonParam] = getdateTime();
				else
				{
					std::ostringstream  oss;
					PUSHORT pusString = (PUSHORT)object.sValue.sBuffer.pvData;
					for (USHORT usCmp = 0; usCmp < object.sValue.sBuffer.usLength / 2; usCmp++)
					{
						oss << (CHAR)pusString[usCmp];
					}
					jsonParamName[jsonParam] = oss.str();
				}
			}
			break;
		default:
			object.usState = DEVIO_NOT_SUPPORTED;
			break;
	}
}
std::string ActionData::getdateTime()
{
	//"Date format": "%Y-%m-%d %H:%M:%S"(YYYY-MM-DD HH:MM:SS)
	time_t temps;
	struct tm datetime;
	char  date_string[32];
	time(&temps);
	datetime = *localtime(&temps);
	strftime(date_string, 32, "%Y-%m-%d %H:%M:%S", &datetime);
	return date_string;
}
std::string ActionData::generateID(const std::string& s_amdpNo)
{
	unsigned long id = 0;
	std::ostringstream ss;
	ss << "_" << id;
	std::string s_id = s_amdpNo + ss.str();
    while (m_equipment.isIDUsed(s_id))
	{
        ++id;
		std::ostringstream ss;
		ss << "_" << id;
		s_id = s_amdpNo + ss.str();
	}

	 m_equipment.addRequestID(s_id);
     return s_id;
}
Action::Result ActionData::processEvent(const EventTimerEquipment & evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : action time out") % m_equipment.id;
	m_failureReason = DEVIO_TIMEOUT_RESPONSE;
	return Failed;
}
} }