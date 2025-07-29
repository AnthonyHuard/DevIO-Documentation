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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/ActionReadHistorical.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/DataDevIO.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {

ActionReadHistorical::ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: Action( equipment )
	, m_historicalRequest( historicalRequest )
	, m_historicalHandle( 0 )
	, m_lastRecordTimeOk( false )
	, m_valueItem( 0 )
	, m_alarmItem( 0 )
{
}

std::string ActionReadHistorical::traceName() const
{
	return "reading historical";
}

void ActionReadHistorical::clean()
{
	Action::clean();

	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

Action::Result ActionReadHistorical::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if ( (PSZ) m_historicalRequest->sHistorical.aucDirFileEquipment == UnsolicitedAlarmHistorical::alarmAddress )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Skipping unsolicited alarm historical")
			% m_equipment.id
			% m_equipment.layerStack()->id;
		setState( DEVIO_NO_DATA );
		return Completed;
	}

	if ( (PSZ) m_historicalRequest->sHistorical.aucDirFileEquipment == UnsolicitedAlarmHistorical::eventAddress )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Skipping unsolicited event historical")
			% m_equipment.id
			% m_equipment.layerStack()->id;
		setState( DEVIO_NO_DATA );
		return Completed;
	}

	if ( m_historicalRequest->usNumberOfData > 2 )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Historical with more than two items is not supported")
			% m_equipment.id
			% m_equipment.layerStack()->id;
		setState( DEVIO_BAD_CONFIG );
		return Failed;
	}

	if ( !getParameters() )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad parameter")
			% m_equipment.id
			% m_equipment.layerStack()->id;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	DevIOStartHistoricalRecord(m_historicalRequest.data(), &m_historicalHandle);

	if ( m_equipment.protocolVersion() >= ProtocolVersion(1, 3) )
	{
		return startReadLogBuffer_1_3();
	}
	else
	{
		return startReadLogBuffer_1_1();
	}
}

Action::Result ActionReadHistorical::startReadLogBuffer_1_1()
{
	// Lire la date du dernier enregistrement
	std::istringstream dateStream( m_historicalRequest->sHistorical.achIEContext );

	_DEVIO_TIME savedLastRecordTime;
	dateStream >> savedLastRecordTime.ulTimeT >> savedLastRecordTime.usMs;

	ASN::BACnetDateTime beginningTime;

	if ( !dateStream )
	{
		beginningTime.date.setUnspecified();
		beginningTime.time.setUnspecified();
	}
	else
	{
		USHORT convertResult = devioTimeToLocalTime(savedLastRecordTime, beginningTime);

		if ( convertResult != DEVIO_OK )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error: can't read last record time. Reading all records")
				% m_equipment.id
				% m_equipment.layerStack()->id;

			beginningTime.date.setUnspecified();
			beginningTime.time.setUnspecified();
		}
	}

	return continueReadLogBuffer_1_1( beginningTime );
}

Action::Result ActionReadHistorical::startReadLogBuffer_1_3()
{
	// Lire la date du dernier enregistrement
	std::istringstream dateStream( m_historicalRequest->sHistorical.achIEContext );

	_DEVIO_TIME savedLastRecordTime;
	dateStream >> savedLastRecordTime.ulTimeT >> savedLastRecordTime.usMs;

	ASN::BACnetDateTime olderRepresentableTime;
	olderRepresentableTime.date.setYear( 70 );
	olderRepresentableTime.date.setMonth( 1 );
	olderRepresentableTime.date.setMonthDay( 1 );
	olderRepresentableTime.time.setHour( 0 );
	olderRepresentableTime.time.setMinute( 0 );
	olderRepresentableTime.time.setSecond( 0 );
	olderRepresentableTime.time.setHundredthsOfSecond( 0 );

	ASN::BACnetDateTime beginningTime;

	if ( !dateStream )
	{
		beginningTime = olderRepresentableTime;
	}
	else
	{
		USHORT convertResult = devioTimeToLocalTime(savedLastRecordTime, beginningTime);

		if ( convertResult != DEVIO_OK )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error: can't read last record time. Reading all records")
				% m_equipment.id
				% m_equipment.layerStack()->id;

			beginningTime = olderRepresentableTime;
		}
	}

	// Lire le 1er enregistrement
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::TrendLog, m_trendLogNumber );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::LogBuffer;

	ASN::ReadRangeRequest::Range range;
	range.byTime.referenceTime = beginningTime;
	range.byTime.count = 1;

	return startSubAction(
		new ActionReadRangeLogRecord(m_equipment, objectIdentifier, propertyIdentifier, range),
		this, &ActionReadHistorical::subActionReadRangeLogBufferCompleted
		);
}

