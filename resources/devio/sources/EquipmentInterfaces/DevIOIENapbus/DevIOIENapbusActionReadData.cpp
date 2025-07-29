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
   #pragma warning( disable : 4786 4503 4275 4251 )
#endif

#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusActionReadData.h"
#include "DevIOIENapbusEquipments.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionReadData
//-----------------------------------------------------------------------------
DevIOIENapbusActionReadData::DevIOIENapbusActionReadData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: DevIOIENapbusActionReadWriteData(readWriteRequest)
{
}

VOID DevIOIENapbusActionReadData::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions de lecture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}
	else if (equipment.disconnectOnMaxEchanges())
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment has already lost connection");
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if (m_readWriteRequest->aucBlocAddress[0] != '\0' &&
		m_readWriteRequest->usBlocTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->usBlocTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input");
		setAllDataState( DEVIO_ILLEGAL );
		return;
	}

	// Créer la trame de lecture de table de données
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);

	// Type de trame
	if ( equipment.extendedFrameSupported() )
	{
		// Trame étendue
		sSend.byModbusFunction = m_modbusFctExtendedFrame;

		// Longueur totale de la trame (début)
		sSend.usPDULen += sizeof(USHORT);

		// Numéro de référence de la trame
		reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = equipment.getNewExtendedFrameIndex();
		sSend.usPDULen += sizeof(USHORT);

		// Taille maxi de la trame de retour
		reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = maxFrameSize(equipment);
		sSend.usPDULen += sizeof(USHORT);

		// 2 octets réservé
		sSend.usPDULen += 2;

		// Code sous fonction trame étendue
		sSend.abyPDU[ sSend.usPDULen++ ] = m_modbusFctReadTableExt;
	}
	else
	{
		// Trame standard
		sSend.byModbusFunction = m_modbusFctReadTableStd;
	}

	// Mode
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;

	// Option
	sSend.abyPDU[ sSend.usPDULen++ ] = m_napbusOptionNbBytes;

	// Numéro de table
	if ( !setReqTableNumber(equipment, sSend) ) return;

	if ( !equipment.extendedFrameSupported() )
	{
		// Nombre d'octets dans la partie variable de la requête (début)
		sSend.usPDULen++;
	}

	// Pour chaque bloc requête
	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if (m_readWriteRequest->sObject[usDataIndex].usTypeIO != DEVIO_INPUT &&
			m_readWriteRequest->sObject[usDataIndex].usTypeIO != DEVIO_INPUT_OUTPUT)
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input for data #%d", usDataIndex);
			setAllDataState( DEVIO_ILLEGAL );
			return;
		}

		// Numéro de Ligne, Numéro de Colonne, et Nombre de variables dans le bloc requête
		if ( !setReqDataAddress( equipment, usDataIndex, sSend, equipment.extendedFrameSupported() ) )
		{
			return;
		}
	}

	if ( equipment.extendedFrameSupported() )
	{
		// Longueur totale de la trame (fin)
		reinterpret_cast<USHORT &>( sSend.abyPDU[ m_napbusReqExtFullLengthOffset ] )
			= sSend.usPDULen + m_napbusReqExtHeaderSize;
	}
	else
	{
		// Nombre d'octets dans la partie variable de la requête (fin)
		sSend.abyPDU[ m_napbusReqStdAllDataLengthOffset ] = sSend.usPDULen - m_napbusReqStdHeaderSize;
	}

	// Envoyer la trame de lecture de table de données
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		setAllDataState( usErreur );
		if ( m_skipAlarmAcknowledgeOnError ) equipment.setSkipAlarmAcknowledge();
		return;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIENapbusActionReadData::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK )
	{
		setAllDataState( pModbusEvent->sStatus.usEquipment );
		if ( m_skipAlarmAcknowledgeOnError ) equipment.setSkipAlarmAcknowledge();
		return;
	}

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & NAPBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setAllDataState( DEVIO_NO_OK );
		if ( m_skipAlarmAcknowledgeOnError ) equipment.setSkipAlarmAcknowledge();
		return;
	}

	USHORT pduIndex = 0;

	if ( equipment.extendedFrameSupported() )
	{
		// Lire (ignorer) la longueur totale et la référence de la trame
		pduIndex += sizeof(USHORT) + sizeof(USHORT);
	}
	else
	{
		// Lire (ignorer) le nombre d'octets de la partie variable de la réponse
		pduIndex++;
	}

	if ( pduIndex > pModbusEvent->usPDULen )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d)", pModbusEvent->usPDULen);
		setAllDataState( DEVIO_NO_OK );
		return;
	}

	_DEVIO_TIME sTime;
	DevIOGetTime( &sTime );

	// Pour chaque variable
	USHORT usDataIndex;
	for ( usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		// Horodater la lecture de la variable
		m_readWriteRequest->sObject[usDataIndex].sTime = sTime;

		// Lire le nombre d'octets de la variable
		USHORT napbusAnsDataLengthSize = equipment.extendedFrameSupported() ? sizeof(USHORT) : 1;

		if ( pduIndex + napbusAnsDataLengthSize > pModbusEvent->usPDULen )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d) for data #%d", pModbusEvent->usPDULen, usDataIndex);
			m_readWriteRequest->sObject[usDataIndex].usState = DEVIO_NO_OK;
			++usDataIndex;
			break;
		}

		USHORT napbusAnsDataLength;

		if ( equipment.extendedFrameSupported() )
		{
			napbusAnsDataLength = reinterpret_cast<USHORT &>( pModbusEvent->abyPDU[ pduIndex ] );
			pduIndex += sizeof(USHORT);
		}
		else
		{
			napbusAnsDataLength = pModbusEvent->abyPDU[ pduIndex++ ];
		}

		if ( pduIndex + napbusAnsDataLength > pModbusEvent->usPDULen )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length (%d) for data #%d", pModbusEvent->usPDULen, usDataIndex);
			m_readWriteRequest->sObject[usDataIndex].usState = DEVIO_NO_OK;
			++usDataIndex;
			break;
		}

		// Lire la valeur de la variable
		m_readWriteRequest->sObject[usDataIndex].usState = decodeDataPdu(
			equipment,
			usDataIndex,
			&pModbusEvent->abyPDU[ pduIndex ],
			&pModbusEvent->abyPDU[ pduIndex + napbusAnsDataLength ]
			);

		// Passer à la variable suivante
		pduIndex += napbusAnsDataLength;
	}

	// Pour chaque variable qui n'a pas été lue
	for ( ; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].sTime = sTime;
		m_readWriteRequest->sObject[usDataIndex].usState = DEVIO_NO_OK;
	}
}

