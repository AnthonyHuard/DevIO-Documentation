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

#include "DevIOIEModbusActionDisconnect.h"
#include "DevIOIEModbusEquipments.h"
#include "DevIOIEModbusInterface.h"

//-----------------------------------------------------------------------------
// class DevIOIEModbusActionDisconnect
//-----------------------------------------------------------------------------
DevIOIEModbusActionDisconnect::DevIOIEModbusActionDisconnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
	USHORT usEquipmentIndex
	)
	: m_connectRequest(connectRequest)
	, m_usEquipmentIndex(usEquipmentIndex)
	, m_active(FALSE)
{
}

BOOL DevIOIEModbusActionDisconnect::active()
{
	return m_active;
}

VOID DevIOIEModbusActionDisconnect::start(DevIOIEModbusEquipment & equipment)
{
	// Verifier que les conditions de déconnexion sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment already disconnected");
		if ( m_connectRequest.valid() )
			m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	// modbusLayerCleaner est chargé de déconnecter la couche basse modbus en cas d'erreur
	DevIOIEModbusScopedModbusLayerCleaner modbusLayerCleaner(m_active, equipment);

	// Indiquer que l'équipement est déconnecté
	if ( m_connectRequest.valid() )
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	equipment.connected(FALSE);
}

VOID DevIOIEModbusActionDisconnect::processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Rien, pas d'action vers l'équipement
}
