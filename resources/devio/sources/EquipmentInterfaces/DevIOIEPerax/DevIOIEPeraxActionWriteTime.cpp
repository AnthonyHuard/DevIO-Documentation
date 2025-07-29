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
   #pragma warning( disable : 4786 4275 4251)
#endif

#include "DevIOIEPeraxInterface.h"
#include "DevIOIEPeraxActionWriteTime.h"

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionWriteTime
//-----------------------------------------------------------------------------
DevIOIEPeraxActionWriteTime::DevIOIEPeraxActionWriteTime(
	DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest
	)
	: m_timeRequest(timeRequest)
	, m_active(FALSE)
{
}

std::string DevIOIEPeraxActionWriteTime::traceName() const
{
	return "writing time";
}

BOOL DevIOIEPeraxActionWriteTime::active()
{
	return m_active;
}

VOID DevIOIEPeraxActionWriteTime::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

VOID DevIOIEPeraxActionWriteTime::start(DevIOIEPeraxEquipment & equipment)
{
	//Verify that the equipment is connected to make transaction
	// Verifier que les conditions d'écriture sont remplies		
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if (m_timeRequest->usTypeIO != DEVIO_OUTPUT &&
		m_timeRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input");
		setState( DEVIO_ILLEGAL );
		return;
	}

	if (m_timeRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		m_timeRequest->usTypeIO == DEVIO_INPUT_OUTPUT)
	{
		// Un input/output périodique ne fait que du read
		setState( DEVIO_NO_BD_REFRESH );
		return;
	}

	// WRITE DATE TIME FOR P400XI

	// Créer la trame d'écriture de l'heure
	USHORT usErreur = sendUpdateTimeRequest(*this, equipment, m_timeRequest->sDayTime);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}
	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

USHORT DevIOIEPeraxActionWriteTime::sendUpdateTimeRequest(DevIOIEPeraxAction& action, DevIOIEPeraxEquipment& equipment, _DEVIO_DAY_TIME_VALUE& dt)
{
	// Créer la trame d'écriture de l'heure
	DEVIOIEDLLSENDRECEIVE sSend;
	action.setReqHeader(equipment, sSend);

	sSend.byModbusAddress = equipment.modbusAddress();   //Dynamic
	sSend.byModbusFunction = 16;

	// Starting addrees of modbus channel
	*(PUSHORT)&sSend.abyPDU[0] = 0x01;
	std::swap(sSend.abyPDU[0], sSend.abyPDU[1]);

	// Quanlity for write time in modbus address
	// assing quantity for the wrtie data in block address
	*(PUSHORT)&sSend.abyPDU[2] = 4;
	std::swap(sSend.abyPDU[2], sSend.abyPDU[3]);

	// Byte Count
	*(PUSHORT)&sSend.abyPDU[4] = 0x08;

	// set value of object dt in to PDU frame for request write data

	// Word1 for Day and Month     			
	*(PUSHORT)&sSend.abyPDU[5] = dt.usDay % 256;
	*(PUSHORT)&sSend.abyPDU[6] = dt.usMonth % 256;

	// Word2 for Hour and Minute
	*(PUSHORT)&sSend.abyPDU[7] = (dt.usYear - 2000) % 256;
	*(PUSHORT)&sSend.abyPDU[8] = dt.usHour % 256;

	// Word3 for Second and Minute
	*(PUSHORT)&sSend.abyPDU[9] = dt.usMinute % 256;
	*(PUSHORT)&sSend.abyPDU[10] = dt.usSecond % 256;

	// Word4 for NumWeekInYear and NumDayInWeek 
	*(PUSHORT)&sSend.abyPDU[11] = dt.usNumDayInWeek % 256;
	*(PUSHORT)&sSend.abyPDU[12] = 0;

	// Total In PDULen is 13. See the last 
	sSend.usPDULen = 13;

	// Envoyer la trame d'écriture de l'heure
	return DevIOIEPeraxInterface::global().getModbusDll((PSZ)equipment.channelInterface().c_str()).modbusDllFctSend(&sSend);
}

VOID DevIOIEPeraxActionWriteTime::processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK )
	{
		setState( pModbusEvent->sStatus.usEquipment );
		return;
	}

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & MODBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setState( DEVIO_NO_OK );
		return;
	}

	// Valider l'écriture
	setState( DEVIO_OK );
}

VOID DevIOIEPeraxActionWriteTime::setState(USHORT usState)
{
	m_timeRequest->usState = usState;
	DevIOGetTime( &m_timeRequest->sTime );
}
