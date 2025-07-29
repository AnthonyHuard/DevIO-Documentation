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

#include "ActionIncomingCallSevbus.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {

const char *ActionIncomingCallSevbus::UnknownAddress = "?IncomingCall";

// class ActionIncomingCall
ActionIncomingCallSevbus::ActionIncomingCallSevbus(Equipment & equipment)
	: Action( equipment )
{
}

std::string ActionIncomingCallSevbus::traceName() const
{
	return "processing incoming call";
}

Action::Result ActionIncomingCallSevbus::start()
{
	m_connectRequest.reset( new DEVIO_SRV_IOCTRL_EQUIPMENT );

	m_connectRequest->usNumberOfEquipment = 1;
	m_connectRequest->sHeader.ulTimeOut = 3000; // par défaut trois secondes
	m_connectRequest->sHeader.usNumberOfRetry = 2;
	strcpy((PSZ)m_connectRequest->sEquipment[0].aucAddress,(PSZ)m_equipment.id.equipmentAddress.c_str());
	strcpy((PSZ)m_connectRequest->sEquipment[0].aucParameters,"");
	if (m_equipment.equipmentCallAddress().find("-TCP") == 0)
		strcpy((PSZ)m_connectRequest->sEquipment[0].aucEquipmentCallAddress, m_equipment.equipmentCallAddress().c_str());
	else
		strcpy((PSZ)m_connectRequest->sEquipment[0].aucEquipmentCallAddress,"");
	strcpy((PSZ)m_connectRequest->sHeader.aucChannelInterface,(PSZ)m_equipment.id.channelInterface.c_str());
	strcpy((PSZ)m_connectRequest->sHeader.aucChannelAddress,(PSZ)m_equipment.id.channelAddress.c_str());

	m_connectRequest->sEquipment[0].ulTimeOut = Interface::global().defaultTimeout();
	m_connectRequest->sEquipment[0].usMaxRetry = Interface::global().defaultMaxRetry();

	m_connectRequest->sIoCtrl.usClass = DEVIO_CNX  ;
	m_connectRequest->sIoCtrl.usFunction = DEVIO_CNX_UNSOLLICITED;


	// Connecter la couche basse modbus
	DEVIOIEDLLCNX sCnx;
	memset( &sCnx, 0, sizeof sCnx );
	m_equipment.setEquipmentCallAddress( m_connectRequest->sEquipment[0].aucEquipmentCallAddress );
	sCnx.byModbusAddress = m_equipment.modbusAddress();
	sCnx.psEqCnx = m_connectRequest.get();
	sCnx.ulSocket = m_equipment.socket();

	USHORT usErreur = Interface::global().getModbusDll( m_equipment.id.channelInterface ).modbusDllFctCnxDcnx(DEVIO_CNX, &sCnx);
	if ( usErreur != DEVIO_OK )
	{
		// m_modbusDllFctCnxDcnx met à jour le status de l'équipement
		return Failed;
	}

	if (Interface::global().sevbusInTempo() != 0)
	{
		m_equipment.startTimer( Interface::global().sevbusInTempo() );
		return StillActive;
	}

	m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment, this ) );
	return startSubAction( castDevIOSharedPtr(m_actionGetControlTable) );
}

Action::Result ActionIncomingCallSevbus::processEvent(const EventEndSubAction & event)
{
	if ( m_actionGetControlTable.get() )
	{
		ActionGetControlTable::Ptr actionGetControlTable = m_actionGetControlTable;
		m_actionGetControlTable.reset();

		if ( event.result == Failed )
		{
			DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
									DEVIO_RID_INCOMING_FAIL_IDENT, 
									(PSZ)m_equipment.id.channelInterface.c_str(),
									(PSZ)m_equipment.id.channelAddress.c_str(),
									"",
									"" );
			return Failed;
		}
		else
		{
			std::ostringstream address;
			address << "-MOD " << m_equipment.controlTable().localStationNr
					<< " -ID1 " << m_equipment.controlTable().id1
					<< " -ID2 " << m_equipment.controlTable().id2;

//			if ( Interface::global().connectTimeout() != 0 )
//				m_equipment.updateEquipmentAddress( address.str() );

			DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_CONNECTION, 
										(PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										(PSZ)address.str().c_str(),
										"" );

			DEVIOIEDLLCNX sCnx;
			memset( &sCnx, 0, sizeof sCnx );
			m_equipment.setEquipmentCallAddress( (PUCHAR)m_equipment.equipmentCallAddress().c_str() );
			sCnx.byModbusAddress = m_equipment.modbusAddress();
			DEVIO_SRV_IOCTRL_EQUIPMENT sEqCnx = {0};
			memset( &sEqCnx, 0, sizeof( DEVIO_SRV_IOCTRL_EQUIPMENT ) );
			m_equipment.id.channelInterface.copy( (PSZ)sEqCnx.sHeader.aucChannelInterface, DEVIO_NAME_LAYER+1 );
			m_equipment.id.channelAddress.copy( (PSZ)sEqCnx.sHeader.aucChannelAddress, DEVIO_LEN_ADDRESS+1 );

			m_equipment.equipmentCallAddress().copy( (PSZ)sEqCnx.sEquipment[0].aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS+1 );
			m_equipment.id.equipmentAddress.copy( (PSZ)sEqCnx.sEquipment[0].aucAddress, DEVIO_LEN_ADDRESS_EQUIPMENT+1 );

			sCnx.psEqCnx = &sEqCnx;
			sCnx.ulSocket = m_equipment.socket();
			Interface::global().getModbusDll( m_equipment.id.channelInterface ).modbusDllFctCnxDcnx(DEVIO_DISCNX, &sCnx);

			m_equipment.renameTo(EquipmentId((PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										(PSZ)address.str().c_str()));

			m_equipment.setLocalStationNr(m_equipment.controlTable().localStationNr);

//			if ( Interface::global().connectTimeout() != 0 )
				m_equipment.setConnected(true, true, false);

			return Completed;
		}
	}

	if ( m_actionSendUI_F.get() )
	{
		DevIOLnkDisconnect((PSZ) m_equipment.id.channelInterface.c_str(),
							(PSZ)m_equipment.equipmentCallAddress().c_str(),
							m_equipment.socket());

		DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
									DEVIO_RID_UNSOLLICITED_DISCONNECTION,
									(PSZ)m_equipment.id.channelInterface.c_str(),
									(PSZ)m_equipment.id.channelAddress.c_str(),
									(PSZ)m_equipment.equipmentCallAddress().c_str(),
									"" );
	}

	return Failed;
}

Action::Result ActionIncomingCallSevbus::processEvent(const EventTimerEquipment & event)
{
	m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment, this ) );
	return startSubAction( castDevIOSharedPtr(m_actionGetControlTable) );
}

} }