Action::Result ActionReadHistorical::continueReadLogBuffer_1_1(const ASN::BACnetDateTime & beginningTime)
{
	// Lire la propriété LogBuffer
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::TrendLog, m_trendLogNumber );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::LogBuffer;

	ASN::ReadRangeRequest::Range range;
	range.timeRange_1_1.beginningTime = beginningTime;
	range.timeRange_1_1.endingTime.date.setUnspecified();
	range.timeRange_1_1.endingTime.time.setUnspecified();

	return startSubAction(
		new ActionReadRangeLogRecord(m_equipment, objectIdentifier, propertyIdentifier, range),
		this, &ActionReadHistorical::subActionReadRangeLogBufferCompleted
		);
}

Action::Result ActionReadHistorical::continueReadLogBuffer_1_3(unsigned long beginningSequenceNumber)
{
	// Lire la propriété LogBuffer
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::TrendLog, m_trendLogNumber );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::LogBuffer;

	ASN::ReadRangeRequest::Range range;
	range.bySequenceNumber.referenceIndex = beginningSequenceNumber;
	range.bySequenceNumber.count = Interface::global().historicalChunkSize();

	return startSubAction(
		new ActionReadRangeLogRecord(m_equipment, objectIdentifier, propertyIdentifier, range),
		this, &ActionReadHistorical::subActionReadRangeLogBufferCompleted
		);
}

