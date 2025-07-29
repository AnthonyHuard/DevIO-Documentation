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

#include "DevIOKitTrace.h"

#include "DevIOIEPeraxAction.h"
#include "DevIOIEPeraxEquipments.h"
#include "DevIOIEPeraxInterface.h"

//-----------------------------------------------------------------------------
// class DevIOIEPeraxAction
//-----------------------------------------------------------------------------
DevIOIEPeraxAction::DevIOIEPeraxAction()
	: m_RID(0)
{
}

DevIOIEPeraxAction::~DevIOIEPeraxAction()
{
}

void DevIOIEPeraxAction::traceStart(DevIOIEPeraxEquipment & equipment) const
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Beginning %s")
		% equipment.equipmentAddress()
		% traceName();
}

void DevIOIEPeraxAction::traceEnd(DevIOIEPeraxEquipment & equipment) const
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Ending %s")
		% equipment.equipmentAddress()
		% traceName();
}

VOID DevIOIEPeraxAction::traceModbusError(PDEVIOIEDLLSENDRECEIVE pModbusEvent) const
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


PCSTR DevIOIEPeraxAction::modbusErrorText(BYTE errorCode)
{
	switch ( errorCode )
	{
		case UndefinedFunction:		return "Undefined function";
		case IncorrectAddress:		return "Incorrect address";
		case IncorrectData:			return "Incorrect data";
		case FrameTooLong:			return "Frame too long";
		case AccessDenied:			return "Access denied";
		case CompressionError:		return "Compression error";
		case IncorrectPassword:		return "Incorrect password";
		case ProgramPending:		return "Program pending";
		case DownloadingError:		return "Downloading error";
		case InputOutputError:		return "Input/output error";
		case IncorrectDate:			return "Incorrect date";
		case DataAlreadyExist:		return "Writing unauthorized (data already exist)";
		case OtherDataLinked:		return "Writing unauthorized (other data linked)";
		case StartTableDataMissing:	return "Writing unauthorized (start table data missing)";
		default:					return "Unknown modbus error";
	}
}

VOID DevIOIEPeraxAction::setReqHeader(
	const DevIOIEPeraxEquipment & equipment,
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
	sSend.ulControlFlag = equipment.socket();
}

VOID DevIOIEPeraxAction::setRid( DEVIOIEDLLSENDRECEIVE & sSend )
{
	sSend.pvApplicationId = (PVOID)m_RID;
}

//-----------------------------------------------------------------------------
// class DevIOIEPeraxScopedModbusLayerCleaner
//-----------------------------------------------------------------------------
DevIOIEPeraxScopedModbusLayerCleaner::DevIOIEPeraxScopedModbusLayerCleaner(
	BOOL & actionIsActive,
	DevIOIEPeraxEquipment & equipment
	)
	: m_actionIsActive(actionIsActive)
	, m_equipment(equipment)
{
}

DevIOIEPeraxScopedModbusLayerCleaner::~DevIOIEPeraxScopedModbusLayerCleaner()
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
		memset(&sCnx,0,sizeof(sCnx));
		sCnx.ulSocket = m_equipment.socket();
		sCnx.psEqCnx = &sIoCtrl;

		DevIOIEPeraxInterface::global().getModbusDll( (PSZ) m_equipment.channelInterface().c_str() ).modbusDllFctCnxDcnx(DEVIO_DISCNX, &sCnx);

		m_equipment.socket(0);
	}
}
