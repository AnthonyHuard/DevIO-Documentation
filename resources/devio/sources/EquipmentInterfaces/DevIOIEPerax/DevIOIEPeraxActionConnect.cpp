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
   #pragma warning( disable : 4786 4251 4275)
#endif

#include "DevIOIEPeraxActionConnect.h"
#include "DevIOIEPeraxEquipments.h"
#include "DevIOIEPeraxInterface.h"
#include "DevIOIEPeraxAddressMap.h"
#include "DevIOIEPeraxActionTest.h"

#include "iostream"

#include <boost/regex.hpp>

//-----------------------------------------------------------------------------
// DevIOIEPeraxActionConnect class
//-----------------------------------------------------------------------------
DevIOIEPeraxActionConnect::DevIOIEPeraxActionConnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
	USHORT usEquipmentIndex
	)
	: m_connectRequest(connectRequest)
	, m_usEquipmentIndex(usEquipmentIndex)
	, m_modbusLayerConnected(FALSE)
	, m_codC(ConnectionPending)
{
	m_scadaCall = boost::regex_match((PSZ)m_connectRequest->sEquipment[m_usEquipmentIndex].aucAddress, boost::regex("[0-9]+/[0-9]+"));
}

std::string DevIOIEPeraxActionConnect::traceName() const
{
	return "connecting equipment";
}

VOID DevIOIEPeraxActionConnect::start(DevIOIEPeraxEquipment & equipment)
{
	// Check if the connection is already connected	
	if ( equipment.connected() && !equipment.incomingConnection() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment already connected");
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return;
	}	
	if ( equipment.stopping() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment interface stopping, connection refused");
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	// Update equipment parameters
	equipment.equipmentParameters( m_connectRequest->sEquipment[m_usEquipmentIndex].aucParameters );

	equipment.setTimeout( m_connectRequest->sEquipment[m_usEquipmentIndex].ulTimeOut );

	// Connect to modbus lower layer
	DEVIOIEDLLCNX sCnx;	
	memset(&sCnx,0,sizeof(sCnx));
	sCnx.ulSocket = equipment.socket();
	sCnx.psEqCnx = m_connectRequest.data();
	//Check that the connection is already connected
	
	USHORT usErreur = DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctCnxDcnx( DEVIO_CNX,&sCnx);
	
	if ( usErreur != DEVIO_OK )
	{
		// m_modbusDllFctCnxDcnx updated equipment status
		return;
	}	

	// If equipment has an inbound connection pending
	if ( equipment.incomingConnection() && equipment.connected() )
	{
		// Tell that the equipment is connected
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		equipment.connected(TRUE);
		return;
	}

	DEVIOIEDLLSENDRECEIVE sSend;
	setReqHeader(equipment, sSend);

	if ( !equipment.incomingConnection() && !strstr((PSZ)m_connectRequest->sEquipment->aucEquipmentCallAddress,"-PSTN") ) {
		sendIdentificationRequest( equipment );
	} else {
		////////////////////////////////////////////////////////////////////
		// Send Perax signal 0x93 with function code 0 
		////////////////////////////////////////////////////////////////////
		sendPeraxSignal( equipment );
	}

	if ( m_state == e_ErrorIdentification ) {		
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Wrong state : should be waiting_address");
		return;   // Request to read station Identitication has been fail
	}	

	m_active = TRUE;
}


VOID DevIOIEPeraxActionConnect::processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Checking stage
	switch ( m_state ) {
		case e_WaitingModbusAddress:
			checkModbusAddress( equipment, pModbusEvent );
			break;
		case e_WaitingIdentification:
			checkIdentification( equipment, pModbusEvent );
			break;
		case e_WaitingName:
			checkStationName( equipment, pModbusEvent, m_scadaCall );
			break;
		case e_IdentificationDone:
		case e_ErrorIdentification:
			// Pb
			m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			break;
	}

	// Action stage
	switch ( m_state ) {
		case e_WaitingModbusAddress:
			sendPeraxSignal( equipment );
			break;
		case e_WaitingIdentification:
			sendIdentificationRequest( equipment );
			break;
		case e_WaitingName:
			sendStationNameRequest( equipment );
			if(m_state == e_IdentificationDone)
			{
				equipment.connected(TRUE);
				m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
				if (m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED)
					DevIOIEPeraxInterface::global().signalIncomingConnection(equipment.equipmentAddress(), 0, "OK");
				m_active = FALSE;
			}
			break;
		case e_IdentificationDone:
			equipment.connected(TRUE);
			m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
			if (m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED)
				DevIOIEPeraxInterface::global().signalIncomingConnection(equipment.equipmentAddress(), 0, "OK");
			m_active = FALSE;
			break;
		case e_ErrorIdentification:
			// Pb
			m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			if (m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED)
				DevIOIEPeraxInterface::global().signalIncomingConnection(equipment.equipmentAddress(), 1, "Identification error");
			m_active = FALSE;
			break;
	}
}
