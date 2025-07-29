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

#include "DevIOIENapbusHistoricalItem.h"
#include "DevIOIENapbusRecordStruct.h"
#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusPduValue.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusHistoricalItem
//-----------------------------------------------------------------------------
DevIOIENapbusHistoricalItem::DevIOIENapbusHistoricalItem()
	: m_addressMode( NoAddressMode )
{
}

USHORT DevIOIENapbusHistoricalItem::init(
	AddressMode addressMode,
	BYTE nameColumnIndex,
	DevIOIENapbusRecordStruct & recordStruct,
	PCSTR historicalRequestParameters,
	const DEVIO_SRV_OBJECT & devioHistoricalItem
	)
{
	// Extraire l'adresse
	std::string blocAddress;
	std::string fullAddress;
	if ( !tokenizeAddress( (PCSTR) devioHistoricalItem.aucAddress, blocAddress, fullAddress ) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: invalid historical address: \"%s\"",
			devioHistoricalItem.aucAddress);
		return DEVIO_BAD_CONFIG;
	}

	if ( !DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamHistoValueName ]
		.in( fullAddress.c_str() )
		.getValue(m_address) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: invalid historical address: \"%s\"",
			devioHistoricalItem.aucAddress);
		return DEVIO_BAD_CONFIG;
	}

	unsigned short op;
	DevIOIENapbusInterface::global()
			.parameters[ DevIOIENapbusInterface::ParamHistoValueOp ]
			.in( fullAddress.c_str() )
			.getValue(op);
	switch (op)
	{
	case 2: m_address += "_Min"; break;
	case 4: m_address += "_Max"; break;
	case 8: m_address += "_Avg"; break;
	case 16: m_address += "_Tg0"; break;
	case 32: m_address += "_Te0"; break;
	case 64: m_address += "_Edc"; break;
	case 128: m_address += "_Dif"; break;
	case 256: m_address += "_Cti"; break;
	case 512: m_address += "_StD"; break;
	case 1024: m_address += "_10"; break;
	case 2048: m_address += "_11"; break;
	case 4096: m_address += "_12"; break;
	case 8192: m_address += "_13"; break;
	case 16384: m_address += "_14"; break;
	case 32768: m_address += "_15"; break;
	}

	// Obtenir les numéros de colonnes
	m_addressMode = addressMode;

	if ( m_addressMode == RowMode )
	{
		m_nameColumnIndex = nameColumnIndex;

		DevIOParameter valueParam =
			DevIOIENapbusInterface::global()
			.parameters[ DevIOIENapbusInterface::ParamHistoValueIndex ]
			.in( fullAddress.c_str() )
			.orIn( historicalRequestParameters );

		if ( !valueParam.getValue(m_valueColumnIndex) )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: Can't read the %s parameter",
				valueParam.formal().key);
			return DEVIO_BAD_CONFIG;
		}

		if ( m_valueColumnIndex >= recordStruct.fieldCount() )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: the %s parameter is out of range",
				valueParam.formal().key);
			return DEVIO_BAD_CONFIG;
		}
	}
	else if ( m_addressMode == ColumnMode )
	{
		if ( !recordStruct.findColumnByName(m_address, m_valueColumnIndex) )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: can't find the item named %s",
				m_address.c_str() );
			return DEVIO_BAD_CONFIG;
		}
	}

	// Initialiser la structure _DEVIO_HISTO_RECORD
	size_t devioHistoRecordSize = sizeof(_DEVIO_HISTO_RECORD);

	if ( devioHistoricalItem.usType == DEVIO_DATA_ARRAY )
	{
		devioHistoRecordSize += devioHistoricalItem.sValue.sBuffer.usLengthMax;
	}

	m_devioHistoRecordBuffer = PBuffer( new BYTE[devioHistoRecordSize] );
	memset(m_devioHistoRecordBuffer.get(), 0, devioHistoRecordSize);

	m_devioHistoRecord = reinterpret_cast<_DEVIO_HISTO_RECORD *>( m_devioHistoRecordBuffer.get() );

	fullAddress.copy( (PSTR) m_devioHistoRecord->aucDataAddress, DEVIO_LEN_ADDRESS);
	blocAddress.copy( (PSTR) m_devioHistoRecord->aucBlocAddress, DEVIO_LEN_ADDRESS);
	m_devioHistoRecord->usObjectType = devioHistoricalItem.usType;
	m_devioHistoRecord->usState = DEVIO_NO_DATA;

	if ( DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamHistoIsAlarm ]
		.in( fullAddress.c_str() )
		.orIn( historicalRequestParameters )
		.isSet() )
	{
		m_devioHistoRecord->usRecordType = HISTO_RECORD_TYPE_ALARM;
	}
	else
	{
		m_devioHistoRecord->usRecordType = HISTO_RECORD_TYPE_MEASURE_STATE;
	}

	if ( m_devioHistoRecord->usObjectType == DEVIO_DATA_ARRAY )
	{
		m_devioHistoRecord->sValue.sBuffer.usObjectType = devioHistoricalItem.sValue.sBuffer.usObjectType;
		m_devioHistoRecord->sValue.sBuffer.usLengthMax = devioHistoricalItem.sValue.sBuffer.usLengthMax;
		m_devioHistoRecord->sValue.sBuffer.pvData = &m_devioHistoRecord->sValue.sBuffer.pvData + 1;
	}

	return DEVIO_OK;
}

