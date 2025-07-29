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

#include "DevIOIEModbusActionConnect.h"
#include "DevIOIEModbusEquipments.h"
#include "DevIOIEModbusInterface.h"

//-----------------------------------------------------------------------------
// class DevIOIEModbusActionConnect
//-----------------------------------------------------------------------------
DevIOIEModbusActionConnect::DevIOIEModbusActionConnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
	USHORT usEquipmentIndex
	)
	: m_connectRequest(connectRequest)
	, m_usEquipmentIndex(usEquipmentIndex)
	, m_active(FALSE)
	, m_modbusLayerConnected(FALSE)
{
}

BOOL DevIOIEModbusActionConnect::active()
{
	return m_active;
}

VOID DevIOIEModbusActionConnect::start(DevIOIEModbusEquipment & equipment)
{
	// Verifier que les conditions de connexion sont remplies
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

	// Maj des paramètres de l'équipement
	if ( !equipment.equipmentParameters( m_connectRequest.data() ) )
	{
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	equipment.setTimeout( m_connectRequest->sEquipment[m_usEquipmentIndex].ulTimeOut );

	// Connecter la couche basse modbus
	DEVIOIEDLLCNX sCnx;
	memset( &sCnx, 0, sizeof sCnx );
	sCnx.ulSocket = equipment.socket();
	sCnx.psEqCnx = m_connectRequest.data();

	USHORT usErreur = DevIOIEModbusInterface::global().m_modbusDllFctCnxDcnx(DEVIO_CNX, &sCnx);
	if ( usErreur != DEVIO_OK )
	{
		// m_modbusDllFctCnxDcnx met à jour le status de l'équipement
		return;
	}

	// Si l'équipement est en cours de connection entrante
	if ( equipment.incomingConnection() && equipment.connected() )
	{
		// Indiquer que l'équipement est connecté
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		equipment.connected(TRUE);
		return;
	}

	// modbusLayerCleaner est chargé de déconnecter la couche basse modbus en cas d'erreur
	DevIOIEModbusScopedModbusLayerCleaner modbusLayerCleaner(m_active, equipment);

	// Indiquer que l'équipement est connecté
	m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	equipment.connected(TRUE);
}

VOID DevIOIEModbusActionConnect::processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Rien, pas d'action vers l'équipement
}
