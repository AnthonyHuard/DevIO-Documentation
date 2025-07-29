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

#include "ActionIncomingCallSofbus.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {

const char *ActionIncomingCallSofbus::UnknownAddress = "?IncomingCall";

// class ActionIncomingCall
ActionIncomingCallSofbus::ActionIncomingCallSofbus(Equipment & equipment)
	: Action( equipment )
{
}

std::string ActionIncomingCallSofbus::traceName() const
{
	return "processing SOFBUS-PL incoming call";
}

Action::Result ActionIncomingCallSofbus::start()
{
	m_connectRequest.reset( new DEVIO_SRV_IOCTRL_EQUIPMENT );

	m_connectRequest->usNumberOfEquipment = 1;
	m_connectRequest->sHeader.ulTimeOut = 3000; // par défaut trois secondes
	m_connectRequest->sHeader.usNumberOfRetry = 2;
	strcpy((PSZ)m_connectRequest->sEquipment[0].aucAddress,(PSZ)m_equipment.id.equipmentAddress.c_str());
	strcpy((PSZ)m_connectRequest->sEquipment[0].aucParameters,"");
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
	sCnx.ulSocket = m_equipment.socket();
	sCnx.psEqCnx = m_connectRequest.get();

	USHORT usErreur = Interface::global().getModbusDll( m_equipment.id.channelInterface ).modbusDllFctCnxDcnx(DEVIO_CNX, &sCnx);
	if ( usErreur != DEVIO_OK )
	{
		// m_modbusDllFctCnxDcnx met à jour le status de l'équipement
		return Failed;
	}

	m_equipment.setLacbus( false );
	m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
	return startSubAction( castDevIOSharedPtr(m_actionGetControlTable) );
}

Action::Result ActionIncomingCallSofbus::processEvent(const EventEndSubAction & event)
{
	if ( m_actionGetControlTable.get() )
	{
		ActionGetControlTable::Ptr actionGetControlTable = m_actionGetControlTable;
		m_actionGetControlTable.reset();

		if ( event.result == Failed )
		{
			if ( m_equipment.isLacbus() )
			{
				m_equipment.setLacbus( false );
				m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
				return startSubAction( castDevIOSharedPtr(m_actionGetControlTable) );
			}
			else
			{
				DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_INCOMING_FAIL_IDENT, 
										(PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										"",
										"" );
				return Failed;
			}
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

//			if ( Interface::global().connectTimeout() != 0 )
//				m_equipment.setConnected(true, false);

			return Completed;
		}
	}

	if ( m_actionSendUI_F.get() )
	{
		DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
									DEVIO_RID_REQUEST_DISCONNECTION,
									(PSZ)m_equipment.id.channelInterface.c_str(),
									(PSZ)m_equipment.id.channelAddress.c_str(),
									(PSZ)m_equipment.equipmentCallAddress().c_str(),
									"" );
	}

	return Failed;
}

Action::Result ActionIncomingCallSofbus::processEvent(const EventTimerEquipment & event)
{
	m_actionSendUI_F.reset( new ActionSendUI_F(m_equipment) );
	return startSubAction( castDevIOSharedPtr(m_actionSendUI_F) );
}

} }
