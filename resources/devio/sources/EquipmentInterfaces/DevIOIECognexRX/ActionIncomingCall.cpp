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
   #pragma warning( disable : 4275 4251 )
#endif

#include "ActionIncomingCall.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace CognexIE {

ActionIncomingCall::ActionIncomingCall(Equipment & equipment)
	: Action( equipment )
{
}

std::string ActionIncomingCall::traceName() const
{
	return "unsolicited call";
}

Action::Result ActionIncomingCall::start()
{
	m_equipment.setEquipmentRetryMaxAndTimeout(Interface::global().defaultMaxRetry(), Interface::global().defaultTimeout());

	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}

//	Interface::global().eventManager.pushEvent( new EventTimerEquipment(m_equipment.id,  );
//	return StillActive;

	m_nbRetry = -1; // ne pas compter la premiere tempo à vide
	return Completed;
}

Action::Result ActionIncomingCall::processEvent(const EventTimerEquipment & evt)
{
	return Completed;
}

} }
