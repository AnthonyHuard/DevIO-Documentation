//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "Interface.h"
#include "ActionDisconnect.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace IESQL {

ActionDisconnect::ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

ActionDisconnect::ActionDisconnect(Equipment & equipment)
	: Action( equipment )
{
}

std::string ActionDisconnect::traceName() const
{
	return "disconnecting equipment";
}

void ActionDisconnect::clean()
{
	Action::clean();

	if ( m_connectRequest.valid() )
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionDisconnect::start()
{
	if ( !m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already disconnected") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;	
	}

	if( m_connectRequest.valid() )
	{
		if ( m_connectRequest->sIoCtrl.usFunction == DEVIO_DISCNX )
		{
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			m_equipment.setConnected(false);
		}
	}
	else
	{
		DevIOReqUnsollicitedCall( (PSZ)Interface::global().serverName().c_str(),
								DEVIO_RID_UNSOLLICITED_DISCONNECTION,
								"",
								"",
								(PSZ)m_equipment.id.equipmentAddress.c_str(),
								"");
	}

	return Completed;
}

} }
