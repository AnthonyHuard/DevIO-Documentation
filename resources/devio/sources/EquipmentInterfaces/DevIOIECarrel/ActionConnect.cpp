//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "Interface.h"
#include "ActionConnect.h"
#include "Equipment.h"

namespace DevIO { namespace CarelIE {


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
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}
	else
	{
		std::string user,pwd,cipher;
		if( !(Interface::global().parameters[ Interface::ParamIeUser ].in((PSZ)m_connectRequest->sEquipment[0].aucParameters).getValue(user) ) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): missing USER") % m_equipment.id;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}
		if( !(Interface::global().parameters[ Interface::ParamIePwd ].in((PSZ)m_connectRequest->sEquipment[0].aucParameters).getValue(pwd) ) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): missing PWD") % m_equipment.id;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}
		Interface::global().parameters[ Interface::ParamEqCipher ].in((PSZ)m_connectRequest->sEquipment[0].aucParameters).getValue(cipher);
		m_equipment.setCipher(cipher);

		m_equipment.setV2(Interface::global().parameters[Interface::ParamEqV2].in((PSZ)m_connectRequest->sEquipment[0].aucParameters).isSet());
		
		m_equipment.setUser(user);
		m_equipment.setPwd(pwd);
		m_equipment.setConnected(true);
	}

	std::string EqAdr((PSZ)m_connectRequest->sEquipment[0].aucAddress);
	std::string callAdr((PSZ)m_connectRequest->sEquipment[0].aucEquipmentCallAddress);
	if(( callAdr == "" )||( callAdr == "null" ))
		callAdr = EqAdr;

	std::stringstream ss;
	if(m_equipment.isV2())
	{
		ss <<"<request>"
		   <<	"<login userName=\"" << m_equipment.getUser()<< "\" password=\"" << m_equipment.getPwd()<< "\" />"
		   <<	"<rq t=\"DL2\" />"
		   <<"</request>";
		return startSubAction( new ActionHttpPost(m_equipment, "https://"+ callAdr + "/PlantVisorPRO/servlet/MasterXML",ss.str() ), this, &ActionConnect::subActionHttpDevicesListOrDL2);
	}
	else
	{
		ss <<"<requests>"
		   <<	"<login userName=\"" << m_equipment.getUser()<< "\" password=\"" << m_equipment.getPwd()<< "\" />"
		   <<	"<request type=\"devicesList\" language=\"EN_en\" >"
		   <<		"<element iddevices=\"-1\"/>"
		   <<	"</request>"
		   <<"</requests>";
		return startSubAction( new ActionHttpPost(m_equipment, "https://"+ callAdr + "/PlantVisorPRO/servlet/MasterXML",ss.str() ), this, &ActionConnect::subActionHttpDevicesListOrDL2);
	}

}

Action::Result ActionConnect::subActionHttpDevicesListOrDL2(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpDevicesListOrDL2 return HTTP=%d or Failed") % m_equipment.id % subAction.httpStatus();
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		return Failed;
		
	}
	if(!subAction.responseValue().length() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttpDevicesListOrDL2 empty response") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		return Failed;
	}
	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

} }
