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

#include "DevIOIENapbusAction.h"
#include "DevIOIENapbusEquipments.h"
#include "DevIOIENapbusInterface.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusAction
//-----------------------------------------------------------------------------
const char * DevIOIENapbusAction::m_UnsolicitedAlarmHistoAddress = "UnsolicitedAlarm";

DevIOIENapbusAction::DevIOIENapbusAction()
{
}

DevIOIENapbusAction::~DevIOIENapbusAction()
{
}

VOID DevIOIENapbusAction::traceModbusError(PDevIOIENapbusSendReceive pModbusEvent) const
{
	// Le PDU a au moins 1 octet: Numéro de l'erreur
	if ( pModbusEvent->usPDULen < 1 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d)", pModbusEvent->usPDULen);
		return;
	}

	// Tracer l'erreur
	BYTE errorCode = pModbusEvent->abyPDU[0];
	DevIOScreenMsg(DEVIO_SCR_RED, "\n Napbus error (%d): %s", errorCode, modbusErrorText(errorCode));
}

PCSTR DevIOIENapbusAction::modbusErrorText(BYTE errorCode)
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

VOID DevIOIENapbusAction::setReqHeader(
	const DevIOIENapbusEquipment & equipment,
	DevIOIENapbusSendReceive & sSend
	)
{
	memset( &sSend, 0, sizeof(sSend) );

	equipment.channelInterface().copy( (PSZ) sSend.aucChannelInterface, DEVIO_LEN_ADDRESS );
	equipment.channelAddress().copy( (PSZ) sSend.aucChannelAddress, DEVIO_LEN_ADDRESS );
	equipment.equipmentAddress().copy( (PSZ) sSend.aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );
	equipment.equipmentCallAddress().copy( (PSZ) sSend.aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS );
	equipment.equipmentParameters().copy( (PSZ) sSend.aucEquipmentParameters, DEVIO_LEN_PARAMETERS );

	sSend.ulResponseTimeout = equipment.responseTimeout();
	sSend.ulEndFrameTimeout = equipment.endFrameTimeout();
	sSend.ulEndFrameRetry = equipment.endFrameRetry();
	sSend.usMaxRetry = equipment.maxRetry();

	sSend.byModbusAddress = equipment.modbusAddress();
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusScopedModbusLayerCleaner
//-----------------------------------------------------------------------------
DevIOIENapbusScopedModbusLayerCleaner::DevIOIENapbusScopedModbusLayerCleaner(
	BOOL & actionIsActive,
	DevIOIENapbusEquipment & equipment
	)
	: m_actionIsActive(actionIsActive)
	, m_equipment(equipment)
{
}

DevIOIENapbusScopedModbusLayerCleaner::~DevIOIENapbusScopedModbusLayerCleaner()
{
	if ( !m_actionIsActive && !m_equipment.connected() )
	{
		m_equipment.disconnectFromModbusLayer();
	}
}
