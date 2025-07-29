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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadData.h"
#include "Equipment.h"
#include "interface.h"
#include "ATIM.h"
#include "ENLESS.h"

namespace DevIO { namespace OrangeIE {

// class ActionReadData
ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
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

	std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);
	size_t found = blocAdr.find(ADD_RESS_SEPARATOR);
	if( found == std::string::npos )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Bloc Address") % m_equipment.id;
		setAllDataState( DEVIO_BAD_PARAMETERS );
		return Failed;

	}

	std::string deveui = blocAdr.substr(0,found);
	if( boost::iequals(blocAdr.substr(found+1), ADD_DOWNLINK) )
	{
		std::string Model;
		int port = -1;
		Interface::global().parameters[Interface::ParamBlocModel].in((PSZ)m_readWriteRequest->aucBlocParameters).getValue(Model);
		std::string downlinkDataToSend = Interface::global().EncoderFactory.DownlinkEncoder("", m_readWriteRequest.data(), Model, port);
		if(downlinkDataToSend == "")
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): not find a DOWNLINK to do for device(%s)") % m_equipment.id % deveui;
			setAllDataState( DEVIO_NO_BD_REFRESH );
			m_equipment.restartInactivityTimer();
			return Completed;
		}
		else
		{ 
			/*{"request": {
					"connector": "lora",
					"value": {
						"data": "44D2F0",
						"port": "125"
					}
				},
				"policy": {
					"expirationInSeconds": 604800,  // (optional) - Durée max de l'état PENDING (default 7 jours)
					"ackMode": "NETWORK"  // (optional) - NETWORK, APPLICATIVE or NONE (default NONE)
				}}*/
			json_spirit::mObject downlinkData;
			json_spirit::mObject value;
			value["data"] = downlinkDataToSend;
			value["port"] = (port >= 0)? port : m_equipment.getPort();
			
			json_spirit::mObject policy;
			policy["ackMode"] = "NETWORK";

			json_spirit::mObject request;
			request["connector"] = "lora";
			request["value"] = value;
			
			downlinkData["request"] = request;
			downlinkData["policy"] = policy;
			std::string deviceId = "urn:lo:nsid:lora:" + deveui;
			return startSubAction( new ActionHttpPost(m_equipment, "v1/deviceMgt/devices/" + deviceId + "/commands?validate=true", downlinkData), this, &ActionReadData::subActionHttpPostCompleted);
		}
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad Suffix Bloc Address") % m_equipment.id;
	setAllDataState( DEVIO_BAD_PARAMETERS );
	return Failed;
}
Action::Result ActionReadData::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	// 201 : The command created
	// 400 : Invalid request
	// 403 : Request forbidden
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData::subActionHttpPostCompleted for Equipment(%s) Failed")
			% m_equipment.id;
		setAllDataState(DEVIO_SYSTEM_ERROR);
		return Failed;
	}

	if(subAction.httpStatus() != 201)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData::subActionHttpPostCompleted for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		setAllDataState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	if(subAction.responseValue().type() != json_spirit::obj_type)
	{
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}
	
	json_spirit::mObject obj = subAction.responseValue().get_obj();
	std::string commandId = obj["id"].get_str(); 
	return startSubAction( new ActionHttpGet(m_equipment, "v1/deviceMgt/commands/" + commandId), this, &ActionReadData::subActionHttpGetCompleted);
}

Action::Result ActionReadData::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	// 200 : The command
	// 400 : Invalid request
	// 403 : Request forbidden
	// 404 : The command not found
	if( subActionResult == Failed )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData::subActionHttpGetCompleted for Equipment(%s) Failed")
			% m_equipment.id;
		setAllDataState(DEVIO_SYSTEM_ERROR);
		return Failed;
	}

	if(subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n ActionReadData::subActionHttpGetCompleted for Equipment(%s) return %d")
			% m_equipment.id % subAction.httpStatus();
		setAllDataState(httpStatusToDevioStatus(subAction.httpStatus()));
		return Failed;
	}

	if(subAction.responseValue().type() != json_spirit::obj_type)
	{
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = subAction.responseValue().get_obj();
	setCommandStatus(obj);

	m_equipment.restartInactivityTimer();
	return Completed;
}

void ActionReadData::setCommandStatus(json_spirit::mObject& obj)
{
	/*{"id": "",
	"targetDeviceId": "",
	"request": { "connector": "", "value": {"req": "", "arg": { "delay":}}},
	"response": { "value": { "success": }},
	"status": "",
	"deliveryStatus": "",
	"errorCode": "",
	"policy": {"expirationInSeconds": ,"ackTimeoutInSeconds": ,"ackMode": "","attempts":  },
	"history": [{"timestamp": "2017-12-06T11:38:22.481Z","status": "","deliveryStatus": "","nodeId": ""}],
	"created": "2017-12-06T11:32:25.055Z",
	"updated": "2017-12-06T11:32:25.055Z}*/

	DevIOTime now = DevIOTime::now();
	for ( unsigned short i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
	{
		m_readWriteRequest->sObject[i].sTime = now;
		std::string DataAdr((PSZ)m_readWriteRequest->sObject[i].aucAddress);
		size_t found = DataAdr.find(ADD_RESS_SEPARATOR);
		if(found == std::string::npos)
		{
			m_readWriteRequest->sObject[i].usState = DEVIO_BAD_CONFIG;
			continue;
		}

		std::string key = DataAdr.substr(found+1);
		if(key == ADD_DOWNLINK_INFOCODE)
		{	
			json_spirit::mObject::iterator it = obj.find("status");
			if (it == obj.end() || it->second.type() != json_spirit::str_type)
			{
				m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
				break;
			}
	
			std::string infoCode = it->second.get_str(); 
			USHORT usInfoCode = 0;
			if(infoCode == "PROCESSING" || infoCode == "PROCESSED") // Final Success Status - Processing (Sent) - Processed (Delivered)
				usInfoCode = 1;
			else if(infoCode == "ERROR" || infoCode == "CANCELED" || infoCode == "EXPIRED") // Final Error Status
				usInfoCode = 0;

			m_readWriteRequest->sObject[i].usState = DEVIO_OK;
			m_readWriteRequest->sObject[i].sValue.us  = usInfoCode;	
			break;
		}
	}
}
}}