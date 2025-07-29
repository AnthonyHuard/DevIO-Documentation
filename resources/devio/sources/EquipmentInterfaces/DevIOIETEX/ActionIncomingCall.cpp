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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "ActionIncomingCall.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace TexIE {

const char *ActionIncomingCall::UnknownAddress = "?IncomingCall";

// class ActionIncomingCall
ActionIncomingCall::ActionIncomingCall(Equipment & equipment,ULONG s)
	: Action( equipment )
	, m_connectSocket( s )
{
	equipment.setConnectSocket(s);
}

std::string ActionIncomingCall::traceName() const
{
	return "processing  incoming call";
}

USHORT ActionIncomingCall::connectModbus()
{
	m_connectRequest.reset( new DEVIO_SRV_IOCTRL_EQUIPMENT );

	m_connectRequest->usNumberOfEquipment = 1;
	m_connectRequest->sHeader.ulTimeOut = 20000; // par défaut vingt secondes
	m_connectRequest->sHeader.usNumberOfRetry = 2;
	strcpy((PSZ)m_connectRequest->sEquipment[0].aucAddress,(PSZ)m_equipment.id.equipmentAddress.c_str());
	strcpy((PSZ)m_connectRequest->sEquipment[0].aucParameters,"");
	strcpy((PSZ)m_connectRequest->sEquipment[0].aucEquipmentCallAddress,m_equipment.equipmentCallAddress().c_str());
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
	sCnx.ulSocket = m_connectSocket;

	return Interface::global().getModbusDll( m_equipment.id.channelInterface ).modbusDllFctCnxDcnx(DEVIO_CNX, &sCnx);
}

void ActionIncomingCall::disconnectModbus()
{
	DEVIOIEDLLCNX sCnx;
	memset( &sCnx, 0, sizeof sCnx );
	m_equipment.setEquipmentCallAddress( (PUCHAR)m_equipment.equipmentCallAddress().c_str() );
	sCnx.byModbusAddress = m_equipment.modbusAddress();
	PDEVIO_SRV_IOCTRL_EQUIPMENT psEqCnx = 0;
	sCnx.psEqCnx = m_connectRequest.get();
	sCnx.ulSocket = m_connectSocket;
	
	Interface::global().getModbusDll( m_equipment.id.channelInterface ).modbusDllFctCnxDcnx(DEVIO_DISCNX, &sCnx);
	if ( psEqCnx != 0 )
	{
		delete psEqCnx;
	}
}


Action::Result ActionIncomingCall::start()
{
	
	USHORT usErreur = connectModbus();
	if ( usErreur != DEVIO_OK )
	{
		// m_modbusDllFctCnxDcnx met à jour le status de l'équipement
		return Failed;
	}

	
	m_actionGetStation.reset( new ActionGetStation( m_equipment ) );
	return startSubAction( castDevIOSharedPtr(m_actionGetStation) );
}

Action::Result ActionIncomingCall::processEvent(const EventEndSubAction & event)
{
	if ( m_actionGetStation.get() )
	{
		ActionGetStation::Ptr actionGetStation = m_actionGetStation;
		m_actionGetStation.reset();


		if ( event.result == Failed )
		{
				return Failed;
		}
		else
		{
			m_equipment.setConnected(true);
			//disconnectModbus();
			EquipmentId id1(m_equipment.id);
			std::string str = std::string(m_equipment.station().identifiant.c_str());
			
			m_equipment.updateEquipmentAddress( str  );
			EquipmentId id2(m_equipment.id);
			Interface::global().equipments.rename( id1, id2 );
			//connectModbus();

			DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
										DEVIO_RID_UNSOLLICITED_CONNECTION, 
										(PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										(PSZ)m_equipment.station().identifiant.c_str(),
										"" );

			return Completed;
		}
	}

	return Failed;
}



} }
