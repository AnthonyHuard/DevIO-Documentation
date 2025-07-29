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
#include "DevIOIENapbusActionWriteData.h"
#include "DevIOIENapbusEquipments.h"
#include "DevIOIENapbusPduValue.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionWriteData
//-----------------------------------------------------------------------------
DevIOIENapbusActionWriteData::DevIOIENapbusActionWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: DevIOIENapbusActionReadWriteData(readWriteRequest)
{
}

VOID DevIOIENapbusActionWriteData::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions d'écriture sont remplies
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

	if ( m_readWriteRequest->aucBlocAddress[0] != '\0' )
	{
		if (m_readWriteRequest->usBlocTypeIO != DEVIO_OUTPUT &&
			m_readWriteRequest->usBlocTypeIO != DEVIO_INPUT_OUTPUT)
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for output");
			setAllDataState( DEVIO_ILLEGAL );
			return;
		}

		if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
			m_readWriteRequest->usBlocTypeIO == DEVIO_INPUT_OUTPUT)
		{
			// Un input/output périodique ne fait que du read
			setAllDataState( DEVIO_NO_BD_REFRESH );
			return;
		}
	}

	// Créer la trame d'écriture de table de données
	DevIOIENapbusSendReceive sSend;
	setReqHeader(equipment, sSend);
	sSend.byModbusFunction = m_modbusFctWriteTable;

	// Mode
	sSend.abyPDU[ sSend.usPDULen++ ] = 0x20;

	// Option
	sSend.abyPDU[ sSend.usPDULen++ ] = 0;

	// Numéro de table
	if ( !setReqTableNumber(equipment, sSend) ) return;

	// Nombre d'octets dans la partie variable de la requête (début)
	BYTE & napbusReqAllDataBlocSize = sSend.abyPDU[ sSend.usPDULen++ ];

	// Pour chaque bloc requête
	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if (m_readWriteRequest->sObject[usDataIndex].usTypeIO != DEVIO_OUTPUT &&
			m_readWriteRequest->sObject[usDataIndex].usTypeIO != DEVIO_INPUT_OUTPUT)
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for output for data #%d", usDataIndex);
			setAllDataState( DEVIO_ILLEGAL );
			return;
		}

		if (m_readWriteRequest->sHeader.usAcces == DEVIO_PERIODIC &&
			m_readWriteRequest->sObject[usDataIndex].usTypeIO == DEVIO_INPUT_OUTPUT)
		{
			// Un input/output périodique ne fait que du read
			setAllDataState( DEVIO_NO_BD_REFRESH );
			return;
		}

		// Numéro de Ligne, Numéro de Colonne, et Nombre de variables dans le bloc requête
		if ( !setReqDataAddress(equipment, usDataIndex, sSend) ) return;

		// Valeur de la variable
		USHORT usErreur = encodeDataPdu(equipment, usDataIndex, sSend);
		if ( usErreur != DEVIO_OK )
		{
			setAllDataState( usErreur );
			return;
		}
	}

	// Nombre d'octets dans la partie variable de la requête (fin)
	napbusReqAllDataBlocSize = sSend.usPDULen - m_napbusReqHeaderSize;

	// Envoyer la trame d'écriture de table de données
	USHORT usErreur = DevIOIENapbusInterface::global().sendReceiveRequest(&sSend);
	if ( usErreur != DEVIO_OK )
	{
		setAllDataState( usErreur );
		return;
	}

	// Indiquer que l'action n'est pas terminée
	m_active = TRUE;
}

VOID DevIOIENapbusActionWriteData::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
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
	if ( pModbusEvent->byModbusFunction & NAPBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setAllDataState( DEVIO_NO_OK );
		return;
	}

	// Valider l'écriture
	setAllDataState( DEVIO_OK );
}

USHORT DevIOIENapbusActionWriteData::encodeDataPdu(
	const DevIOIENapbusEquipment & equipment,
	USHORT usDataIndex,
	DevIOIENapbusSendReceive & sSend
	)
{
	// Type de colonne
	DevIOParameter typeParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamDataColumnType ]
		.in( (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucParameters )
		.orIn( (PCSTR) m_readWriteRequest->aucBlocParameters )
		.orIn( equipment.actualEquipmentParameters().c_str() );

	BYTE napbusReqDataType;
	if ( !typeParam.getValue( napbusReqDataType ) )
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

	return DevIOIENapbusPduValue(
		m_readWriteRequest->sObject[usDataIndex].usType,
		m_readWriteRequest->sObject[usDataIndex].sValue,
		booleanInverseParam.isSet()
		)
	.encode(
		&sSend.abyPDU[ sSend.usPDULen ],
		&sSend.abyPDU[ maxFrameSize() - equipment.modbusAdrFctAndBccSize ],
		napbusReqDataType,
		&sSend.usPDULen
		);
}

USHORT DevIOIENapbusActionWriteData::napbusFrameSize(const DevIOIENapbusEquipment & equipment) const
{
	return maxFrameSize();
}

USHORT DevIOIENapbusActionWriteData::maxFrameSize()
{
	return NAPBUS_RTU_LEN_MAX_PDU;
}

USHORT DevIOIENapbusActionWriteData::maxFrameSizeMargin(const DevIOIENapbusEquipment & equipment)
{
	USHORT offset = 0;

	DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamNapbusFrameSizeMargin ]
		.in( equipment.actualEquipmentParameters().c_str() )
		.getValue( offset );

	return maxFrameSize() - offset;
}

USHORT DevIOIENapbusActionWriteData::requestFrameFixedPartSize(const DevIOIENapbusEquipment & equipment)
{
	USHORT result = 0;

	result += 1; // Mode
	result += 1; // Option
	result += 1; // Numéro de table
	result += 1; // Nombre d'octets dans la partie variable de la requête

	return result;
}

USHORT DevIOIENapbusActionWriteData::requestFrameBlocPartSize(const DevIOIENapbusEquipment & equipment,
	DevIOIENapbusPduValue::PhysicalDataType physicalDataType,
	USHORT arraySizeMax)
{
	return m_napbusReqStdDataAddressSize
		+ DevIOIENapbusPduValue::physicalDataTypeSize(physicalDataType, arraySizeMax); // Variable;
}
