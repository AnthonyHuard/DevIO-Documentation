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

#include "ActionIncomingAlarm.h"
#include "ModbusSender.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {

const char *ActionIncomingAlarm::UnknownAddress = "?IncomingCall";

// class ActionIncomingCall
ActionIncomingAlarm::ActionIncomingAlarm(Equipment & equipment, BYTE sourceAddress)
	: Action( equipment )
	, m_sourceAddress(sourceAddress)
{
}

std::string ActionIncomingAlarm::traceName() const
{
	return "processing SOFBUS-PL notification";
}

Action::Result ActionIncomingAlarm::start()
{
	m_connectRequest.reset( new DEVIO_SRV_IOCTRL_EQUIPMENT );

	m_connectRequest->usNumberOfEquipment = 1;
	m_connectRequest->sHeader.ulTimeOut = 3000; // par défaut trois secondes
	m_connectRequest->sHeader.usNumberOfRetry = 1;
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

	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::SOFBUS_NOTIFICATION );
	mSend.setModbusAddress( Interface::global().slaveAddress() );
	mSend.setModbusSlaveReponse(true);

	mSend << (BYTE)2; // Longueur en octets
	mSend << (BYTE)2; // Code requête: acquittement
	mSend << m_sourceAddress;

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		return Failed;
	}

	std::ostringstream address;
	address << "-MOD " << (USHORT) m_sourceAddress
			<< " -ID1 0 -ID2 0";

	DevIOReqUnsollicitedCallback((PSZ)Interface::global().serverName().c_str(),
										(PSZ)m_equipment.id.channelInterface.c_str(),
										(PSZ)m_equipment.id.channelAddress.c_str(),
										(PSZ)address.str().c_str(),
										"",
										FALSE );

	return Completed;
}

} }
