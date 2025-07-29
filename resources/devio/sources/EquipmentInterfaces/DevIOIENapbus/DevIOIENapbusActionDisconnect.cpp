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
#include "DevIOIENapbusActionDisconnect.h"
#include "DevIOIENapbusEquipments.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionDisconnect
//-----------------------------------------------------------------------------
DevIOIENapbusActionDisconnect::DevIOIENapbusActionDisconnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
	)
	: m_connectRequest(connectRequest)
	, m_active(FALSE)
{
}

BOOL DevIOIENapbusActionDisconnect::active()
{
	return m_active;
}

VOID DevIOIENapbusActionDisconnect::clean()
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

VOID DevIOIENapbusActionDisconnect::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions de déconnexion sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment already disconnected");
		if ( m_connectRequest.valid() )
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}
	else if (equipment.disconnectOnMaxEchanges())
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment has already lost connection");
		if ( m_connectRequest.valid() )
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		equipment.connected(FALSE);
		return;
	}

	// modbusLayerCleaner est chargé de déconnecter la couche basse modbus en cas d'erreur
	DevIOIENapbusScopedModbusLayerCleaner modbusLayerCleaner(m_active, equipment);

	if (m_connectRequest.valid() &&
		m_connectRequest->sIoCtrl.usFunction == DEVIO_DCNX_UNSOLLICITED )
	{
		// L'équipement s'est déconnecté tout seul.
		// Indiquer que l'équipement est déconnecté
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		equipment.connected(FALSE);
		return;
	}

	// Créer la trame de déconnexion logique
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctLogicalDisconnection;

	sSend.usPDULen = 0;

	// Envoyer la trame de déconnexion logique
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		// Indiquer que l'équipement est déconnecté
		if ( m_connectRequest.valid() )
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		equipment.connected(FALSE);
		return;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIENapbusActionDisconnect::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// On est déconnecté dans tous les cas
	if ( m_connectRequest.valid() )
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	equipment.connected(FALSE);
	m_active = FALSE;

	// modbusLayerCleaner est chargé de déconnecter la couche basse modbus
	DevIOIENapbusScopedModbusLayerCleaner modbusLayerCleaner(m_active, equipment);

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK ) return;

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & NAPBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		return;
	}

	// Le PDU a au moins 1 octet de CodC
	if ( pModbusEvent->usPDULen < 1 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d)", pModbusEvent->usPDULen);
		return;
	}

	// Verifier le CodC
	if ( pModbusEvent->abyPDU[0] != Disconnected )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad CodC (%d)", pModbusEvent->abyPDU[0]);
		return;
	}
}
