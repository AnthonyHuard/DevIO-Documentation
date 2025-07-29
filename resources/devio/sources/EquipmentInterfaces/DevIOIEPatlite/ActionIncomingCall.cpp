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
//#include "ActionReadStatus.h"
#include "Interface.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace PatliteIE {

ActionIncomingCall::ActionIncomingCall(Equipment & equipment)
	: Action( equipment )
{
}

std::string ActionIncomingCall::traceName() const
{
	return "unsolicited call";
}

void ActionIncomingCall::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionIncomingCall::start()
{
	m_equipment.setEquipmentRetryMaxAndTimeout(Interface::global().defaultMaxRetry(), Interface::global().defaultTimeout());

	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}

	m_equipment.startTimer(1000);

	return StillActive;
}

Action::Result ActionIncomingCall::processEvent(const EventTimerEquipment & evt)
{
	return Completed;
}

Action::Result ActionIncomingCall::subActionReadObjectCompleted(Result subActionResult, ActionReadOneData & subAction)
{

	m_equipment.setConnected(true);

	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Completed;
}

} }