VOID DevIOIENapbusHistoricalItem::processRecord(
	DevIOIENapbusEquipment & equipment,
	DevIOIENapbusRecordStruct & recordStruct,
	BYTE * pduFirst,
	BYTE * pduLast,
	const DevIOIENapbusHistoricalItems & historicalItems
	)
{
	if ( m_addressMode == NoAddressMode )
	{
		return;
	}
	else if ( m_addressMode == RowMode )
	{
		if ( !recordStruct.pduFieldEqualText(pduFirst, pduLast, m_nameColumnIndex, m_address) )
		{
			return;
		}
	}

	DevIOParameter convertAlarmParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamConvertAlarm ]
		.in( (PCSTR) m_devioHistoRecord->aucDataAddress );

	// Lire la valeur de l'item
	DevIOIENapbusPduValue pduValue(m_devioHistoRecord->usObjectType, m_devioHistoRecord->sValue);

	if ( convertAlarmParam.isSet() )
	{
		_DEVIO_VALUE alarmValue;
		memset( &alarmValue, 0, sizeof(alarmValue) );

		DevIOIENapbusPduValue alarmPduValue(DEVIO_DATA_UINT, alarmValue);
		m_devioHistoRecord->usState = recordStruct.decodePduField(pduFirst, pduLast, m_valueColumnIndex, alarmPduValue);

		if ( m_devioHistoRecord->usState == DEVIO_OK )
		{
			if ( equipment.typeIs("XFLOW") )
			{
				bool convertedValue;

				switch ( alarmValue.ui )
				{
					case 0: convertedValue = true; break;
					case 1: convertedValue = true; break;
					case 2: convertedValue = false; break;
					default: return;
				}

				m_devioHistoRecord->usState = DevIOIENapbusCValueToDevioValue(convertedValue, (e_DEVIO_Objects) m_devioHistoRecord->usObjectType, m_devioHistoRecord->sValue, FALSE);
			}
			else
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: unsupported equipment type");
				m_devioHistoRecord->usState = DEVIO_BAD_CONFIG;
			}
		}
	}
	else
	{
		m_devioHistoRecord->usState = recordStruct.decodePduField(pduFirst, pduLast, m_valueColumnIndex, pduValue);
	}

	// Lire l'horodatage de l'item
	USHORT usErreur = historicalItems.getRecordTime(
		recordStruct,
		pduFirst,
		pduLast,
		m_devioHistoRecord->sTime
		);

	if ( usErreur != DEVIO_OK && m_devioHistoRecord->usState == DEVIO_OK )
	{
		m_devioHistoRecord->usState = usErreur;
	}

	// Envoyer la valeur de l'item au serveur DevIO
	DevIOSetHistoricalRecord(historicalItems.m_historicalHandle, *m_devioHistoRecord);
}

