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
#include "ActionTimer.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace DNP3IE {

ActionTimer::ActionTimer(Equipment & equipment, ULONG wait, SessionStruct& sessionStruct)
	: Action( equipment)
	, m_wait(wait)
	, m_sessionStruct(sessionStruct)
{
}

void ActionTimer::clean()
{
	Action::clean();
	m_equipment.stopTimer();
}

std::string ActionTimer::traceName() const
{
	return "retry getting data";
}

Action::Result ActionTimer::start()
{
	m_equipment.startTimer(m_wait);
	return StillActive;
}

Action::Result ActionTimer::processEvent(const EventTimerEquipment & event)
{
	m_equipment.stopTimer();
	return Completed;
}
}}


