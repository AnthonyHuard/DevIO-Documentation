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
#include "DevIOIENapbusActionWriteTime.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionWriteTime
//-----------------------------------------------------------------------------
DevIOIENapbusActionWriteTime::DevIOIENapbusActionWriteTime(
	DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest
	)
	: m_timeRequest(timeRequest)
	, m_active(FALSE)
{
}

BOOL DevIOIENapbusActionWriteTime::active()
{
	return m_active;
}

VOID DevIOIENapbusActionWriteTime::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

VOID DevIOIENapbusActionWriteTime::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions d'écriture sont remplies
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

	// Créer la trame d'écriture de l'heure
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctSpecial;

	// Code sous fonction spéciale
	sSend.abyPDU[ sSend.usPDULen++ ] = m_modbusFctWriteDate;

	// Longueur des données
	sSend.abyPDU[ sSend.usPDULen++ ] = m_napbusReqWriteDateSize;

	struct tm* ts = localtime((time_t*)&m_timeRequest->sDayTime.sTime.ulTimeT);
	// Date
	sSend.abyPDU[ sSend.usPDULen++ ] = ts->tm_year - 100;
	sSend.abyPDU[ sSend.usPDULen++ ] = ts->tm_mon + 1;
	sSend.abyPDU[ sSend.usPDULen++ ] = ts->tm_mday;
	sSend.abyPDU[ sSend.usPDULen++ ] = ts->tm_hour;
	sSend.abyPDU[ sSend.usPDULen++ ] = ts->tm_min;
	sSend.abyPDU[ sSend.usPDULen++ ] = ts->tm_sec;

	// Envoyer la trame d'écriture de l'heure
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		setState( usErreur );
		return;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIENapbusActionWriteTime::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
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

	// Valider l'écriture
	setState( DEVIO_OK );
}

VOID DevIOIENapbusActionWriteTime::setState(USHORT usState)
{
	m_timeRequest->usState = usState;
	DevIOGetTime( &m_timeRequest->sTime );
}