BOOL DevIOIENapbusHistoricalItem::tokenizeAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
	size_t blocAddressBegin = address.find('[');
	if ( blocAddressBegin == std::string::npos ) return FALSE;

	size_t blocAddressEnd = address.find(']', blocAddressBegin);
	if ( blocAddressEnd == std::string::npos ) return FALSE;

	blocAddressBegin++;
	blocAddress = address.substr(blocAddressBegin, blocAddressEnd - blocAddressBegin);

	size_t itemAddressBegin = address.find('[', blocAddressEnd);
	if ( itemAddressBegin == std::string::npos ) return FALSE;

	size_t itemAddressEnd = address.find(']', itemAddressBegin);
	if ( itemAddressEnd == std::string::npos ) return FALSE;

	itemAddressBegin++;
	fullAddress = address.substr(itemAddressBegin, itemAddressEnd - itemAddressBegin);

	return TRUE;
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusHistoricalItems
//-----------------------------------------------------------------------------
DevIOIENapbusHistoricalItems::DevIOIENapbusHistoricalItems(
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest
	)
	: m_items(historicalRequest->usNumberOfData)
	, m_historicalRequest(historicalRequest)
{
}

USHORT DevIOIENapbusHistoricalItems::init(DevIOIENapbusRecordStruct & recordStruct)
{
	// Paramètres d'adressage communs à tous les items de l'historique
	m_timeColumnIndexOk =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamHistoTimeIndex ]
		.in( (PCSTR) m_historicalRequest->aucParameters )
		.getValue(m_timeColumnIndex);

	if ( m_timeColumnIndexOk && m_timeColumnIndex >= recordStruct.fieldCount() )
	{
		m_timeColumnIndexOk = FALSE;
	}

	DevIOIENapbusHistoricalItem::AddressMode addressMode;
	BYTE nameColumnIndex;

	DevIOParameter nameParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamHistoNameIndex ]
		.in( (PCSTR) m_historicalRequest->aucParameters );

	if ( nameParam.isSet() )
	{
		// Si le paramètre ParamHistoNameIndex est défini,
		// on est en mode d'adressage par ligne:
		//    L'adresse de l'item doit correspondre au contenu de
		//    la colonne ParamHistoNameIndex.
		//    La valeur de l'item est dans la colonne ParamHistoValueIndex.

		addressMode = DevIOIENapbusHistoricalItem::RowMode;

		if ( !nameParam.getValue(nameColumnIndex) )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: Can't read the %s parameter",
				nameParam.formal().key);
			return DEVIO_BAD_CONFIG;
		}

		if ( nameColumnIndex >= recordStruct.fieldCount() )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: the %s parameter is out of range",
				nameParam.formal().key);
			return DEVIO_BAD_CONFIG;
		}
	}
	else
	{
		// Si le paramètre ParamHistoNameIndex n'est pas défini,
		// on est en mode d'adressage par colonne:
		//    L'adresse de l'item doit correspondre au nom de la colonne
		//    qui contient la valeur d'item.

		addressMode = DevIOIENapbusHistoricalItem::ColumnMode;
	}

	// Initialiser chaque item
	for ( USHORT itemIndex = 0; itemIndex != m_historicalRequest->usNumberOfData; itemIndex++ )
	{
		USHORT result = m_items[itemIndex].init(
			addressMode,
			nameColumnIndex,
			recordStruct,
			(PCSTR) m_historicalRequest->aucParameters,
			m_historicalRequest->sObject[ itemIndex ]
			);

		if ( result != DEVIO_OK ) return result;
	}

	return DEVIO_OK;
}

