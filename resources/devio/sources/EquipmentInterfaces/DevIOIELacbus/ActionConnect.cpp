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
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"
#include "ModbusSender.h"


namespace DevIO { namespace LacbusIE {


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
	if ( m_equipment.connected() && m_connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	// Maj des paramètres de l'équipement
	if ( !m_equipment.setEquipmentParameters(m_connectRequest.data()) )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	if ( m_equipment.isLS() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not allowed to connect to a LS device") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	// Connecter la couche basse modbus
	DEVIOIEDLLCNX sCnx;
	memset( &sCnx, 0, sizeof sCnx );
	m_equipment.setEquipmentCallAddress( m_connectRequest->sEquipment[0].aucEquipmentCallAddress );
	m_equipment.setEquipmentCallBack(m_connectRequest->sEquipment[0].bCallback);
	sCnx.byModbusAddress = m_equipment.modbusAddress();
	sCnx.ulSocket = m_equipment.socket();
	sCnx.psEqCnx = m_connectRequest.data();

	const Interface::DllEntry &entry = Interface::global().getModbusDll( m_equipment.id.channelInterface );
	USHORT usErreur = entry.modbusDllFctCnxDcnx(DEVIO_CNX, &sCnx);
	if ( usErreur != DEVIO_OK )
	{
		// m_modbusDllFctCnxDcnx met à jour le status de l'équipement
		return Failed;
	}

	if ( entry.dll == "TCPIP" && m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED && !m_connectRequest->sEquipment[0].bCallback )
	{
		return Completed;
	}
	else
	{
		m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
		return startSubAction( castDevIOSharedPtr(m_actionGetControlTable) );
	}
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

		if (Interface::global().useSerialNumber() && m_equipment.controlTable().serialNumber() != 0)
		{
			if (!m_equipment.verifySerialNumber(m_equipment.controlTable().serialNumber()))
			{
				std::string sn = m_equipment.formatSerialNumber(m_equipment.controlTable().serialNumber(), true);
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not the right device called : %s") % m_equipment.id % sn.c_str();
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				m_connectRequest->sEquipment[0].sStatus.iFreeCodification = DEVIO_BAD_OBJECT;
				return Failed;
			}
			m_equipment.serialNumber(m_equipment.controlTable().serialNumber());
			m_equipment.addressVerified(true);
		}
		else if (!Interface::global().useSerialNumber())
		{
			std::string address = m_equipment.formatEquipmentAddress();
			if ( !address.empty() && address != m_equipment.id.equipmentAddress )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not the right device called : %s") % m_equipment.id % address.c_str();
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				m_connectRequest->sEquipment[0].sStatus.iFreeCodification = DEVIO_BAD_OBJECT;
				return Failed;
			}
			m_equipment.addressVerified(true);
		}

		if ( m_equipment.isLacbus() && m_equipment.controlTable().versionLacbus != 0 )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not the right lacbus protocol version : %u") % m_equipment.id % (USHORT)m_equipment.controlTable().versionLacbus;
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			m_connectRequest->sEquipment[0].sStatus.iFreeCodification = DEVIO_BAD_CONFIG;
			return Failed;
		}

		if ( m_equipment.needsAuthentication() )
		{
			m_actionSendAuthentication.reset( new ActionSendAuthentication( m_equipment ) );
			return startSubAction( castDevIOSharedPtr(m_actionSendAuthentication) );
		}
	}
	if ( m_actionSendAuthentication.get())
	{
		m_actionSendAuthentication.reset();
		if ( event.result == Failed )
		{
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			m_connectRequest->sEquipment[0].sStatus.iFreeCodification = DEVIO_ACCES_DENIED;
			return Failed;
		}
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	m_equipment.setConnected(true);
	m_equipment.setUI_I_read(false); //on n'a pas encore lu un UI_I dans cette connexion
	return Completed;
}
//--------------------------

ActionSendAuthentication::ActionSendAuthentication(Equipment & equipment)
	: Action( equipment )
{

}

std::string ActionSendAuthentication::traceName() const
{
	return "Sending Authentication";
}

Action::Result ActionSendAuthentication::start()
{
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::WRITE_MULTIPLE_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	mSend << (USHORT) 62101;
	mSend << (USHORT) 6;
	mSend << (BYTE)   12;
	mSend << m_equipment.authenticationPWD();

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionSendAuthentication::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	if ( ( mRecv.functionCode() & 0x80 ) != 0 )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	return Completed;
}



} }
