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

#include "DevIOIEModbusActionIncomingCall.h"
#include "DevIOIEModbusActionReadWriteData.h"
#include "DevIOIEModbusInterface.h"

#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIEModbusActionIncomingCall
//-----------------------------------------------------------------------------
DevIOIEModbusActionIncomingCall::DevIOIEModbusActionIncomingCall()
	: m_active(TRUE)
	, m_slaveConnected(TRUE)
	, m_tickCount(0)
{
	memset( &m_reply, 0, sizeof m_reply );
}

BOOL DevIOIEModbusActionIncomingCall::active()
{
	return m_active;
}

VOID DevIOIEModbusActionIncomingCall::start(DevIOIEModbusEquipment & equipment)
{
}

VOID DevIOIEModbusActionIncomingCall::processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	if ( equipment.equipmentAddress().empty() )
	{
		m_active = TRUE;
		m_request = *pModbusEvent;
	}
	else
	{
		m_active = FALSE;
		processConnectEvent( equipment, pModbusEvent );
	}
}

VOID DevIOIEModbusActionIncomingCall::processConnectEvent( DevIOIEModbusEquipment & equipment )
{
	processConnectEvent( equipment, &m_request );
}

VOID DevIOIEModbusActionIncomingCall::processConnectEvent( DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent )
{
	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usChannel != DEVIO_OK ) return;
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK ) return;

	if ( pModbusEvent->byModbusAddress != equipment.modbusAddress() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad modbus address %d", pModbusEvent->byModbusAddress);
		processUnsupportedRequest(equipment, pModbusEvent, IncorrectAddress);
		return;
	}

	switch ( pModbusEvent->byModbusFunction )
	{
	case 1:	// Read n coils
		processRequestReadMultipleBits( equipment, pModbusEvent, 'C' );
		break;

	case 2:	// Read n discrete inputs
		processRequestReadMultipleBits( equipment, pModbusEvent, 'D' );
		break;

	case 3:	// Read n holding registers
		processRequestReadMultipleWords( equipment, pModbusEvent, 'H' );
		break;

	case 4:	// Read n input registers
		processRequestReadMultipleWords( equipment, pModbusEvent, 'I' );
		break;

	case 5: // Write 1 bit
		processRequestWriteOneBit( equipment, pModbusEvent );
		break;

	case 6: // Write 1 word
		processRequestWriteOneWord( equipment, pModbusEvent );
		break;

	case 15: // Write n bits
		processRequestWriteMultipleBits( equipment, pModbusEvent );
		break;

	case 16: // Write n word
		processRequestWriteMultipleWords( equipment, pModbusEvent );
		break;

	default:
		processUnsupportedRequest( equipment, pModbusEvent, UndefinedFunction );
		break;
	}
}

