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

#include "stdafx.h"
#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace LoRaWANIE {

// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::start()
{
	m_equipment.setEquipmentHandle( m_connectRequest->sEquipment[0].hHandle );
	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}

	//if(m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX && Interface::global().type() == "WMC")
	//{ 
	//	m_equipment.setConnected(true);

	//	return startSubAction( new ActionHttpGet(m_equipment, "/gms/application/endDevices/" + m_equipment.id.equipmentAddress), this, &ActionConnect::subActionGetEndDeviceCompleted);	
	//}

	m_equipment.setConnected(true);
	m_equipment.setKnownByDevio(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionConnect::subActionGetEndDeviceCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionGetEndDeviceCompleted HTTP Fail") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if (subAction.httpStatus() != 200)
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = httpStatusToDevioStatus(subAction.httpStatus());
		return Failed;
	}

	if (subAction.responseValue().type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionGetEndDeviceCompleted subAction.responseValue() not a JSON") % m_equipment.id;
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

} }