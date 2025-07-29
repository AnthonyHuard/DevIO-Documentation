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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusActionReadTime.h"
#include "DevIOIENapbusHorodate.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionReadTime
//-----------------------------------------------------------------------------
DevIOIENapbusActionReadTime::DevIOIENapbusActionReadTime(
	DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest
	)
	: m_timeRequest(timeRequest)
	, m_active(FALSE)
{
}

BOOL DevIOIENapbusActionReadTime::active()
{
	return m_active;
}

VOID DevIOIENapbusActionReadTime::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

VOID DevIOIENapbusActionReadTime::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions de lecture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}
	else if (equipment.disconnectOnMaxEchanges())
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment has already lost connection");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if (m_timeRequest->usTypeIO != DEVIO_INPUT &&
		m_timeRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input");
		setState( DEVIO_ILLEGAL );
		return;
	}

	// Créer la trame de lecture de l'heure
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctSpecial;

	// Code sous fonction spéciale
	sSend.abyPDU[ sSend.usPDULen++ ] = m_modbusFctReadDate;

	// Envoyer la trame de lecture de l'heure
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIENapbusActionReadTime::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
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
	if ( pModbusEvent->byModbusFunction & NAPBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setState( DEVIO_NO_OK );
		return;
	}

	// Lire l'heure
	if ( pModbusEvent->usPDULen < m_napbusAnsReadDateSize )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d)", pModbusEvent->usPDULen);
		setState( DEVIO_NO_OK );
		return;
	}

	DevIOIENapbusHorodate horodate;

	USHORT usErreur = horodate.decode( &pModbusEvent->abyPDU[1], &pModbusEvent->abyPDU[pModbusEvent->usPDULen] );
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	m_timeRequest->sDayTime.sTime			= horodate;
	m_timeRequest->sDayTime.usYear			= pModbusEvent->abyPDU[1] + 2000;
	m_timeRequest->sDayTime.usMonth			= pModbusEvent->abyPDU[2];
	m_timeRequest->sDayTime.usDay			= pModbusEvent->abyPDU[3];
	m_timeRequest->sDayTime.usHour			= pModbusEvent->abyPDU[4];
	m_timeRequest->sDayTime.usMinute		= pModbusEvent->abyPDU[5];
	m_timeRequest->sDayTime.usSecond		= pModbusEvent->abyPDU[6];
	m_timeRequest->sDayTime.usNumDayInWeek	= 0;
	m_timeRequest->sDayTime.usNumWeekInYear	= 0;

	setState( DEVIO_OK );
}

VOID DevIOIENapbusActionReadTime::setState(USHORT usState)
{
	m_timeRequest->usState = usState;
	DevIOGetTime( &m_timeRequest->sTime );
}
