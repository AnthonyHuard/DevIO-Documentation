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

#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "ModbusSender.h"


namespace DevIO { namespace SevbusIE {


// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionConnect::traceName() const
{
	std::ostringstream oss;
	oss << "connecting equipment (" << (void*)const_cast<ActionConnect*>(this)->m_connectRequest.data() << ")";
	return oss.str();
}

void ActionConnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::start()
{
	std::string callAddress = (PSZ)m_connectRequest->sEquipment[0].aucEquipmentCallAddress;

	if (callAddress.empty() && m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): no call address provided. Connected anyway.") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		m_equipment.setConnected(true, true);
		return Completed;
	}

	if ( m_equipment.connected() && m_connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	// Maj des paramètres de l'équipement
	if ( !m_equipment.setEquipmentParameters(m_connectRequest->sEquipment[0].aucParameters) )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if (m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED)
	{
		callAddress = m_equipment.equipmentCallAddress();
		strcpy((PSZ)m_connectRequest->sEquipment[0].aucEquipmentCallAddress, callAddress.c_str());
	}

	// Connecter la couche basse modbus
	DEVIOIEDLLCNX sCnx;
	memset( &sCnx, 0, sizeof sCnx );
	m_equipment.setEquipmentCallAddress( (PUCHAR)callAddress.c_str() );
	m_equipment.setEquipmentCallBack(m_connectRequest->sEquipment[0].bCallback);
	sCnx.byModbusAddress = m_equipment.modbusAddress();
	sCnx.psEqCnx = m_connectRequest.data();
	sCnx.ulSocket = m_equipment.socket();

	const Interface::DllEntry &entry = Interface::global().getModbusDll( m_equipment.id.channelInterface );
	USHORT usErreur = entry.modbusDllFctCnxDcnx(DEVIO_CNX, &sCnx);
	if ( usErreur != DEVIO_OK )
	{
		// m_modbusDllFctCnxDcnx met à jour le status de l'équipement
		return Failed;
	}

	if (m_equipment.sevbusWait() != 0)
	{
		m_equipment.startTimer( m_equipment.sevbusWait() );
		return StillActive;
	}

	m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment, m_connectRequest.data() ) );
	return startSubAction( castDevIOSharedPtr(m_actionGetControlTable) );
}

Action::Result ActionConnect::processEvent(const EventEndSubAction & event)
{
	if ( m_actionGetControlTable.get() )
	{
		ActionGetControlTable::Ptr actionGetControlTable = m_actionGetControlTable;
		m_actionGetControlTable.reset();

		if ( event.result == Failed )
		{
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			m_connectRequest->sEquipment[0].sStatus.iFreeCodification = m_equipment.isIncorrectAddress() ? DEVIO_BAD_OBJECT:DEVIO_NO_ANSWER;
			return Failed;
		}

		std::ostringstream oss;
		oss << "-MOD " << m_equipment.controlTable().localStationNr << " -ID1 " << m_equipment.controlTable().id1 << " -ID2 " << m_equipment.controlTable().id2;
		if ( oss.str() != m_equipment.id.equipmentAddress )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not the right device called : %s") % m_equipment.id % oss.str().c_str();
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			m_connectRequest->sEquipment[0].sStatus.iFreeCodification = DEVIO_BAD_OBJECT;
			return Failed;
		}

		if ( m_equipment.sevbusParameters() != 0)
		{
			m_actionWriteUI_C_blockU.reset( new ActionWriteUI_C_blockU( m_equipment, m_equipment.sevbusParameters() ) );
			return startSubAction( castDevIOSharedPtr(m_actionWriteUI_C_blockU) );
		}
	}
	if ( m_actionWriteUI_C_blockU.get())
	{
		m_actionWriteUI_C_blockU.reset();
		if ( event.result == Failed )
		{
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			m_connectRequest->sEquipment[0].sStatus.iFreeCodification = DEVIO_ACCES_DENIED;
			return Failed;
		}
		m_equipment.setUI_I_done();
		m_equipment.setUI_H_done();
		m_equipment.setUI_B_done();
		m_equipment.setUI_P_done();
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	m_equipment.setConnected(true);
	m_equipment.setUI_I_read(false); //on n'a pas encore lu un UI_I dans cette connexion
	return Completed;
}

Action::Result ActionConnect::processEvent(const EventTimerEquipment & event)
{
	m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment, this ) );
	return startSubAction( castDevIOSharedPtr(m_actionGetControlTable) );
}

} }
