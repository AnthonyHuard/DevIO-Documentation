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
   #pragma warning( disable : 4275 4786 4251 4503 )
#endif

#include "ActionDisconnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {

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
	std::ostringstream oss;
	if (m_connectRequest.valid())
		oss << "disconnecting equipment (" << (void*)const_cast<ActionDisconnect*>(this)->m_connectRequest.data() << ")";
	else
		oss << "disconnecting equipment (" << ((void*)0) << ")";
	return oss.str();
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
		if ( m_connectRequest.valid() )
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Completed;
	}

	if (m_equipment.noCommunication())
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\n Equipment(%s) connected with no communication. Disconnecting" ) % m_equipment.id;
		if (m_connectRequest.valid())
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_equipment.setConnected(false);
		return Completed;
	}

	if ( !m_connectRequest.valid() || m_connectRequest->sIoCtrl.usFunction == DEVIO_DISCNX )
	{
		if ( !m_connectRequest.valid() )
		{
			m_equipment.setEquipmentCallAddress( (PUCHAR)m_equipment.equipmentCallAddress().c_str() );

			DevIOLnkDisconnect((PSZ) m_equipment.id.channelInterface.c_str(), (PSZ)m_equipment.equipmentCallAddress().c_str(), m_equipment.socket());
			return Completed;
		}
		else
			strcpy((PSZ)m_connectRequest->sEquipment[0].aucEquipmentCallAddress, m_equipment.equipmentCallAddress().c_str());

		m_actionSendUI_F.reset( new ActionSendUI_F(m_equipment) );
		return startSubAction( castDevIOSharedPtr(m_actionSendUI_F) );
	}
	else
	{
		disconnectModbus();
		m_equipment.setConnected(false);
		return Completed;
	}
}

Action::Result ActionDisconnect::processEvent(const EventEndSubAction & event)
{
	if ( m_connectRequest.valid() )
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	disconnectModbus();
	m_equipment.setConnected(false);
	return Completed;
}

void ActionDisconnect::disconnectModbus()
{
	DEVIOIEDLLCNX sCnx;
	memset( &sCnx, 0, sizeof sCnx );
	m_equipment.setEquipmentCallAddress( (PUCHAR)m_equipment.equipmentCallAddress().c_str() );
	sCnx.byModbusAddress = m_equipment.modbusAddress();
	sCnx.ulSocket = m_equipment.socket();
	DEVIO_SRV_IOCTRL_EQUIPMENT sEqCnx = {0};
	if ( m_connectRequest.valid() )
		sCnx.psEqCnx = m_connectRequest.data();
	else
	{
		memset( &sEqCnx, 0, sizeof( DEVIO_SRV_IOCTRL_EQUIPMENT ) );
		m_equipment.id.channelInterface.copy( (PSZ)sEqCnx.sHeader.aucChannelInterface, DEVIO_NAME_LAYER+1 );
		m_equipment.id.channelAddress.copy( (PSZ)sEqCnx.sHeader.aucChannelAddress, DEVIO_LEN_ADDRESS+1 );

		std::string("?IncomingCall").copy( (PSZ)sEqCnx.sEquipment[0].aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS+1 );
		m_equipment.id.equipmentAddress.copy( (PSZ)sEqCnx.sEquipment[0].aucAddress, DEVIO_LEN_ADDRESS_EQUIPMENT+1 );

		sCnx.psEqCnx = &sEqCnx;
	}
	Interface::global().getModbusDll( m_equipment.id.channelInterface ).modbusDllFctCnxDcnx(DEVIO_DISCNX, &sCnx);
}

} }
