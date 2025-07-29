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

#include "DevIOIENapbusRecordStruct.h"
#include "DevIOIENapbusPduValue.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusRecordField
//-----------------------------------------------------------------------------
const USHORT DevIOIENapbusRecordField::napbusPduHeaderSize = 6;

USHORT DevIOIENapbusRecordField::setFieldStruct(
	DevIOIENapbusEquipment & equipment,
	BYTE * & pduFirst,
	BYTE * pduLast,
	LONG dataOffset,
	DataBitType	lastDataBitType,
	USHORT bitIndex
	)
{
	if ( pduFirst + napbusPduHeaderSize > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_TOO_SMALL;
	}

	if ( lastDataBitType == TypeBBT && bitIndex > 0 )
	{
		// Si le champ est de type TypeBBT, on réutilise le dernier octet du PDU
		m_napbusDataOffset = dataOffset - 1;
	}
	else if ( lastDataBitType == TypeBWD && bitIndex > 0 )
	{
		// Si le champ est de type TypeBWD, on réutilise le dernier mot du PDU
		m_napbusDataOffset = dataOffset - 2;
	}
	else
	{
		m_napbusDataOffset = dataOffset;
	}

	m_napbusDataBitIndex = bitIndex;

	// Lire le type physique
	m_napbusDataStorageType = *pduFirst++;

	// Lire (ignorer) le sous type physique
	pduFirst++;

	// Lire le type logique
	m_napbusDataLogicalType = *pduFirst++;

	// Lire (ignorer) le status
	pduFirst++;

	// Lire la longueur du type physique
	m_napbusDataSize = *pduFirst++;
	if ( m_napbusDataStorageType == DevIOIENapbusPduValue::TypeBBT )
	{
		if ( lastDataBitType != TypeBBT && bitIndex > 0 || bitIndex > 7 )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: wrong number of consecutive columns of type bit in structured file record");
			return DEVIO_NO_OK;
		}

		m_napbusDataSize = 1;
	}
	else if ( m_napbusDataStorageType == DevIOIENapbusPduValue::TypeBWD )
	{
		if ( lastDataBitType != TypeBWD && bitIndex > 0 || bitIndex > 15 )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: wrong number of consecutive columns of type bit in structured file record");
			return DEVIO_NO_OK;
		}

		m_napbusDataSize = 2;
	}
	else
	{
		if ( m_napbusDataSize == 0 )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: structured file record size can't be zero");
			return DEVIO_NO_OK;
		}

		if ( bitIndex != 0 )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: wrong number of consecutive columns of type bit in structured file record");
			return DEVIO_NO_OK;
		}
	}

	// Lire la longueur du nom
	BYTE nameSize = *pduFirst++;

	// Lire le nom
	if ( pduFirst + nameSize > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_TOO_SMALL;
	}

	m_napbusDataName.assign( (PCSTR) pduFirst, nameSize );
	pduFirst += nameSize;

	m_logicalDataName = m_napbusDataName;

	// Dans le cas du TBC, les compteurs ont le même nom que leurs variables logiques associées.
	// Ajouter un suffixe pour les différencier
	switch ( m_napbusDataLogicalType )
	{
		case DevIOIENapbusPduValue::LogicalTypeCptTps:	m_logicalDataName += "_TPS"; break;
		case DevIOIENapbusPduValue::LogicalTypeCptImp:	m_logicalDataName += "_IMP"; break;

		case DevIOIENapbusPduValue::LogicalTypeFieldOpSans: break;									// No
		case DevIOIENapbusPduValue::LogicalTypeFieldOpMin:	m_logicalDataName += "_Min"; break;		// Minima
		case DevIOIENapbusPduValue::LogicalTypeFieldOpMax:	m_logicalDataName += "_Max"; break;		// Maxima
		case DevIOIENapbusPduValue::LogicalTypeFieldOpMoy:	m_logicalDataName += "_Avg"; break;		// Average
		case DevIOIENapbusPduValue::LogicalTypeFieldOpOn:	m_logicalDataName += "_Tg0"; break;		// Time_sup_0
		case DevIOIENapbusPduValue::LogicalTypeFieldOpOff:	m_logicalDataName += "_Te0"; break;		// Time_to_0
		case DevIOIENapbusPduValue::LogicalTypeFieldOpFront:	m_logicalDataName += "_Edc"; break;	// EdgeCounter
		case DevIOIENapbusPduValue::LogicalTypeFieldOpDelta:	m_logicalDataName += "_Dif"; break;	// Different
		case DevIOIENapbusPduValue::LogicalTypeFieldOpRaz:		m_logicalDataName += "_Cti"; break;	// CounterInit
		case DevIOIENapbusPduValue::LogicalTypeFieldOpEcart:	m_logicalDataName += "_StD"; break;	// stddeviation
	}

	return DEVIO_OK;
}

