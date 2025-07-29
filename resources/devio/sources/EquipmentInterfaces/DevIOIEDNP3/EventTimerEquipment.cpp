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
#pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "EventTimerEquipment.h"

namespace DevIO { namespace DNP3IE {

EventTimerEquipment::EventTimerEquipment(const EquipmentId &id, const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent(timerEvent)
	, m_id(id)
{
}

void EventTimerEquipment::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTimerInterface for Equipment(%s)") % m_id;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find(m_id);
	if (!equipment)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) not connected") % m_id;
		return;
	}
	equipment->processEvent(*this);

}
}}