USHORT DevIOIENapbusActionReadData::decodeDataPdu(
	DevIOIENapbusEquipment & equipment,
	USHORT usDataIndex,
	BYTE * pduFirst,
	BYTE * pduLast
	)
{
	// Type de colonne
	DevIOParameter typeParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamDataColumnType ]
		.in( (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucParameters )
		.orIn( (PCSTR) m_readWriteRequest->aucBlocParameters )
		.orIn( equipment.actualEquipmentParameters().c_str() );

	BYTE napbusAnsDataType;
	if ( !typeParam.getValue( napbusAnsDataType ) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: the %s parameter is not specified for data #%d",
			typeParam.formal().key,
			usDataIndex);
		return DEVIO_BAD_CONFIG;
	}

	// Logique booléenne
	DevIOParameter booleanInverseParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamDataBooleanInverse ]
		.in( (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucParameters )
		.orIn( (PCSTR) m_readWriteRequest->aucBlocParameters )
		.orIn( equipment.actualEquipmentParameters().c_str() );

	// Conversion des alarmes en booléen
	DevIOParameter convertAlarmParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamConvertAlarm ]
		.in( (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucParameters )
		.orIn( (PCSTR) m_readWriteRequest->aucBlocParameters );

	if ( convertAlarmParam.isSet() )
	{
		_DEVIO_VALUE alarmValue;
		memset( &alarmValue, 0, sizeof(alarmValue) );

		DevIOIENapbusPduValue alarmPduValue(DEVIO_DATA_UINT, alarmValue);

		USHORT usState = alarmPduValue.decode(pduFirst, pduLast, napbusAnsDataType);
		if ( usState != DEVIO_OK ) return usState;

		bool convertedValue;

		if ( equipment.typeIs("XFLOW") )
		{
			switch ( alarmValue.ui )
			{
				case 0x00: // Normal
					convertedValue = false; break;
				case 0x01: // Défaut
					convertedValue = true; break;
				case 0x80: // Verrouillé
					convertedValue = false; break;
				default:
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Unsupported alarm value");
					return DEVIO_NO_OK;
				}
			}
		}
		else if ( equipment.typeIs("TBC") )
		{
			switch ( alarmValue.ui )
			{
				case 'N': // Normal
				case 'R': // Retour normal
					convertedValue = false; break;

				case 'D': // Défaut
				case 'X': // Dépassement max
				case 'M': // Dépassement min
				case 'S': // Signalé
					convertedValue = true; break;

				case 206: // Verrouillé
				case 196: // Verrouillé
				case 216: // Verrouillé
				case 205: // Verrouillé
					convertedValue = false; break;

				default:
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Unsupported alarm value");
					return DEVIO_NO_OK;
				}
			}
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: unsupported equipment type");
			return DEVIO_BAD_CONFIG;
		}

		return DevIOIENapbusCValueToDevioValue(
			convertedValue,
			(e_DEVIO_Objects) m_readWriteRequest->sObject[usDataIndex].usType,
			m_readWriteRequest->sObject[usDataIndex].sValue,
			FALSE
			);
	}
	else
	{
		return DevIOIENapbusPduValue(
			m_readWriteRequest->sObject[usDataIndex].usType,
			m_readWriteRequest->sObject[usDataIndex].sValue,
			booleanInverseParam.isSet()
			)
		.decode(pduFirst, pduLast, napbusAnsDataType);
	}
}

