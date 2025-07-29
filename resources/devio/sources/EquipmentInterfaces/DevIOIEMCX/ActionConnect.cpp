//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "Interface.h"
#include "ActionConnect.h"
#include "Equipment.h"

namespace DevIO { namespace MCXIE {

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

extern unsigned int GetModbusMCXAddrInInt(std::string addr);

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
		std::string user,pwd;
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
		m_equipment.setHttpS(Interface::global().parameters[Interface::ParamEqHttps].in((PSZ)m_connectRequest->sEquipment[0].aucParameters).isSet());
		
		m_equipment.setUser(user);
		m_equipment.setPwd(pwd);
		m_equipment.setConnected(true);
	}
	std::string EqAdr((PSZ)m_connectRequest->sEquipment[0].aucAddress);
	std::string callAdr((PSZ)m_connectRequest->sEquipment[0].aucEquipmentCallAddress);
	if(( callAdr == "" )||( callAdr == "null" ))
		callAdr = EqAdr;

	std::stringstream ss;
	ss << "rq=0x400";
	unsigned int countAddr=0;
	
	ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << GetModbusMCXAddrInInt("3001");
		
	std::string prefix =  m_equipment.isHttpS() ? "https://":"http://";
	return startSubAction( new ActionHttpPost(m_equipment, prefix + callAdr + "/cgi-bin/req.cgi",m_equipment.getUser(),m_equipment.getPwd(),ss.str() ), this, &ActionConnect::subActionHttp);

}

Action::Result ActionConnect::subActionHttp(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttp return HTTP=%d or Failed") % m_equipment.id % subAction.httpStatus();
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		return Failed;
		
	}

	if(!subAction.responseValue().length() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionConnect::subActionHttp empty response") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		return Failed;
	}

	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

} }
