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

#ifdef _MSC_VER
#pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "EventTimerEquipment.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace IEOpenProtocol {

EventTimerEquipment::EventTimerEquipment(const EquipmentId &id, const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent(timerEvent)
	, m_id(id)
{
}

void EventTimerEquipment::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nProcessing EventTimerInterface ");

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find(m_id);
	if (!equipment)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) not connected") % m_id;
		return;
	}
	equipment->processEvent(*this);
}

// class EventTimerEquipmentInactivity

EventTimerEquipmentInactivity::EventTimerEquipmentInactivity(
	const EquipmentId & aId,
	const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent(timerEvent)
	, id(aId)
{
}

void EventTimerEquipmentInactivity::process()
{
	ULARGE_INTEGER before, after;
	GetSystemTimeAsFileTime((PFILETIME)&before.QuadPart);
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nProcessing EventTimerEquipmentInactivity for Equipment(%s)") % id;
	GetSystemTimeAsFileTime((PFILETIME)&after.QuadPart);
	if ((after.QuadPart - before.QuadPart) > 10000000ULL)
	{
		Beep(1000, 200);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s) : Inactivity timer stalled more than 1 second (console paused ?)") % id;
	}

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find(id);
	if (equipment)
	{
		equipment->processEvent(*this);
	}
}

} }
