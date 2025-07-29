//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "ActionDisconnect.h"
#include "Equipment.h"
#include "Interface.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace HSTechnikIE {

ActionDisconnect::ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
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
	if ( !m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Already disconnected") % m_equipment.id;
	}
	else
	{
		m_equipment.setConnected(false);
	}

	// Rmove equipment from pending list
	if (Interface::global().pendingConnect.size() > 0) Interface::global().pendingConnect.erase(m_equipment.id);

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Completed;
}

} }