Action::Result ActionReadHistorical::subActionReadRangeLogBufferCompleted(Result subActionResult, ActionReadRangeLogRecord & subAction)
{
	#define READ_HISTORICAL_ITEM( typeName, Type ) \
		else if ( m_propertyType == typeName ) \
		{ \
			Type tag; \
			tag = anyValue; \
			devioHistoRecord.usState = devioValue << tag; \
		}

	if ( subActionResult == Failed )
	{
		setState( subAction.status() );
		return Failed;
	}

	UnsignedIntegerTag nextSequenceNumber;
	if ( m_equipment.protocolVersion() >= ProtocolVersion(1, 3) )
	{
		nextSequenceNumber = subAction.firstSequenceNumber();
	}

	ActionReadRangeLogRecord::SequenceOfValue::const_iterator it;
	for ( it = subAction.value().begin(); it != subAction.value().end(); ++it )
	{
		// Lire chaque enregistrement
		const ASN::BACnetLogRecord & logRecord = *it;

		if ( nextSequenceNumber.hasValue() )
		{
			nextSequenceNumber = nextSequenceNumber + 1;
		}

		USHORT timestampConversionResult = timestampToDevioTime( logRecord.timestamp, m_lastRecordTime );
		if ( timestampConversionResult != DEVIO_OK )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad timestamp. Using now instead")
				% m_equipment.id
				% m_equipment.layerStack()->id;

			m_lastRecordTime = DevIOTime::now();
		}
		m_lastRecordTimeOk = true;

		if ( m_valueItem )
		{
			DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(m_valueItem->usType), m_valueItem->sValue);

			_DEVIO_HISTO_RECORD devioHistoRecord;
			memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );

			m_valueFullAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
			m_valueBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
			devioHistoRecord.usObjectType = m_valueItem->usType;
			devioHistoRecord.usRecordType = m_recordType;

			// Lire la valeur de l'enregistrement
			if ( logRecord.logDatum.logStatus.hasValue() )
			{
				// Log status ignoré
				continue;
			}
			else if ( logRecord.logDatum.booleanValue.hasValue() )
			{
				devioHistoRecord.usState = devioValue << logRecord.logDatum.booleanValue;
			}
			else if ( logRecord.logDatum.realValue.hasValue() )
			{
				devioHistoRecord.usState = devioValue << logRecord.logDatum.realValue;
			}
			else if ( logRecord.logDatum.enumValue.hasValue() )
			{
				devioHistoRecord.usState = devioValue << logRecord.logDatum.enumValue;
			}
			else if ( logRecord.logDatum.unsignedValue.hasValue() )
			{
				devioHistoRecord.usState = devioValue << logRecord.logDatum.unsignedValue;
			}
			else if ( logRecord.logDatum.signedValue.hasValue() )
			{
				devioHistoRecord.usState = devioValue << logRecord.logDatum.signedValue;
			}
			else if ( logRecord.logDatum.bitstringValue.hasValue() )
			{
				AnyTag anyValue;
				anyValue = logRecord.logDatum.bitstringValue;

				if ( false ) {}

				FOR_EACH_BACNET_TYPE( READ_HISTORICAL_ITEM )

				else
				{
					devioHistoRecord.usState = DEVIO_BAD_CONFIG;
				}
			}
			else if ( logRecord.logDatum.nullValue.hasValue() )
			{
				devioHistoRecord.usState = DEVIO_NO_DATA;
			}
			else if ( logRecord.logDatum.failure.hasValue() )
			{
				switch ( logRecord.logDatum.failure.errorCode )
				{
					case ASN::Error::ErrorCode::UnknownObject:
					case ASN::Error::ErrorCode::UnknownProperty:
					case ASN::Error::ErrorCode::InvalidArrayIndex:
						devioHistoRecord.usState = DEVIO_NOT_FOUND;
						break;

					default:
						devioHistoRecord.usState = DEVIO_DATA_ERROR;
						break;
				}

				devioHistoRecord.usFreeState = logRecord.logDatum.failure.errorCode;
			}
			else if ( logRecord.logDatum.timeChange.hasValue() )
			{
				// Time change ignoré
				continue;
			}
			else if ( logRecord.logDatum.anyValue.hasValue() )
			{
				const AnyTag & anyValue = logRecord.logDatum.anyValue;

				if ( false ) {}

				FOR_EACH_BACNET_TYPE( READ_HISTORICAL_ITEM )

				else
				{
					devioHistoRecord.usState = DEVIO_BAD_CONFIG;
				}
			}
			else
			{
				devioHistoRecord.usState = DEVIO_DATA_ERROR;
			}

			if ( devioHistoRecord.usState == DEVIO_OK )
			{
				// Attention: devioValue ne doit pas être détruit avant l'appel à DevIOSetHistoricalRecord(devioHistoRecord).
				devioHistoRecord.sValue = devioValue.value();

				// Lire le statut de l'enregistrement
				if ( m_readReliability && logRecord.statusFlags.hasValue() && logRecord.statusFlags[ ASN::BACnetStatusFlags::Fault ] )
				{
					devioHistoRecord.usState = DEVIO_DATA_ERROR;
				}
			}
			else if ( devioHistoRecord.usState == DEVIO_NO_DATA )
			{
				// Rien à faire
			}
			else if ( devioHistoRecord.usState == DEVIO_BAD_CONFIG )
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad DevIO data type")
					% m_equipment.id
					% m_equipment.layerStack()->id;
			}
			else
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad data")
					% m_equipment.id
					% m_equipment.layerStack()->id;
			}

			if ( devioHistoRecord.usState != DEVIO_NO_DATA )
			{
				// Lire l'horodatage de l'enregistrement
				devioHistoRecord.sTime = m_lastRecordTime;
				if ( timestampConversionResult != DEVIO_OK && devioHistoRecord.usState == DEVIO_OK )
				{
					devioHistoRecord.usState = timestampConversionResult;
				}

				DevIOSetHistoricalRecord(m_historicalHandle, devioHistoRecord);
			}
		}

		if ( m_alarmItem )
		{
			// Lire le statut d'alarme de l'enregistrement
			if ( logRecord.statusFlags.hasValue() )
			{
				DevIO::kit::AutoValue devioValue(static_cast<e_DEVIO_Objects>(m_alarmItem->usType), m_alarmItem->sValue);

				_DEVIO_HISTO_RECORD devioHistoRecord;
				memset( &devioHistoRecord, 0, sizeof(_DEVIO_HISTO_RECORD) );

				m_alarmFullAddress.copy( (PSTR) devioHistoRecord.aucDataAddress, DEVIO_LEN_ADDRESS);
				m_alarmBlocAddress.copy( (PSTR) devioHistoRecord.aucBlocAddress, DEVIO_LEN_ADDRESS);
				devioHistoRecord.usObjectType = m_alarmItem->usType;
				devioHistoRecord.usRecordType = HISTO_RECORD_TYPE_ALARM;

				bool inAlarm = logRecord.statusFlags[ ASN::BACnetStatusFlags::InAlarm ];
				devioHistoRecord.usState = devioValue << inAlarm;

				if ( devioHistoRecord.usState == DEVIO_OK )
				{
					// Attention: devioValue ne doit pas être détruit avant l'appel à DevIOSetHistoricalRecord(devioHistoRecord).
					devioHistoRecord.sValue = devioValue.value();

					// Lire le statut de l'enregistrement
					if ( m_readReliability && logRecord.statusFlags[ ASN::BACnetStatusFlags::Fault ] )
					{
						devioHistoRecord.usState = DEVIO_DATA_ERROR;
					}
				}
				else
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad DevIO data type")
						% m_equipment.id
						% m_equipment.layerStack()->id;
				}

				// Lire l'horodatage de l'enregistrement
				devioHistoRecord.sTime = m_lastRecordTime;
				if ( timestampConversionResult != DEVIO_OK && devioHistoRecord.usState == DEVIO_OK )
				{
					devioHistoRecord.usState = timestampConversionResult;
				}

				DevIOSetHistoricalRecord(m_historicalHandle, devioHistoRecord);
			}
		}
	}

	if ( subAction.itemCount() != 0 && !subAction.resultFlags()[ ASN::BACnetResultFlags::LastItem ] )
	{
		// Il reste des enregistrements à lire

		if ( m_equipment.protocolVersion() >= ProtocolVersion(1, 3) )
		{
			if ( !nextSequenceNumber.hasValue() )
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error: can't continue without record sequence number")
					% m_equipment.id
					% m_equipment.layerStack()->id;
				setState( DEVIO_NO_OK );
				return Failed;
			}

			return continueReadLogBuffer_1_3( nextSequenceNumber );
		}
		else
		{
			if ( !m_lastRecordTimeOk )
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error: can't continue without record timestamp")
					% m_equipment.id
					% m_equipment.layerStack()->id;
				setState( DEVIO_NO_OK );
				return Failed;
			}

			ASN::BACnetDateTime beginningTime;
			USHORT convertResult = devioTimeToLocalTime(m_lastRecordTime, beginningTime);

			if ( convertResult != DEVIO_OK )
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error: can't continue without a valid record timestamp")
					% m_equipment.id
					% m_equipment.layerStack()->id;
				setState( DEVIO_NO_OK );
				return Failed;
			}

			return continueReadLogBuffer_1_1( beginningTime );
		}
	}
	else
	{
		setState( DEVIO_OK );
		return Completed;
	}
}