VOID DevIOIENapbusHistoricalItems::start(BOOL lastTimeOk, _DEVIO_TIME lastTime)
{
	m_lastTimeOk = lastTimeOk;
	m_lastTime = lastTime;

	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);
}

VOID DevIOIENapbusHistoricalItems::stop(USHORT usState)
{
	DevIOStopHistoricalRecord(m_historicalHandle, usState);
}

LONG DevIOIENapbusHistoricalItems::processRecords(
	DevIOIENapbusEquipment & equipment,
	DevIOIENapbusRecordStruct & recordStruct,
	BYTE * pduFirst,
	BYTE * pduLast,
	BOOL & latestTimeOk,
	_DEVIO_TIME & latestTime
	)
{
	LONG processedRecordNumber = 0;
	BYTE * pduNext = pduFirst + recordStruct.size();

	// Pour chaque enregistrement
	while ( pduNext <= pduLast )
	{
		// Lire l'enregistrement
		processRecord(equipment, recordStruct, pduFirst, pduNext, latestTimeOk, latestTime);

		// Passer à l'enregistrement suivant
		pduFirst = pduNext;
		pduNext += recordStruct.size();
		processedRecordNumber++;
	}

	return processedRecordNumber;
}

VOID DevIOIENapbusHistoricalItems::processRecord(
	DevIOIENapbusEquipment & equipment,
	DevIOIENapbusRecordStruct & recordStruct,
	BYTE * pduFirst,
	BYTE * pduLast,
	BOOL & latestTimeOk,
	_DEVIO_TIME & latestTime
	)
{
	// Vider le cache de l'horodatage
	m_timeOk = FALSE;

	// Lire l'horodatage
	_DEVIO_TIME time;
	USHORT usErreur = getRecordTime(recordStruct, pduFirst, pduLast, time);
	if ( usErreur == DEVIO_OK )
	{
		latestTime = time;
		latestTimeOk = TRUE;

		if ( m_lastTimeOk )
		{
			// Verifier que l'enregistrement est plus récent que ceux de la dernière lecture du fichier.
			if ( time.ulTimeT <= m_lastTime.ulTimeT )
			{
				DevIOScreenMsg(DEVIO_SCR_BLACK,
					"\n Skipping already received record");
				return;
			}
		}
	}

	// Lire chaque item d'historique
	for ( USHORT itemIndex = 0; itemIndex != m_historicalRequest->usNumberOfData; itemIndex++ )
	{
		m_items[itemIndex].processRecord(equipment, recordStruct, pduFirst, pduLast, *this);
	}
}

USHORT DevIOIENapbusHistoricalItems::getRecordTime(
	DevIOIENapbusRecordStruct & recordStruct,
	BYTE * pduFirst,
	BYTE * pduLast,
	_DEVIO_TIME & sTime
	) const
{
	if ( m_timeOk )
	{
		// Retourner l'horodatage mis en cache
		sTime = m_time;
		return m_timeState;
	}

	// On met l'horodatage en cache
	m_timeOk = TRUE;

	// En cas d'erreur, on retourne au moins l'heure courante
	DevIOGetTime( &m_time );
	sTime = m_time;

	if ( !m_timeColumnIndexOk )
	{
		// Pas de colonne d'horodatage. On retourne l'heure courante
		m_timeState = DEVIO_OK;
		return m_timeState;
	}

	// Lire la valeur de la colonne d'horodatage
	_DEVIO_VALUE timeValue;
	DevIOIENapbusPduValue value(DEVIO_DATA_DAY_TIME, timeValue);

	m_timeState = recordStruct.decodePduField(pduFirst, pduLast, m_timeColumnIndex, value);

	if ( m_timeState == DEVIO_OK )
	{
		m_time = timeValue.sTime;
		sTime = m_time;
	}

	return m_timeState;
}
