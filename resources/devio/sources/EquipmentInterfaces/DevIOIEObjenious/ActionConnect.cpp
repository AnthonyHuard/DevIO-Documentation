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

#include "stdafx.h"
#include "ActionConnect.h"
#include "Equipment.h"

namespace DevIO { namespace ObjeniousIE {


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
	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);

	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}
	else
	{
		if (m_equipment.getDevui().length()) // utilisation du devui dans l'adresse et non pas deviceid 
		{
			return startSubAction(new ActionHttpGet(m_equipment, "devices?deveui=" + m_equipment.getDevui()), this, &ActionConnect::subActionHttpGetCompleted);
		}
		else // addresse = deviceid
		{
			return startSubAction(new ActionHttpGet(m_equipment, "devices?id=" + m_equipment.id.equipmentAddress), this, &ActionConnect::subActionHttpGetCompleted);
		}	
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionConnect::subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 200 || subAction.responseValue().type() != json_spirit::array_type)
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	bool result = false;
	std::string deviceId;
	json_spirit::mArray objArray = subAction.responseValue().get_array();

	if (objArray.size() == 0)
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	json_spirit::mObject obj = objArray[0].get_obj();
	json_spirit::mObject::const_iterator itId = obj.find("id");

	if (itId != obj.end())
	{
		std::ostringstream oss;
		oss << itId->second.get_int64();
		deviceId = oss.str();
	}

	if (m_equipment.getDevui().length() )
	{
		json_spirit::mObject::const_iterator it = obj.find("properties");
		
		if (it != obj.end() && it->second.type() == json_spirit::obj_type)
		{
			json_spirit::mObject::const_iterator it2 = it->second.get_obj().find("deveui");

			if (it2 != it->second.get_obj().end())
			{
				if (it2->second.get_value<std::string>() == m_equipment.getDevui())
				{
					result = true;
				}
			}
		}
	}
	else if(deviceId == m_equipment.id.equipmentAddress)
	{
		result = true;
	}
		
	if (result && deviceId.length())
	{
		m_equipment.setDeviceId(deviceId);
		m_equipment.setConnected(true);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Failed;

}

} }
