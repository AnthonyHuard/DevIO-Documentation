//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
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

namespace DevIO { namespace IEOpcClient {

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
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Server OPC DA(%s):  disconnected") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;	
	}

	if( m_connectRequest.valid() )
	{
		if ( m_connectRequest->sIoCtrl.usFunction == DEVIO_DISCNX || m_connectRequest->sIoCtrl.usFunction == DEVIO_DCNX_UNSOLLICITED )
		{
			m_equipment.disconnectAllGroups();
			m_equipment.eraseAllGroups();
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			m_equipment.setConnected(false);
			m_equipment.wantToStop(false);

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
		return Failed;
	}

	if( ! Interface::global().isDisconnectAllEquipments() )
	{
		Interface::global().disconnectServer();
		Interface::global().terminateEntry();
	}

	return Completed;;
}

}}
