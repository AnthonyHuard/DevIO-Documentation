//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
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

namespace DevIO { namespace nexcapIE {

// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "material update";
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

	return materialUpdate();
}

Action::Result ActionWriteData::materialUpdate()
{
	// mettre a jour un article.
	// Request URL : {BASEURL}/materials/{id}
	// Request Method: PUT
	// Request header : User-Agent, signature, Accept-Language, userSticker, id, body.
	// Request body :
	/*	id	integer($int64)
		name	string
		codes	[...]
		code	{...}
		lastUpdateDate	string($date-time)
		lastActionUpdateDate	string($date-time)
		productReferenceId	integer($int64)
		locationId	integer($int64)
		assignedLocationId	integer($int64)
		useCount	integer($int32)
		availabilityDate	string($date-time)
		calibrationDate	string($date-time)
		verificationFrequency	integer($int32)
		description	string
		useDate	string($date-time)
		status	string
		picture	{...}
		specificCheckIds	[...]
		properties	[...]
		opLeavingToCalibrationId	integer($int64)
		opLeavingToMaintenanceId	integer($int64)

	properties :[{
	configuration*	{...}
	name*	string(name of the property)
	value*	string(value of the property)
	sensorId	integer($int64)(id of the sensor)}]
	*/

	std::string id = "";
	json_spirit::mObject request_body;
	json_spirit::mArray properties;
	for (USHORT cmp = 0;cmp < m_readWriteRequest->usNumberOfData;cmp++)
	{
		std::string address((PSZ)m_readWriteRequest->sObject[cmp].aucAddress);
		std::string value = "";
		DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(m_readWriteRequest->sObject[cmp].usType), m_readWriteRequest->sObject[cmp].sValue);
		USHORT status = devioValue >> value;
		if (status != DEVIO_OK)
			continue;
		
		if (address == "id")
		{
			if (value.empty())
				break;

			id = value;
		}
		
		if (value.empty())
			continue;

		//Vérifier si la donnée est de type properties
		std::string dataParameters = (PCSTR)m_readWriteRequest->sObject[cmp].aucParameters;
		bool propertie = Interface::global().parameters[Interface::ParamProperties].in((PCSTR)dataParameters.c_str()).isSet();
		if (propertie)
		{
			json_spirit::mObject propertie_object;
			propertie_object["name"] = address;
			propertie_object["value"] = value;
			properties.push_back(propertie_object);
		}
		else
			request_body[address] = value;
	}

	if (id.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): material id not found") % m_equipment.id;
		setAllDataState(DEVIO_NO_BD_REFRESH);
		return Failed;
	}
		
	if(properties.size() > 0)
		request_body["properties"] = properties;

	return startSubAction(new ActionHttpPut(m_equipment, Interface::global().baseUrl() + "/nexcap/api/v0.1/materials/" + id, request_body, Interface::global().signature()), this, &ActionWriteData::subActionHttpPutCompleted);
}

Action::Result ActionWriteData::subActionHttpPutCompleted(Result subActionResult, ActionHttp & subAction)
{
	// Responses:
	/*{ success	boolean
		error	{
			name	string
			code	integer($int32)
			message	string
			}
		message	string
		alertList	[...]}
	*/

	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : subActionHttpPutCompleted HTTP Fail") % m_equipment.id;
		return Failed;
	}

	if (subAction.httpStatus() != 200)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : subActionHttpPutCompleted HTTP Fail") % m_equipment.id;
		return Failed;
	}

	json_spirit::mValue responses;
	try
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), responses);
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : subActionHttpPostCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	if (responses.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : subActionHttpPostCompleted subAction.responseValue() not a JSON") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = responses.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : subActionHttpPostCompleted JSON Object null") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	bool success = false;
	json_spirit::mObject::const_iterator it = obj.find("success");
	if (it != obj.end() && it->second.type() == json_spirit::bool_type)
		success = it->second.get_bool();
		
	if (!success)
	{
		std::string message = "";
		it = obj.find("message");
		if (it != obj.end() && it->second.type() == json_spirit::str_type)
			message = it->second.get_str();

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : %s") 
			% m_equipment.id
			%message;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	setAllDataState(DEVIO_OK);
	return Completed;
}
}}