bool ActionReadHistorical::getParameters()
{
	if ( !Interface::global().parameters[ Interface::ParamDataObjectNumber ]
		.in( (PCSTR) m_historicalRequest->sHistorical.aucDirFileEquipment )
		.getValue( m_trendLogNumber ) )
	{
		return false;
	}

	if ( m_historicalRequest->usNumberOfData >= 1 && !getItemParameters( m_historicalRequest->sObject[0] ) )
	{
		return false;
	}

	if ( m_historicalRequest->usNumberOfData >= 2 && !getItemParameters( m_historicalRequest->sObject[1] ) )
	{
		return false;
	}

	return m_valueItem || m_alarmItem;
}

bool ActionReadHistorical::getItemParameters(const DEVIO_SRV_OBJECT & historicalItem)
{
	std::string blocAddress;
	std::string fullAddress;

	if ( !tokenizeItemAddress( (PCSTR) historicalItem.aucAddress, blocAddress, fullAddress ) )
	{
		return false;
	}

	if ( Interface::global().parameters[ Interface::ParamHistoValue ]
		.in( fullAddress.c_str() )
		.isSet() )
	{
		// Item valeur
		m_valueItem = & historicalItem;
		m_valueBlocAddress = blocAddress;
		m_valueFullAddress = fullAddress;

		Interface::global().parameters[ Interface::ParamDataPropertyType ]
			.in( fullAddress.c_str() )
			.getValue( m_propertyType );

		if ( Interface::global().parameters[ Interface::ParamHistoValueIsAlarm ]
			.in( fullAddress.c_str() )
			.isSet() )
		{
			m_recordType = HISTO_RECORD_TYPE_ALARM;
		}
		else
		{
			m_recordType = HISTO_RECORD_TYPE_MEASURE_STATE;
		}

		m_readReliability = Interface::global().parameters[ Interface::ParamDataReadReliability ]
			.in( fullAddress.c_str() )
			.isSet();

		return true;
	}
	else if ( Interface::global().parameters[ Interface::ParamHistoAlarm ]
		.in( fullAddress.c_str() )
		.isSet() )
	{
		// Item alarme
		m_alarmItem = & historicalItem;
		m_alarmBlocAddress = blocAddress;
		m_alarmFullAddress = fullAddress;

		return true;
	}
	else
	{
		return false;
	}
}

