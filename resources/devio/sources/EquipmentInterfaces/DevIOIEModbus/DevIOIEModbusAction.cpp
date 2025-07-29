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

#include "DevIOIEModbusAction.h"
#include "DevIOIEModbusEquipments.h"
#include "DevIOIEModbusInterface.h"

//-----------------------------------------------------------------------------
// class DevIOIEModbusAction
//-----------------------------------------------------------------------------
DevIOIEModbusAction::DevIOIEModbusAction()
	: m_RID(0)
{
}

DevIOIEModbusAction::~DevIOIEModbusAction()
{
}

VOID DevIOIEModbusAction::traceModbusError(PDEVIOIEDLLSENDRECEIVE pModbusEvent) const
{
	// Le PDU a au moins 1 octet: Numéro de l'erreur
	if ( pModbusEvent->usPDULen < 1 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d)", pModbusEvent->usPDULen);
		return;
	}

	// Tracer l'erreur
	BYTE errorCode = pModbusEvent->abyPDU[0];
	DevIOScreenMsg(DEVIO_SCR_RED, "\n Modbus error (%d): %s", errorCode, modbusErrorText(errorCode));
}

PCSTR DevIOIEModbusAction::modbusErrorText(BYTE errorCode)
{
	switch ( errorCode )
	{
	case UndefinedFunction:		return "Undefined function";
	case IncorrectAddress:		return "Incorrect address";
	case IncorrectData:			return "Incorrect data";
	default:					return "Unknown modbus error";
	}
}

VOID DevIOIEModbusAction::setReqHeader(
	const DevIOIEModbusEquipment & equipment,
	DEVIOIEDLLSENDRECEIVE & sSend
	)
{
	memset( &sSend, 0, sizeof(sSend) );

	equipment.channelInterface().copy( (PSZ) sSend.aucChannelInterface, DEVIO_LEN_ADDRESS );
	equipment.channelAddress().copy( (PSZ) sSend.aucChannelAddress, DEVIO_LEN_ADDRESS );
	equipment.equipmentAddress().copy( (PSZ) sSend.aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );
	equipment.equipmentCallAddress().copy( (PSZ) sSend.aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS );
	equipment.equipmentParameters().copy( (PSZ) sSend.aucEquipmentParameters, DEVIO_LEN_PARAMETERS );

	sSend.pvApplicationId = (PVOID)m_RID;
	sSend.byPDUResponseSizeWaitFor = 0xFF;
	sSend.byModbusAddress = equipment.modbusAddress();
}

VOID DevIOIEModbusAction::setRid( DEVIOIEDLLSENDRECEIVE & sSend )
{
	sSend.pvApplicationId = (PVOID)m_RID;
}

//-----------------------------------------------------------------------------
// class DevIOIEModbusScopedModbusLayerCleaner
//-----------------------------------------------------------------------------
DevIOIEModbusScopedModbusLayerCleaner::DevIOIEModbusScopedModbusLayerCleaner(
	BOOL & actionIsActive,
	DevIOIEModbusEquipment & equipment
	)
	: m_actionIsActive(actionIsActive)
	, m_equipment(equipment)
{
}

DevIOIEModbusScopedModbusLayerCleaner::~DevIOIEModbusScopedModbusLayerCleaner()
{
	if ( !m_actionIsActive && !m_equipment.connected() )
	{
		// Déconnecter la couche basse modbus
		DEVIO_SRV_IOCTRL_EQUIPMENT sIoCtrl;
		memset( &sIoCtrl, 0, sizeof(sIoCtrl) );

		m_equipment.channelInterface().copy( (PSZ) sIoCtrl.sHeader.aucChannelInterface, DEVIO_NAME_LAYER );
		m_equipment.channelAddress().copy( (PSZ) sIoCtrl.sHeader.aucChannelAddress, DEVIO_LEN_ADDRESS );
		m_equipment.equipmentAddress().copy( (PSZ) sIoCtrl.sEquipment[0].aucAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );
		m_equipment.equipmentCallAddress().copy( (PSZ) sIoCtrl.sEquipment[0].aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS );
		m_equipment.equipmentParameters().copy( (PSZ) sIoCtrl.sEquipment[0].aucParameters, DEVIO_LEN_PARAMETERS );

		DEVIOIEDLLCNX sCnx;
		memset( &sCnx, 0, sizeof sCnx );
		sCnx.ulSocket = m_equipment.socket();
		sCnx.psEqCnx = &sIoCtrl;

		DevIOIEModbusInterface::global().m_modbusDllFctCnxDcnx(DEVIO_DISCNX, &sCnx);

		m_equipment.socket(0);
	}
}
