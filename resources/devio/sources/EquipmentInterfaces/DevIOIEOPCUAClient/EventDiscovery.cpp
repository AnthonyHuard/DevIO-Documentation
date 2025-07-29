//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifdef _MSC_VER
#pragma warning( disable : 4786 4275 4251)
#endif

#include "stdafx.h"
#include "ActionDiscovery.h"
#include "interface.h"
#include "EventDiscovery.h"

namespace DevIO { namespace OPCUAClientIE {

EventDiscovery::EventDiscovery(DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	:m_discoveryRequest(discoveryRequest)
{
}


void EventDiscovery::process()
{
	EquipmentId equipmentId(m_discoveryRequest->aucEquipmentAddress,
		m_discoveryRequest->aucEquipmentCallAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventDiscovery for Equipment (%s)") % equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate(equipmentId);

	if (!equipment)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventDiscovery :: Equipment (%s) Error") % equipmentId;
		return;
	}

	equipment->startAction(new ActionDiscovery(*equipment, m_discoveryRequest));

}
}}