VOID DevIOIEModbusActionIncomingCall::processRequestReadMultipleBits( DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent, CHAR mnemo )
{
	if ( pModbusEvent->usPDULen >= 4 )
	{
		USHORT usStartingAddress = *(PUSHORT)( &pModbusEvent->abyPDU[0] );
		std::swap( ((PUCHAR)&usStartingAddress)[0], ((PUCHAR)&usStartingAddress)[1] );

		if (equipment.baseOne() || DevIOIEModbusInterface::global().baseOne())
			usStartingAddress += 1;

		USHORT usQuantity = *(PUSHORT)( &pModbusEvent->abyPDU[2] );
		std::swap( ((PUCHAR)&usQuantity)[0], ((PUCHAR)&usQuantity)[1] );

		DEVIO_SRV_WRITE sSrvWrite;
		memset( &sSrvWrite, 0, sizeof sSrvWrite );
		sSrvWrite.sHeader.usAcces				= DEVIO_ASYNCHRONE;
		sSrvWrite.sHeader.sStatus.usEquipment	= DEVIO_OK;
		sSrvWrite.hEquipmentHandle				= DEVIO_NO_HANDLE;
		sSrvWrite.hBlocHandle					= DEVIO_NO_HANDLE;
		sSrvWrite.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
		sSrvWrite.usNumberOfData = 1;
		strcpy( (PSZ)sSrvWrite.aucEquipmentAddress, equipment.equipmentAddress().c_str() );
		//strcpy( (PSZ)sSrvWrite.aucEquipmentCallAddress, (PSZ)pModbusEvent->aucEquipmentCallAddress );

		m_dataType = DEVIO_DATA_BOOL;
		m_baseAddress = usStartingAddress;
		m_functionCode = pModbusEvent->byModbusFunction;

		for ( USHORT i = 0; i < usQuantity; ++i )
		{
			std::ostringstream os;
			os << mnemo << ( usStartingAddress + i );

			USHORT usValue = *(PUSHORT)( &pModbusEvent->abyPDU[ 5 + 2 * i ] );
			std::swap( ((PUCHAR)&usValue)[0], ((PUCHAR)&usValue)[1] );

			sSrvWrite.sObject[0].usState = DEVIO_OK;
			strcpy( (PSZ)sSrvWrite.sObject[0].aucAddress, os.str().c_str() );
			DevIOGetTime( &sSrvWrite.sObject[0].sTime );
			sSrvWrite.sObject[0].sValue.us = usValue;
			sSrvWrite.sObject[0].usType = DEVIO_DATA_BOOL;
			sSrvWrite.sObject[0].usTypeIO = DEVIO_OUTPUT;

			m_addressSet.insert( os.str() );

			sendUnsolicitedWrite( sSrvWrite );
		}

		// Créer la trame de réponse à la requête
		setReqHeader( equipment, m_reply );
		m_reply.byModbusFunction = pModbusEvent->byModbusFunction;
		m_reply.byModbusAddress = pModbusEvent->byModbusAddress;
		m_reply.ulControlFlag = pModbusEvent->ulControlFlag;

		memset( m_reply.abyPDU, 0, sizeof m_reply.abyPDU );
		m_reply.abyPDU[ 0 ] = ( ( usQuantity - 1 ) / 8 ) + 1;
		m_reply.usPDULen = 1 + m_reply.abyPDU[ 0 ];

		m_active = TRUE;
	}
	else
	{
		processUnsupportedRequest( equipment, pModbusEvent, IncorrectData );
	}
}

VOID DevIOIEModbusActionIncomingCall::processRequestReadMultipleWords( DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent, CHAR mnemo )
{
	if ( pModbusEvent->usPDULen >= 4 )
	{
		USHORT usStartingAddress = *(PUSHORT)( &pModbusEvent->abyPDU[0] );
		std::swap( ((PUCHAR)&usStartingAddress)[0], ((PUCHAR)&usStartingAddress)[1] );

		if (equipment.baseOne() || DevIOIEModbusInterface::global().baseOne())
			usStartingAddress += 1;

		USHORT usQuantity = *(PUSHORT)( &pModbusEvent->abyPDU[2] );
		std::swap( ((PUCHAR)&usQuantity)[0], ((PUCHAR)&usQuantity)[1] );

		DEVIO_SRV_WRITE sSrvWrite;
		memset( &sSrvWrite, 0, sizeof sSrvWrite );
		sSrvWrite.sHeader.usAcces				= DEVIO_ASYNCHRONE;
		sSrvWrite.sHeader.sStatus.usEquipment	= DEVIO_OK;
		sSrvWrite.hEquipmentHandle				= DEVIO_NO_HANDLE;
		sSrvWrite.hBlocHandle					= DEVIO_NO_HANDLE;
		sSrvWrite.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
		sSrvWrite.usNumberOfData = 1;
		strcpy( (PSZ)sSrvWrite.aucEquipmentAddress, equipment.equipmentAddress().c_str() );
		//strcpy( (PSZ)sSrvWrite.aucEquipmentCallAddress, (PSZ)pModbusEvent->aucEquipmentCallAddress );

		m_dataType = DEVIO_DATA_USHORT;
		m_baseAddress = usStartingAddress;
		m_functionCode = pModbusEvent->byModbusFunction;

		for ( USHORT i = 0; i < usQuantity; ++i )
		{
			std::ostringstream os;
			os << mnemo << ( usStartingAddress + i );

			USHORT usValue = *(PUSHORT)( &pModbusEvent->abyPDU[ 5 + 2 * i ] );
			std::swap( ((PUCHAR)&usValue)[0], ((PUCHAR)&usValue)[1] );

			sSrvWrite.sObject[0].usState = DEVIO_OK;
			strcpy( (PSZ)sSrvWrite.sObject[0].aucAddress, os.str().c_str() );
			DevIOGetTime( &sSrvWrite.sObject[0].sTime );
			sSrvWrite.sObject[0].sValue.us = usValue;
			sSrvWrite.sObject[0].usType = DEVIO_DATA_USHORT;
			sSrvWrite.sObject[0].usTypeIO = DEVIO_OUTPUT;

			m_addressSet.insert( os.str() );

			sendUnsolicitedWrite( sSrvWrite );
		}

		// Créer la trame de réponse à la requête
		setReqHeader( equipment, m_reply );
		m_reply.byModbusFunction = pModbusEvent->byModbusFunction;
		m_reply.byModbusAddress = pModbusEvent->byModbusAddress;
		m_reply.ulControlFlag = pModbusEvent->ulControlFlag;

		memset( m_reply.abyPDU, 0, sizeof m_reply.abyPDU );
		m_reply.abyPDU[ 0 ] = 2 * usQuantity;
		m_reply.usPDULen = 1 + m_reply.abyPDU[ 0 ];

		m_active = TRUE;
	}
	else
	{
		processUnsupportedRequest( equipment, pModbusEvent, IncorrectData );
	}
}

