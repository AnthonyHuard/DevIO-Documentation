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

#include "DevIOIEModbusActionWriteData.h"
#include "DevIOIEModbusEquipments.h"
#include "DevIOIEModbusInterface.h"
//#include "DevIOIEModbusPduValue.h"

//-----------------------------------------------------------------------------
// class DevIOIEModbusActionWriteData
//-----------------------------------------------------------------------------
DevIOIEModbusActionWriteData::DevIOIEModbusActionWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: DevIOIEModbusActionReadWriteData(readWriteRequest)
{
}

VOID DevIOIEModbusActionWriteData::start(DevIOIEModbusEquipment & equipment)
{
	// Verifier que les conditions d'écriture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setAllDataState( DEVIO_MAX_ECHANGES );
		return;
	}

	if (equipment.wantToDisconnect())
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): waiting for disconnection - Action cancelled", equipment.equipmentAddress().c_str());
		setAllDataState( DEVIO_MAX_ECHANGES );
		return;
	}

	if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
		( ( m_readWriteRequest->aucBlocAddress[0] != '\0' &&
			 m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT ) ||
			( m_readWriteRequest->aucBlocAddress[0] == '\0' &&
				m_readWriteRequest->usNumberOfData >= 1 &&
				m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT ) ) )
	{
		for ( USHORT i = 0; i < m_readWriteRequest->usNumberOfData; ++i )
		{
			m_readWriteRequest->sObject[i].usState = DEVIO_NO_BD_REFRESH;
		}
		setAllDataState( DEVIO_OK );
		return;
	}

	// Créer la trame d'écriture de table de données
	DEVIOIEDLLSENDRECEIVE sSend;
	setReqHeader(equipment, sSend);

	UCHAR ucFunctionCode;
	USHORT usStartingAddress, usQuantity = -1;
	BOOL addressOk = FALSE;
	USHORT usErreur;

	if ( m_readWriteRequest->aucBlocAddress[0] == '\0' &&
		 m_readWriteRequest->usNumberOfData == 1 &&
		 (	m_readWriteRequest->sObject[0].usTypeIO == DEVIO_OUTPUT ||
			m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT ) )
	{
		if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
			m_readWriteRequest->sObject[0].usTypeIO == DEVIO_INPUT_OUTPUT )
		{
			// Un input/output périodique ne fait que du read
			setAllDataState( DEVIO_NO_BD_REFRESH );
			return;
		}

		// Lecture de variables isolées -> fonctions 5, 6
		addressOk = decodeAddress( m_readWriteRequest->sObject[0].aucAddress, false,
									ucFunctionCode, usStartingAddress, usQuantity );
		if ( addressOk && usQuantity == (USHORT)-1 )
			usQuantity = 1;
		else
			addressOk = FALSE;

		if ( ( ucFunctionCode != 5 || 
				m_readWriteRequest->sObject[0].usType != DEVIO_DATA_BOOL ) &&
				( ucFunctionCode != 6 ||
				( m_readWriteRequest->sObject[0].usType != DEVIO_DATA_SHORT &&
					m_readWriteRequest->sObject[0].usType != DEVIO_DATA_USHORT ) ) )
		{
			// si fct=5 => type=BOOL
			//  ou fct=6 => type=SHORT ou USHORT
			addressOk = FALSE;
		}

		if (equipment.baseOne() || DevIOIEModbusInterface::global().baseOne())
		{
			if (usStartingAddress == 0)
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Illegal null base address for -ONE");
				setAllDataState( DEVIO_BAD_CONFIG );
				return;
			}
			else
				usStartingAddress -= 1;
		}

		if ( addressOk )
		{
			// Trame standard
			sSend.byModbusAddress = equipment.modbusAddress();
			sSend.byModbusFunction = ucFunctionCode;

			*(PUSHORT)&sSend.abyPDU[0] = usStartingAddress;
			std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

			if ( ucFunctionCode == 5 )
			{
				sSend.abyPDU[2] = ( m_readWriteRequest->sObject[0].sValue.b ? 0xFF : 0 );
				sSend.abyPDU[3] = 0;
			}
			else
			{
				*(PUSHORT)&sSend.abyPDU[2] = m_readWriteRequest->sObject[0].sValue.us;
				std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );
			}
			sSend.usPDULen = 4;
		}
	}
	else if ( m_readWriteRequest->aucBlocAddress[0] != '\0' &&
			m_readWriteRequest->usNumberOfData == 1 &&
			strstr( (PSZ)m_readWriteRequest->aucBlocParameters, "-SINGLEWRITE" ) != 0 &&
			( m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT ||
				m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT ) )
	{
		if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
			m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT )
		{
			// Un input/output périodique ne fait que du read
			setAllDataState( DEVIO_NO_BD_REFRESH );
			return;
		}

		// Lecture de bloc -> fonctions 15, 16
		addressOk = decodeAddressSW( m_readWriteRequest->aucBlocAddress, m_readWriteRequest->sObject[0].aucAddress, m_readWriteRequest->sObject[0].usType,
									ucFunctionCode, usStartingAddress, usQuantity );

		if (equipment.baseOne() || DevIOIEModbusInterface::global().baseOne())
		{
			if (usStartingAddress == 0)
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Illegal null base address for -ONE");
				setAllDataState( DEVIO_BAD_CONFIG );
				return;
			}
			else
				usStartingAddress -= 1;
		}

		if ( addressOk )
		{
			addressOk = encodeDataPdu( equipment, 0, sSend, ucFunctionCode, usStartingAddress, usQuantity );
		}
	}
	else if ( m_readWriteRequest->aucBlocAddress[0] != '\0' &&
			m_readWriteRequest->usNumberOfData >= 1 &&
			( m_readWriteRequest->usBlocTypeIO == DEVIO_OUTPUT ||
				m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT ) )
	{
		if ( m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
			m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT )
		{
			// Un input/output périodique ne fait que du read
			setAllDataState( DEVIO_NO_BD_REFRESH );
			return;
		}

		// Lecture de bloc -> fonctions 15, 16
		addressOk = decodeAddress( m_readWriteRequest->aucBlocAddress, false,
									ucFunctionCode, usStartingAddress, usQuantity );

		if (equipment.baseOne() || DevIOIEModbusInterface::global().baseOne())
		{
			if (ucFunctionCode == 8)
				;
			else if (usStartingAddress == 0)
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Illegal null base address for -ONE");
				setAllDataState( DEVIO_BAD_CONFIG );
				return;
			}
			else
				usStartingAddress -= 1;
		}

		if ( addressOk )
		{
			sSend.byModbusFunction = ucFunctionCode;

			*(PUSHORT)&sSend.abyPDU[0] = usStartingAddress;
			std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

			USHORT usHeaderSize = 5;
			if (ucFunctionCode == 8)
				usHeaderSize = 2;
			else
			{
				*(PUSHORT)&sSend.abyPDU[2] = usQuantity;
				std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );
			}

			USHORT usLenDataPdu;
			usErreur = DevIOPDUCommonEncoding(	DEVIO_PDU_MOTOROLA_CODING,
												DEVIO_MAX_IOTYPE,
												m_readWriteRequest.data(),
												m_modbusDataMaxPDUSize - usHeaderSize,
												&sSend.abyPDU[usHeaderSize],
												&usLenDataPdu );

			if (ucFunctionCode != 8)
				sSend.abyPDU[4] = (BYTE)usLenDataPdu;
			sSend.usPDULen = usLenDataPdu + usHeaderSize;
		}
	}
	else
	{
		// Erreur BAD_CONFIG
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input");
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}

	if ( addressOk )
	{
		sSend.ulControlFlag = equipment.socket();

		// Envoyer la trame d'écriture de table de données
		usErreur = DevIOIEModbusInterface::global().m_modbusDllFctSend(&sSend);
		if ( usErreur != DEVIO_OK )
		{
			setAllDataState( usErreur );
			return;
		}

		// Indiquer que l'action n'est pas terminée
		m_active = TRUE;
	}

	if ( !m_active )
	{
		setAllDataState( DEVIO_BAD_CONFIG );
		m_active = FALSE;
	}
}

