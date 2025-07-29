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

namespace DevIO { namespace OrangeIE {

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
	m_equipment.setForceOneDevice(Interface::global().parameters[Interface::ParamIeEqForceOneDevice].in((PSZ)m_connectRequest->sEquipment[0].aucParameters).isSet());
	m_equipment.setOneDevice(Interface::global().parameters[Interface::ParamIeEqOneDevice].in((PSZ)m_connectRequest->sEquipment[0].aucParameters).isSet());

	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);

	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}
	else
	{
		m_equipment.setConnected(true);
	}


	if ((m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED) && !m_equipment.unsollicitedCnx())
		m_equipment.setUnsollicitedCnx(true);

	m_equipment.setKnownByDevio(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}
} }