VOID DevIOIEModbusActionIncomingCall::processRequestWriteOneBit(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	if ( pModbusEvent->usPDULen >= 4 )
	{
		USHORT usStartingAddress = *(PUSHORT)( &pModbusEvent->abyPDU[0] );
		std::swap( ((PUCHAR)&usStartingAddress)[0], ((PUCHAR)&usStartingAddress)[1] );

		if (equipment.baseOne() || DevIOIEModbusInterface::global().baseOne())
			usStartingAddress += 1;

		std::ostringstream os;
		os << "C" << usStartingAddress;

		USHORT usValue = *(PUSHORT)( &pModbusEvent->abyPDU[2] );
		std::swap( ((PUCHAR)&usValue)[0], ((PUCHAR)&usValue)[1] );

		if ( usValue == 0 || usValue == 0xFF00 )
		{
			DEVIO_SRV_READ sSrvRead;
			memset( &sSrvRead, 0, sizeof(sSrvRead) );

			sSrvRead.sHeader.usAcces				= DEVIO_ASYNCHRONE;
			sSrvRead.sHeader.sStatus.usEquipment	= DEVIO_OK;
			sSrvRead.hEquipmentHandle				= DEVIO_NO_HANDLE;
			sSrvRead.hBlocHandle					= DEVIO_NO_HANDLE;
			sSrvRead.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
			sSrvRead.usNumberOfData = 1;
			strcpy( (PSZ)sSrvRead.aucEquipmentAddress, equipment.equipmentAddress().c_str() );
			//strcpy( (PSZ)sSrvRead.aucEquipmentCallAddress, (PSZ)pModbusEvent->aucEquipmentCallAddress );

			sSrvRead.sObject[0].usState = DEVIO_OK;
			strcpy( (PSZ)sSrvRead.sObject[0].aucAddress, os.str().c_str() );
			DevIOGetTime( &sSrvRead.sObject[0].sTime );
			sSrvRead.sObject[0].sValue.b = ( usValue == 0 ? FALSE : TRUE );
			sSrvRead.sObject[0].usType = DEVIO_DATA_BOOL;
			sSrvRead.sObject[0].usTypeIO = DEVIO_INPUT;

			sendUnsolicitedRead( sSrvRead );

			// Créer la trame de réponse à la requête
			setReqHeader( equipment, m_reply );
			m_reply.byModbusFunction = pModbusEvent->byModbusFunction;
			m_reply.byModbusAddress = pModbusEvent->byModbusAddress;
			m_reply.ulControlFlag = pModbusEvent->ulControlFlag;

			m_reply.usPDULen = 4;
			memcpy( m_reply.abyPDU, pModbusEvent->abyPDU, 4 );

			m_reply.ulControlFlag = equipment.socket();

			// Envoyer la trame de réponse à la requête
			DevIOIEModbusInterface::global().m_modbusDllFctSend( &m_reply );
		}
		else
		{
			processUnsupportedRequest( equipment, pModbusEvent, IncorrectData );
		}
	}
	else
	{
		processUnsupportedRequest( equipment, pModbusEvent, IncorrectData );
	}
}

