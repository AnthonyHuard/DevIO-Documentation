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
#include "EventCompletion.h"
#include "Interface.h"

namespace DevIO { namespace S7IE {

EventCompletion::EventCompletion(Equipment & equipment, int opCode, int opResult, S7Object client)
	: m_equipment(equipment)
	, m_opCode(opCode)
	, m_opResult(opResult)
	, m_client(client)
	, m_completed(false)
{
	m_equipment.incrementPendingEvents();
}

EventCompletion::~EventCompletion()
{
	if (!m_completed)
		m_equipment.decrementPendingEvents();
}

void EventCompletion::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventCompletion for Equipment(%s)") % m_equipment.id;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( m_equipment.id );
	if ( !equipment )
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n EventCompletion : Equipment(%s) not connected" ) % m_equipment.id;
	else
		equipment->processEvent( *this );

	if (!m_completed)
	{
		m_equipment.decrementPendingEvents();
		m_completed = true;
	}
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n EventCompletion : Equipment(%s) pending events already decremented") % m_equipment.id;

}

} }