VOID DevIOIEModbusActionWriteData::processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK )
	{
		setAllDataState( pModbusEvent->sStatus.usEquipment );
		return;
	}

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & MODBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setAllDataState( DEVIO_NO_OK );
		return;
	}

	// Valider l'écriture
	setAllDataState( DEVIO_OK );
}

bool DevIOIEModbusActionWriteData::encodeDataPdu(const DevIOIEModbusEquipment & equipment, USHORT usDataIndex, DEVIOIEDLLSENDRECEIVE & sSend, UCHAR functionCode, USHORT startingAddress, USHORT quantity)
{
	union {
		double theDouble;
		unsigned short theShortArray[4];
		unsigned long theLongArray[2];
	} convertBuffer;

	convertBuffer.theLongArray[0] = 0;
	convertBuffer.theLongArray[1] = 0;

	sSend.byModbusAddress = equipment.modbusAddress();
	if (functionCode == 15)
	{
		sSend.byModbusFunction = 5;

		*(PUSHORT)&sSend.abyPDU[0] = startingAddress;
		std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

		sSend.abyPDU[2] = ( m_readWriteRequest->sObject[usDataIndex].sValue.b ? 0xFF : 0 );
		sSend.abyPDU[3] = 0;
		sSend.usPDULen = 4;
	}
	else if (quantity == 1)
	{
		sSend.byModbusFunction = 6;

		*(PUSHORT)&sSend.abyPDU[0] = startingAddress;
		std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

		*(PUSHORT)&sSend.abyPDU[2] = m_readWriteRequest->sObject[usDataIndex].sValue.us;
		std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );
		sSend.usPDULen = 4;
	}
	else
	{
		sSend.byModbusFunction = 16;

		*(PUSHORT)&sSend.abyPDU[0] = startingAddress;
		std::swap( sSend.abyPDU[0], sSend.abyPDU[1] );

		*(PUSHORT)&sSend.abyPDU[2] = quantity;
		std::swap( sSend.abyPDU[2], sSend.abyPDU[3] );

		if (quantity == 2)
		{
			convertBuffer.theLongArray[0] = m_readWriteRequest->sObject[usDataIndex].sValue.ul;
			if (strstr((PSZ)m_readWriteRequest->sObject[usDataIndex].aucParameters, "MOTO") != 0)
				std::swap( convertBuffer.theShortArray[0], convertBuffer.theShortArray[1] );

			*(PUSHORT)&sSend.abyPDU[5] = convertBuffer.theShortArray[0];
			std::swap( sSend.abyPDU[5], sSend.abyPDU[6] );

			*(PUSHORT)&sSend.abyPDU[7] = convertBuffer.theShortArray[1];
			std::swap( sSend.abyPDU[7], sSend.abyPDU[8] );
		}
		else
		{
			convertBuffer.theDouble = m_readWriteRequest->sObject[usDataIndex].sValue.d;
			if (strstr((PSZ)m_readWriteRequest->sObject[usDataIndex].aucParameters, "MOTO") != 0)
			{
				std::swap( convertBuffer.theLongArray[0], convertBuffer.theLongArray[1] );
				std::swap( convertBuffer.theShortArray[0], convertBuffer.theShortArray[1] );
				std::swap( convertBuffer.theShortArray[2], convertBuffer.theShortArray[3] );
			}

			*(PUSHORT)&sSend.abyPDU[5] = convertBuffer.theShortArray[0];
			std::swap( sSend.abyPDU[5], sSend.abyPDU[6] );

			*(PUSHORT)&sSend.abyPDU[7] = convertBuffer.theShortArray[1];
			std::swap( sSend.abyPDU[7], sSend.abyPDU[8] );

			*(PUSHORT)&sSend.abyPDU[9] = convertBuffer.theShortArray[2];
			std::swap( sSend.abyPDU[9], sSend.abyPDU[10] );

			*(PUSHORT)&sSend.abyPDU[11] = convertBuffer.theShortArray[3];
			std::swap( sSend.abyPDU[11], sSend.abyPDU[12] );
		}

		sSend.abyPDU[4] = (BYTE)quantity * 2;
		sSend.usPDULen = quantity * 2 + 5;
	}

	return true;
}