VOID DevIOIEModbusActionIncomingCall::processRequestWriteOneWord(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	if ( pModbusEvent->usPDULen >= 4 )
	{
		USHORT usStartingAddress = *(PUSHORT)( &pModbusEvent->abyPDU[0] );
		std::swap( ((PUCHAR)&usStartingAddress)[0], ((PUCHAR)&usStartingAddress)[1] );

		if (equipment.baseOne() || DevIOIEModbusInterface::global().baseOne())
			usStartingAddress += 1;

		std::ostringstream os;
		os << "H" << usStartingAddress;

		USHORT usValue = *(PUSHORT)( &pModbusEvent->abyPDU[2] );
		std::swap( ((PUCHAR)&usValue)[0], ((PUCHAR)&usValue)[1] );

		DEVIO_SRV_READ sSrvRead;
		memset( &sSrvRead, 0, sizeof(sSrvRead) );

		sSrvRead.sHeader.usAcces				= DEVIO_ASYNCHRONE;
		sSrvRead.sHeader.sStatus.usEquipment	= DEVIO_OK;
		sSrvRead.hEquipmentHandle				= DEVIO_NO_HANDLE;
		sSrvRead.hBlocHandle					= DEVIO_NO_HANDLE;
		sSrvRead.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
		sSrvRead.usNumberOfData = 1;
		strcpy( (PSZ)sSrvRead.aucEquipmentAddress, equipment.equipmentAddress().c_str() );
		//strcpy( (PSZ)sSrvRead.aucEquipmentCallAddress, (PSZ)pModbusEvent->aucEquipmentCallAddress );

		sSrvRead.sObject[0].usState = DEVIO_OK;
		strcpy( (PSZ)sSrvRead.sObject[0].aucAddress, os.str().c_str() );
		DevIOGetTime( &sSrvRead.sObject[0].sTime );
		sSrvRead.sObject[0].sValue.us = usValue;
		sSrvRead.sObject[0].usType = DEVIO_DATA_USHORT;
		sSrvRead.sObject[0].usTypeIO = DEVIO_INPUT;

		sendUnsolicitedRead( sSrvRead );

		// Créer la trame de réponse à la requête
		setReqHeader( equipment, m_reply );
		m_reply.byModbusFunction = pModbusEvent->byModbusFunction;
		m_reply.byModbusAddress = pModbusEvent->byModbusAddress;
		m_reply.ulControlFlag = pModbusEvent->ulControlFlag;

		m_reply.usPDULen = 4;
		memcpy( m_reply.abyPDU, pModbusEvent->abyPDU, 4 );

		m_reply.ulControlFlag = equipment.socket();

		// Envoyer la trame de réponse à la requête
		DevIOIEModbusInterface::global().m_modbusDllFctSend( &m_reply );
	}
	else
	{
		processUnsupportedRequest( equipment, pModbusEvent, IncorrectData );
	}
}

