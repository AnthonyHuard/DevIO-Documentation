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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Interface.h"
#include "ActionReadData.h"
#include "Equipment.h"
#include "CONNIT.h"

namespace DevIO { namespace ObjeniousIE {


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

	std::string blocAddress((PSZ)m_readWriteRequest->aucBlocAddress);
	std::stringstream ssDownlink;
	boost::regex reRegModbusWrite("(?:[0-9a-fA-F]*_)?([0-9]*)/([0-9]*)");
	boost::smatch what;

	int port = -1;
	bool modbusWrite = boost::regex_match(blocAddress, what, reRegModbusWrite);
	if( boost::iequals(blocAddress, ADD_BLOC_CONFIG) || modbusWrite)
		ssDownlink << Interface::global().encoderFactory.DownlinkEncoder("", m_readWriteRequest.data(), m_equipment.getEquipmentType(), port);
	else
	{
		setAllDataState( DEVIO_NOT_SUPPORTED );
		return Completed;
	}

	std::string downlinkDataToSend = ssDownlink.str();
	if (downlinkDataToSend == "")
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): no DOWNLINK to do") % m_equipment.id;
		return Completed;
	}
	else
	{
		json_spirit::mObject Downlink;
		Downlink["cleartext"] = downlinkDataToSend;
		Downlink["confirmed"] = true;
		
		if(m_equipment.usePort())
		{
			json_spirit::mObject protocol_data;
			protocol_data["port"] = (port >= 0)? port : m_equipment.getPort();
			Downlink["protocol_data"] = protocol_data;
		}

		return startSubAction( new ActionHttpPost(m_equipment, "devices/" + m_equipment.getDeviceId() + "/downlinks", Downlink), this, &ActionReadData::subActionHttp);
	}

	setAllDataState( DEVIO_NOT_SUPPORTED );
	return Completed;
}

Action::Result ActionReadData::subActionHttp(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 202 || subAction.responseValue().type() != json_spirit::obj_type)
	{
		setAllDataState(DEVIO_ILLEGAL/*httpStatusToDevioStatus(subAction.httpStatus())*/);
		return Failed;
	}
	setAllDataState( DEVIO_OK );
	return Completed;
}
} }
