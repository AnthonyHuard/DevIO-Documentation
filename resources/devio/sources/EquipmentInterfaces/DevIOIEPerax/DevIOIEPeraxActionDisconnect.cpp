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

#include "DevIOIEPeraxActionDisconnect.h"
#include "DevIOIEPeraxEquipments.h"
#include "DevIOIEPeraxInterface.h"
#include "DevIOIEPeraxActionWriteTime.h"

#include <DevIoKitTime.h>

//-----------------------------------------------------------------------------
// DevIOIEPeraxActionDisconnect class
//-----------------------------------------------------------------------------
DevIOIEPeraxActionDisconnect::DevIOIEPeraxActionDisconnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
	USHORT usEquipmentIndex
	)
	: m_connectRequest(connectRequest)
	, m_usEquipmentIndex(usEquipmentIndex)
	, m_active(FALSE)
	, m_updatingTime(false)
{
}

std::string DevIOIEPeraxActionDisconnect::traceName() const
{
	return "disconnecting equipment";
}

BOOL DevIOIEPeraxActionDisconnect::active()
{
	return m_active;
}

VOID DevIOIEPeraxActionDisconnect::start(DevIOIEPeraxEquipment & equipment)
{
	// Verify that disconnect conditions are fullfilled
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment already disconnected");
		if ( m_connectRequest.valid() )
			m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

//@@@@@@@@@@@@@@@@@@@@@@@@
	if (m_connectRequest.valid() &&
			m_connectRequest->sIoCtrl.usFunction == DEVIO_DCNX_UNSOLLICITED )
	{
		// modbusLayerCleaner is in charge to deconnect the modbus lower layer in case of error
		DevIOIEPeraxScopedModbusLayerCleaner modbusLayerCleaner(m_active, equipment);
		equipment.connected(FALSE);

		return;
	}
//@@@@@@@@@@@@@@@@@@@@@@@@

	// modbusLayerCleaner is in charge to deconnect the modbus lower layer in case of error
	//DevIOIEPeraxScopedModbusLayerCleaner modbusLayerCleaner(m_active, equipment);

	USHORT usErreur;
	if (DevIOIEPeraxInterface::global().updateTime())
	{
		_DEVIO_DAY_TIME_VALUE dt = { 0 };
		DevIOTime now = DevIOTime::now();
		time_t now_t = now.ulTimeT;
		struct tm* local = localtime(&now_t);
		if (local != 0)
		{
			dt.usDay = local->tm_mday;
			dt.usMonth = local->tm_mon + 1;
			dt.usYear = local->tm_year + 1900;
			dt.usHour = local->tm_hour;
			dt.usMinute = local->tm_min;
			dt.usSecond = local->tm_hour;
			dt.sTime = now;
			usErreur = DevIOIEPeraxActionWriteTime::sendUpdateTimeRequest(*this, equipment, dt);
			if (usErreur == DEVIO_OK)
			{
				m_updatingTime = true;
				m_active = TRUE;
				return;
			}
		}
	}
	
//Write value 1 as binary to address 0x040A for finishing the communication
	usErreur = sendTerminationRequest(equipment);

	// The action is still active. Don't end it
	m_active = TRUE;

}

USHORT DevIOIEPeraxActionDisconnect::sendTerminationRequest(DevIOIEPeraxEquipment& equipment)
{
	DEVIOIEDLLSENDRECEIVE sSend;
	sSend.byModbusAddress = equipment.modbusAddress();	
	setReqHeader(equipment, sSend);

	//Function code = 5    
	sSend.byModbusFunction = 5;
    //Start address 0x040A    
	*(PUSHORT)&sSend.abyPDU[0] = 0x040A;
	std::swap( sSend.abyPDU[0], sSend.abyPDU[1]);
	
	//value to write = 1    
    *(PUSHORT)&sSend.abyPDU[2] = 0xFF00;           
	std::swap( sSend.abyPDU[2], sSend.abyPDU[3]);

	//PDU length
    sSend.usPDULen=4;

    //send request of disconnect frame
    return DevIOIEPeraxInterface::global().getModbusDll( (PSZ) equipment.channelInterface().c_str() ).modbusDllFctSend( &sSend );
}

VOID DevIOIEPeraxActionDisconnect::processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	if (m_updatingTime)
	{
		m_updatingTime = false;
		sendTerminationRequest(equipment);
		return;
	}


	//verify that the receive frame contain no error
	if(pModbusEvent->byModbusFunction == 0x85 )   //Error occur
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment can't end the communication smoothly.");	

	// Tell the equipment is disconnected
	if ( m_connectRequest.valid() )	
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	
	DevIOIEPeraxScopedModbusLayerCleaner modbusLayerCleaner(m_active, equipment);		
	equipment.connected(FALSE);
	m_active = FALSE;
}