VOID DevIOIEModbusActionIncomingCall::processRequestWriteMultipleBits(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	if ( pModbusEvent->usPDULen >= 5 )
	{
		USHORT usStartingAddress = *(PUSHORT)( &pModbusEvent->abyPDU[0] );
		std::swap( ((PUCHAR)&usStartingAddress)[0], ((PUCHAR)&usStartingAddress)[1] );

		if (equipment.baseOne() || DevIOIEModbusInterface::global().baseOne())
			usStartingAddress += 1;

		USHORT usQuantity = *(PUSHORT)( &pModbusEvent->abyPDU[2] );
		std::swap( ((PUCHAR)&usQuantity)[0], ((PUCHAR)&usQuantity)[1] );

		USHORT usNbBytes = pModbusEvent->abyPDU[4];

		if ( pModbusEvent->usPDULen >= 5 + usNbBytes && usNbBytes == ( usQuantity + 7 ) / 8 )
		{
			DEVIO_SRV_READ sSrvRead;
			memset( &sSrvRead, 0, sizeof sSrvRead );
			sSrvRead.sHeader.usAcces				= DEVIO_ASYNCHRONE;
			sSrvRead.sHeader.sStatus.usEquipment	= DEVIO_OK;
			sSrvRead.hEquipmentHandle				= DEVIO_NO_HANDLE;
			sSrvRead.hBlocHandle					= DEVIO_NO_HANDLE;
			sSrvRead.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
			sSrvRead.usNumberOfData = 1;
			strcpy( (PSZ)sSrvRead.aucEquipmentAddress, equipment.equipmentAddress().c_str() );
			//strcpy( (PSZ)sSrvRead.aucEquipmentCallAddress, (PSZ)pModbusEvent->aucEquipmentCallAddress );

			for ( USHORT i = 0; i < usQuantity; ++i )
			{
				std::ostringstream os;
				os << "C" << ( usStartingAddress + i );

				BYTE bValue = pModbusEvent->abyPDU[ 5 + ( i / 8 ) ];

				sSrvRead.sObject[0].usState = DEVIO_OK;
				strcpy( (PSZ)sSrvRead.sObject[0].aucAddress, os.str().c_str() );
				DevIOGetTime( &sSrvRead.sObject[0].sTime );
				sSrvRead.sObject[0].sValue.b = ( bValue & ( 1 << ( i % 8 ) ) ) ? TRUE : FALSE;
				sSrvRead.sObject[0].usType = DEVIO_DATA_BOOL;
				sSrvRead.sObject[0].usTypeIO = DEVIO_INPUT;

				sendUnsolicitedRead( sSrvRead );
			}

			// Créer la trame de réponse à la requête
			setReqHeader( equipment, m_reply );
			m_reply.byModbusFunction = pModbusEvent->byModbusFunction;
			m_reply.byModbusAddress = pModbusEvent->byModbusAddress;
			m_reply.ulControlFlag = pModbusEvent->ulControlFlag;

			m_reply.usPDULen = 4;
			memcpy( m_reply.abyPDU, pModbusEvent->abyPDU, 4 );

			m_reply.ulControlFlag = equipment.socket();

			// Envoyer la trame de réponse à la requête
			DevIOIEModbusInterface::global().m_modbusDllFctSend( &m_reply );
		}
		else
		{
			processUnsupportedRequest( equipment, pModbusEvent, IncorrectData );
		}
	}
	else
	{
		processUnsupportedRequest( equipment, pModbusEvent, IncorrectData );
	}
}

