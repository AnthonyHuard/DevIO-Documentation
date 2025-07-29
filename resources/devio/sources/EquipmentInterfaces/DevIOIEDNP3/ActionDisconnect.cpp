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
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "ActionDisconnect.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace DNP3IE {
ActionDisconnect::ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action(equipment)
	, m_connectRequest(connectRequest)
{
}

std::string ActionDisconnect::traceName() const
{
	return "disconnecting equipment";
}

void ActionDisconnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionDisconnect::start()
{
	if (!m_equipment.connected())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already disconnected\n") % m_equipment.id;
	}
	else
	{
		m_equipment.setConnected(false);
	}

	if (Interface::global().closeSession()) closeSession();
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Completed;
}

void ActionDisconnect::closeSession()
{
	auto it = Interface::global().sessionMap().find(m_equipment.id.equipmentAddress);
	if (it == Interface::global().sessionMap().end())
		return;

	// close session.
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): close session \n") % m_equipment.id;
	if (it->second.session == TMWDEFS_NULL)
		return;

	mdnpsesn_closeSession(it->second.session);
	it->second.session = TMWDEFS_NULL;

	// close channel.
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): close channel \n") % m_equipment.id;
	dnpchnl_closeChannel(it->second.channel);
	Interface::global().sessionMap().erase(m_equipment.id.equipmentAddress);
}

}}