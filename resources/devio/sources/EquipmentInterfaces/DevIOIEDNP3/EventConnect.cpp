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

#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "EventConnect.h"
#include "ActionConnect.h"
#include "ActionDisconnect.h"

namespace DevIO { namespace DNP3IE {
//-----------------------------------------------------------------------------
// class EventConnectDisconnect
//-----------------------------------------------------------------------------
EventConnectDisconnect::EventConnectDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: m_connectRequest(connectRequest)
{
}

void EventConnectDisconnect::clean()
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}


//-----------------------------------------------------------------------------
// class EventConnect
//-----------------------------------------------------------------------------
EventConnect::EventConnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: EventConnectDisconnect(connectRequest)
{
}

void EventConnect::process()
{
	EquipmentId equipmentId(
		m_connectRequest->sEquipment[0].aucAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventConnect for Equipment(%s)\n")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate(equipmentId);
	if (equipment->setEquipmentParameters(m_connectRequest))
		equipment->startAction(new ActionConnect(*equipment, m_connectRequest));
	else
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment Parameters Error for Equipment(%s)")
			% equipmentId;
	}	
}

//-----------------------------------------------------------------------------
// class EventDisconnect
//-----------------------------------------------------------------------------
EventDisconnect::EventDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: EventConnectDisconnect(connectRequest)
{
}

void EventDisconnect::process()
{
	EquipmentId equipmentId(
		m_connectRequest->sEquipment[0].aucAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventDisconnect for Equipment(%s)\n")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find(equipmentId);

	if (!equipment)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) already disconnected\n")
			% equipmentId;
		clean();
		return;
	}

	equipment->startAction(new ActionDisconnect(*equipment, m_connectRequest));
}

//-----------------------------------------------------------------------------
// class EventCallbackConnect
//-----------------------------------------------------------------------------
EventCallbackConnect::EventCallbackConnect(EquipmentId& equipmentId)
	: m_equipmentId(equipmentId)
{
}

void EventCallbackConnect::process()
{
	EquipmentAutoErasePtr equipment = Interface::global().equipments.find(m_equipmentId);
	if (!equipment)
		return;

	if (equipment->dual())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nEquipment(%s): DNP3 session statCallback ONLINE -> Dual End Point Connection")
			% m_equipmentId;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nEquipment(%s): DNP3 session statCallback ONLINE")
			% m_equipmentId;
		equipment->processEvent(*this);
	}	
}
}}