VOID DevIOIEModbusActionIncomingCall::processRequestWriteMultipleWords(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	if ( pModbusEvent->usPDULen >= 5 )
	{
		USHORT usStartingAddress = *(PUSHORT)( &pModbusEvent->abyPDU[0] );
		std::swap( ((PUCHAR)&usStartingAddress)[0], ((PUCHAR)&usStartingAddress)[1] );

		if (equipment.baseOne() || DevIOIEModbusInterface::global().baseOne())
			usStartingAddress += 1;

		USHORT usQuantity = *(PUSHORT)( &pModbusEvent->abyPDU[2] );
		std::swap( ((PUCHAR)&usQuantity)[0], ((PUCHAR)&usQuantity)[1] );

		USHORT usNbBytes = pModbusEvent->abyPDU[4];

		if ( pModbusEvent->usPDULen >= 5 + usNbBytes && usNbBytes == 2 * usQuantity )
		{
			DEVIO_SRV_READ sSrvRead;
			memset( &sSrvRead, 0, sizeof sSrvRead );
			sSrvRead.sHeader.usAcces				= DEVIO_ASYNCHRONE;
			sSrvRead.sHeader.sStatus.usEquipment	= DEVIO_OK;
			sSrvRead.hEquipmentHandle				= DEVIO_NO_HANDLE;
			sSrvRead.hBlocHandle					= DEVIO_NO_HANDLE;
			sSrvRead.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
			sSrvRead.usNumberOfData = 1;
			strcpy( (PSZ)sSrvRead.aucEquipmentAddress, equipment.equipmentAddress().c_str() );
			//strcpy( (PSZ)sSrvRead.aucEquipmentCallAddress, (PSZ)pModbusEvent->aucEquipmentCallAddress );

			for ( USHORT i = 0; i < usQuantity; ++i )
			{
				std::ostringstream os;
				os << "H" << ( usStartingAddress + i );

				USHORT usValue = *(PUSHORT)( &pModbusEvent->abyPDU[ 5 + 2 * i ] );
				std::swap( ((PUCHAR)&usValue)[0], ((PUCHAR)&usValue)[1] );

				sSrvRead.sObject[0].usState = DEVIO_OK;
				strcpy( (PSZ)sSrvRead.sObject[0].aucAddress, os.str().c_str() );
				DevIOGetTime( &sSrvRead.sObject[0].sTime );
				sSrvRead.sObject[0].sValue.us = usValue;
				sSrvRead.sObject[0].usType = DEVIO_DATA_USHORT;
				sSrvRead.sObject[0].usTypeIO = DEVIO_INPUT;

				sendUnsolicitedRead( sSrvRead );
			}

			// Créer la trame de réponse à la requête
			setReqHeader( equipment, m_reply );
			m_reply.byModbusFunction = pModbusEvent->byModbusFunction;
			m_reply.byModbusAddress = pModbusEvent->byModbusAddress;
			m_reply.ulControlFlag = pModbusEvent->ulControlFlag;

			m_reply.usPDULen = 4;
			memcpy( m_reply.abyPDU, pModbusEvent->abyPDU, 4 );

			m_reply.ulControlFlag = equipment.socket();

			// Envoyer la trame de réponse à la requête
			DevIOIEModbusInterface::global().m_modbusDllFctSend( &m_reply );
		}
		else
		{
			processUnsupportedRequest( equipment, pModbusEvent, IncorrectData );
		}
	}
	else
	{
		processUnsupportedRequest( equipment, pModbusEvent, IncorrectData );
	}
}

VOID DevIOIEModbusActionIncomingCall::processUnsupportedRequest(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent, ErrorCode errorCode)
{
	// Créer la trame de réponse à la requête inconnue
	setReqHeader(equipment, m_reply);
	m_reply.byModbusAddress = pModbusEvent->byModbusAddress;
	m_reply.byModbusFunction = pModbusEvent->byModbusFunction | MODBUS_ERROR_ON_FCT;

	// Numéro de l'erreur
	m_reply.abyPDU[ m_reply.usPDULen++ ] = errorCode;

	m_reply.ulControlFlag = equipment.socket();

	// Envoyer la trame de réponse à la 1ère étape de la connexion
	USHORT usErreur = DevIOIEModbusInterface::global().m_modbusDllFctSend(&m_reply);
	if ( usErreur != DEVIO_OK ) return;

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

BOOL DevIOIEModbusActionIncomingCall::assertAcknowledgment(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	if ( pModbusEvent->bModbusSlaveReponse ) return TRUE;

	DevIOScreenMsg(DEVIO_SCR_RED, "\n Unexpected unsolicited modbus event");
	processUnsupportedRequest(equipment, pModbusEvent, UndefinedFunction);

	return FALSE;
}

VOID DevIOIEModbusActionIncomingCall::setReqHeader(
	DevIOIEModbusEquipment & equipment,
	DEVIOIEDLLSENDRECEIVE & sSend
	)
{
	DevIOIEModbusAction::setReqHeader(equipment, sSend);
	sSend.bModbusProcessUnsollicitedData = TRUE;
	sSend.bModbusSlaveReponse = TRUE;
	sSend.byModbusAddress = m_byModbusAddress;
}

VOID DevIOIEModbusActionIncomingCall::sendUnsolicitedRead(DEVIO_SRV_READ & sSrvRead)
{
	USHORT usErreur = DevIOReqSendL(
		(PSZ) DevIOIEModbusInterface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		&sSrvRead,
		sizeof(DEVIO_SRV_READ),
		DEVIO_PRIORITY_MIDLE_HIGHT
		);

	DevIOScreenReq(DEVIO_RESPONSE, DEVIO_RID_UNSOLLICITED_READ, &sSrvRead);

	if ( usErreur != DEVIO_OK )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error %s in DevIOReqSendL",
			DevIOStatus2Text((e_DEVIO_Status) usErreur) );
	}
}