USHORT DevIOIENapbusActionReadData::napbusFrameSize(const DevIOIENapbusEquipment & equipment) const
{
	return maxFrameSize(equipment);
}

USHORT DevIOIENapbusActionReadData::maxFrameSize(const DevIOIENapbusEquipment & equipment)
{
	if ( equipment.extendedFrameSupported() )
	{
		return equipment.napbusFrameSize();
	}
	else
	{
		return NAPBUS_RTU_LEN_MAX_PDU;
	}
}

USHORT DevIOIENapbusActionReadData::maxFrameSizeMargin(const DevIOIENapbusEquipment & equipment)
{
	USHORT offset = 0;

	DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamNapbusFrameSizeMargin ]
		.in( equipment.actualEquipmentParameters().c_str() )
		.getValue( offset );

	return maxFrameSize(equipment) - offset;
}

USHORT DevIOIENapbusActionReadData::requestFrameFixedPartSize(const DevIOIENapbusEquipment & equipment)
{
	USHORT result = 0;

	if ( equipment.extendedFrameSupported() )
	{
		result += sizeof(USHORT); // Longueur totale de la trame
		result += sizeof(USHORT); // Numéro de référence de la trame
		result += sizeof(USHORT); // Taille maxi de la trame de retour
		result += 2; // 2 octets réservé
		result += 1; // Code sous fonction trame étendue
	}
	else
	{
		result += 1; // Nombre d'octets dans la partie variable de la requête
	}

	result += 1; // Mode
	result += 1; // Option
	result += 1; // Numéro de table

	return result;
}

USHORT DevIOIENapbusActionReadData::requestFrameBlocPartSize(const DevIOIENapbusEquipment & equipment)
{
	if ( equipment.extendedFrameSupported() )
	{
		return m_napbusReqExtDataAddressSize;
	}
	else
	{
		return m_napbusReqStdDataAddressSize;
	}
}

USHORT DevIOIENapbusActionReadData::answerFrameFixedPartSize(const DevIOIENapbusEquipment & equipment)
{
	USHORT result = 0;

	if ( equipment.extendedFrameSupported() )
	{
		result += sizeof(USHORT); // Longueur totale
		result += sizeof(USHORT); // Référence de la trame
	}
	else
	{
		result += 1; // Nombre d'octets de la partie variable de la réponse
	}

	return result;
}

USHORT DevIOIENapbusActionReadData::answerFrameBlocPartSize(const DevIOIENapbusEquipment & equipment,
	DevIOIENapbusPduValue::PhysicalDataType physicalDataType,
	USHORT arraySizeMax)
{
	USHORT result = 0;

	if ( equipment.extendedFrameSupported() )
	{
		result += sizeof(USHORT); // Nombre d'octets de la variable
	}
	else
	{
		result += 1; // Nombre d'octets de la variable
	}

	result += DevIOIENapbusPduValue::physicalDataTypeSize(physicalDataType, arraySizeMax); // Variable

	return result;
}