USHORT ActionReadHistorical::timestampToDevioTime(const ASN::BACnetDateTime & timestamp, _DEVIO_TIME & devioTime) const
{
	if ( m_equipment.protocolVersion() >= ProtocolVersion(1, 3) )
	{
		return localTimeToDevioTime( timestamp, devioTime );
	}
	else
	{
		return utcTimeToDevioTime( timestamp, devioTime );
	}
}

void ActionReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();

	if ( m_historicalHandle )
	{
		DevIOStopHistoricalRecord(m_historicalHandle, usState);

		if ( m_lastRecordTimeOk )
		{
			// Ecrire la date du dernier enregistrement
			std::ostringstream dateStream;
			dateStream << m_lastRecordTime.ulTimeT << " " << m_lastRecordTime.usMs << std::ends;
			dateStream.str().copy( m_historicalRequest->sHistorical.achIEContext, DEVIO_LEN_PARAMETERS );
		}
	}
}

bool ActionReadHistorical::tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress)
{
	// address contient [<adresse du bloc>][<adresse de l'item>]
	size_t blocAddressBegin = address.find('[');
	if ( blocAddressBegin == std::string::npos ) return false;

	size_t blocAddressEnd = address.find(']', blocAddressBegin);
	if ( blocAddressEnd == std::string::npos ) return false;

	blocAddressBegin++;
	blocAddress = address.substr(blocAddressBegin, blocAddressEnd - blocAddressBegin);

	size_t itemAddressBegin = address.find('[', blocAddressEnd);
	if ( itemAddressBegin == std::string::npos ) return false;

	size_t itemAddressEnd = address.find(']', itemAddressBegin);
	if ( itemAddressEnd == std::string::npos ) return false;

	itemAddressBegin++;
	fullAddress = address.substr(itemAddressBegin, itemAddressEnd - itemAddressBegin);

	return true;
}

} }