VOID DevIOIEModbusActionIncomingCall::sendUnsolicitedWrite(DEVIO_SRV_WRITE & sSrvWrite)
{
	USHORT usErreur = DevIOReqSendL(
		(PSZ) DevIOIEModbusInterface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_WRITE,
		&sSrvWrite,
		sizeof(DEVIO_SRV_WRITE),
		DEVIO_PRIORITY_MIDLE_HIGHT
		);

	if ( usErreur != DEVIO_OK )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error %s in DevIOReqSendL",
			DevIOStatus2Text((e_DEVIO_Status) usErreur) );
	}
}

bool DevIOIEModbusActionIncomingCall::incomingData( PDEVIO_SRV_READWRITE readWriteRequest, bool baseOne, ULONG socket )
{
	bool res = false;
	if ( readWriteRequest->sObject[0].usType == m_dataType )
	{
		AddressSetIterator it = m_addressSet.find( (char *)readWriteRequest->sObject[0].aucAddress );
		if ( it != m_addressSet.end() )
		{
			UCHAR ucFunctionCode;
			USHORT usStartingAddress, usQuantity = -1;
			BOOL addressOk = FALSE;

			addressOk = DevIOIEModbusActionReadWriteData::decodeAddress( readWriteRequest->sObject[0].aucAddress, true,
										ucFunctionCode, usStartingAddress, usQuantity );

			if (baseOne)
				usStartingAddress -= 1;

			if ( readWriteRequest->sObject[0].usType == DEVIO_DATA_USHORT )
			{
				*(PUSHORT)&m_reply.abyPDU[ 1 + 2 * ( usStartingAddress - m_baseAddress ) ] = readWriteRequest->sObject[0].sValue.us;

				std::swap( m_reply.abyPDU[ 1 + 2 * ( usStartingAddress - m_baseAddress ) ],
							m_reply.abyPDU[ 2 + 2 * ( usStartingAddress - m_baseAddress ) ] );
			}
			else if ( readWriteRequest->sObject[0].usType == DEVIO_DATA_BOOL )
			{
				// La trame a ete mise à zero. Il n'est nécessaire que de positionner les bits à un.
				if ( readWriteRequest->sObject[0].sValue.b )
				{
					USHORT usDelta = usStartingAddress - m_baseAddress;
					m_reply.abyPDU[ 1 + usDelta / 8 ] |= ( 1 << ( usDelta % 8 ) );
				}
			}

			m_addressSet.erase( it );

			if ( m_addressSet.empty() )
			{
				m_reply.ulControlFlag = socket;

				// Envoyer la trame de réponse à la requête
				DevIOIEModbusInterface::global().m_modbusDllFctSend( &m_reply );
				m_active = FALSE;
				res = true;
			}
		}
	}

	return res;
}

VOID DevIOIEModbusActionIncomingCall::processTimerEvent( DevIOIEModbusEquipment & equipment )
{
	if ( ++m_tickCount > ( equipment.timeout() * 2 + 999 ) / 1000 )
		m_active = FALSE;
}