LONG DevIOIENapbusRecordField::nextDataOffset() const
{
	return m_napbusDataOffset + m_napbusDataSize;
}

DevIOIENapbusRecordField::DataBitType	DevIOIENapbusRecordField::lastDataBitType() const
{
	switch ( m_napbusDataStorageType )
	{
		case DevIOIENapbusPduValue::TypeBBT: return TypeBBT;
		case DevIOIENapbusPduValue::TypeBWD: return TypeBWD;
		default: return TypeNotBit;
	}
}

USHORT DevIOIENapbusRecordField::nextDataBitIndex() const
{
	switch ( m_napbusDataStorageType )
	{
		case DevIOIENapbusPduValue::TypeBBT:
		{
			return (m_napbusDataBitIndex == 7) ? 0 : m_napbusDataBitIndex + 1;
		}

		case DevIOIENapbusPduValue::TypeBWD:
		{
			return (m_napbusDataBitIndex == 15) ? 0 : m_napbusDataBitIndex + 1;
		}

		default: return 0;
	}
}

bool DevIOIENapbusRecordField::operator==(const std::string & name) const
{
	return m_logicalDataName == name;
}

USHORT DevIOIENapbusRecordField::decodePduField(
	BYTE * pduFirst,
	BYTE * pduLast,
	DevIOIENapbusPduValue & value
	)
{
	// Décoder la partie du PDU qui correspond au champ
	BYTE * pduFieldFirst = pduFirst + m_napbusDataOffset;
	BYTE * pduFieldLast = pduFieldFirst + m_napbusDataSize;

	if ( pduFieldLast > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	return value.decode(pduFieldFirst, pduFieldLast, m_napbusDataStorageType, m_napbusDataBitIndex);
}

BOOL DevIOIENapbusRecordField::pduFieldEqualText(
	BYTE * pduFirst,
	BYTE * pduLast,
	const std::string & text
	)
{
	_DEVIO_VALUE * devioValue;

	if ( !m_devioValueBuffer.get() )
	{
		if ( !DevIOIENapbusPduValue::canDecodeToString( m_napbusDataStorageType ) )
		{
			return FALSE;
		}

		// Allouer un _DEVIO_VALUE capable de recevoir le texte du champ
		size_t valueTextSize;

		if ( DevIOIENapbusPduValue::isScalar( m_napbusDataStorageType ) )
		{
			valueTextSize = DevIOIENapbusPduValue::stringLengthMaxForScalar;
		}
		else
		{
			valueTextSize = m_napbusDataSize;
		}

		size_t devioValueSize = sizeof(_DEVIO_VALUE) + valueTextSize;
		m_devioValueBuffer = PBuffer( new BYTE[devioValueSize] );
		memset(m_devioValueBuffer.get(), 0, devioValueSize);

		devioValue = reinterpret_cast<_DEVIO_VALUE *>( m_devioValueBuffer.get() );

		devioValue->sBuffer.usObjectType = DEVIO_DATA_CHAR;
		devioValue->sBuffer.usLengthMax = static_cast<USHORT>(valueTextSize);
		devioValue->sBuffer.pvData = &devioValue->sBuffer.pvData + 1;
	}
	else
	{
		devioValue = reinterpret_cast<_DEVIO_VALUE *>( m_devioValueBuffer.get() );
	}

	DevIOIENapbusPduValue value(DEVIO_DATA_ARRAY, *devioValue);

	USHORT usErreur = decodePduField(pduFirst, pduLast, value);
	if ( usErreur != DEVIO_OK ) return FALSE;

	return text == std::string( (PCSTR) devioValue->sBuffer.pvData, devioValue->sBuffer.usLength );
}

BYTE DevIOIENapbusRecordField::storageType() const
{
	return m_napbusDataStorageType;
}

BYTE DevIOIENapbusRecordField::logicalType() const
{
	return m_napbusDataLogicalType;
}

const std::string & DevIOIENapbusRecordField::napbusDataName() const
{
	return m_napbusDataName;
}

const std::string & DevIOIENapbusRecordField::logicalDataName() const
{
	return m_logicalDataName;
}

std::ostream & operator<<(std::ostream & os, const DevIOIENapbusRecordField & recordField)
{
	os	<< static_cast<UINT>( recordField.m_napbusDataStorageType ) << "\t\t| "
		<< static_cast<UINT>( recordField.m_napbusDataLogicalType ) << "\t\t| "
		<< recordField.m_logicalDataName;
	return os;
}

//-----------------------------------------------------------------------------
// class DevIOIENapbusRecordStruct
//-----------------------------------------------------------------------------
DevIOIENapbusRecordStruct::DevIOIENapbusRecordStruct()
	: m_offsetUnit( OffsetInField )
	, m_nextFieldOffset(0)
	, m_lastDataBitType(DevIOIENapbusRecordField::TypeNotBit)
	, m_nextBitIndex(0)
	, m_size( 0 )
{
}

VOID DevIOIENapbusRecordStruct::setOffsetUnitInByte()
{
	m_offsetUnit = OffsetInByte;
}

USHORT DevIOIENapbusRecordStruct::setRecordStruct(
	DevIOIENapbusEquipment & equipment,
	BYTE * pduFirst,
	BYTE * pduLast
	)
{
	USHORT currentFieldOffset = m_nextFieldOffset;

	// Pour chaque champ
	while ( pduFirst < pduLast )
	{
		// Lire le champ
		DevIOIENapbusRecordField field;
		BYTE * pduFieldIt = pduFirst;

		USHORT usErreur = field.setFieldStruct(	equipment,
												pduFieldIt,
												pduLast,
												m_size,
												m_lastDataBitType,
												m_nextBitIndex );
		if ( usErreur == DEVIO_TOO_SMALL && m_nextFieldOffset != currentFieldOffset )
		{
			// Ce champ a été tronqué à la fin de cette trame.
			// Ce champ sera le 1er dans la prochaine trame
			DevIOScreenMsg(DEVIO_SCR_BLACK, " => retrying...");
			return DEVIO_OK;
		}
		if ( usErreur != DEVIO_OK ) return usErreur;

		// Vérifier que ce champ n'est pas déja présent
		BYTE unused;
		if ( findColumnByName(field.logicalDataName(), unused) )
		{
			// Ce champ est un doublon. Il marque donc la fin de la structure
			DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Duplicated field interpreted as end of structure");
			return DEVIO_ALREADY;
		}

		// Ajouter le champ
		m_fields.push_back( field );
		m_size = field.nextDataOffset();
		m_lastDataBitType = field.lastDataBitType();
		m_nextBitIndex = field.nextDataBitIndex();

		if ( m_offsetUnit == OffsetInByte )
		{
			m_nextFieldOffset += pduFieldIt - pduFirst;
		}
		else // m_offsetUnit == OffsetInField
		{
			m_nextFieldOffset += 1;
		}

		// Passer au champ suivant
		pduFirst = pduFieldIt;
	}

	return DEVIO_OK;
}

USHORT DevIOIENapbusRecordStruct::nextFieldOffset() const
{
	return m_nextFieldOffset;
}

BYTE DevIOIENapbusRecordStruct::fieldCount() const
{
	return static_cast<BYTE>(m_fields.size());
}

LONG DevIOIENapbusRecordStruct::size() const
{
	return m_size;
}

BOOL DevIOIENapbusRecordStruct::findColumnByName(const std::string & name, BYTE & index)
{
	index = 0;
	for ( Fields::const_iterator it = m_fields.begin(); it != m_fields.end(); ++it )
	{
		if ( *it == name ) return TRUE;
		index++;
	}
	return FALSE;
}

USHORT DevIOIENapbusRecordStruct::decodePduField(
	BYTE * pduFirst,
	BYTE * pduLast,
	BYTE index,
	DevIOIENapbusPduValue & value
	)
{
	return m_fields[index].decodePduField(pduFirst, pduLast, value);
}

BOOL DevIOIENapbusRecordStruct::pduFieldEqualText(
	BYTE * pduFirst,
	BYTE * pduLast,
	BYTE index,
	const std::string & text
	)
{
	return m_fields[index].pduFieldEqualText(pduFirst, pduLast, text);
}

DevIOIENapbusRecordStruct::const_iterator DevIOIENapbusRecordStruct::begin() const
{
	return m_fields.begin();
}

DevIOIENapbusRecordStruct::const_iterator DevIOIENapbusRecordStruct::end() const
{
	return m_fields.end();
}

std::ostream & operator<<(std::ostream & os, const DevIOIENapbusRecordStruct & recordStruct)
{
	os	<< "Offset unit: "
		<< ( recordStruct.m_offsetUnit == DevIOIENapbusRecordStruct::OffsetInByte ? "byte" : "field" )
		<< std::endl
		<< "Record size: " << recordStruct.m_size << std::endl
		<< std::endl
		<< "Index" << "\t| "
		<< "Storage type" << "\t| "
		<< "Logical type" << "\t| "
		<< "Name" << std::endl
		<< std::endl;

	size_t index = 0;
	for (	DevIOIENapbusRecordStruct::Fields::const_iterator it = recordStruct.m_fields.begin();
			it != recordStruct.m_fields.end();
			++it )
	{
		os << index << "\t| " << *it << std::endl;
		index++;
	}

	return os;
}
