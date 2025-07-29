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
   #pragma warning( disable : 4244 4275 4251)
#endif

#include <time.h>
#include <iomanip>

#include "DevIOIENapbusPduValue.h"
#include "DevIOIENapbusHorodate.h"


//-----------------------------------------------------------------------------
// class DevIOIENapbusDevioType
//-----------------------------------------------------------------------------
DevIOIENapbusDevioType::DevIOIENapbusDevioType(USHORT aType, USHORT aBufferType, USHORT aBufferLengthMax)
	: type( (e_DEVIO_Objects) aType )
	, bufferType( (e_DEVIO_Objects) aBufferType )
	, bufferLengthMax( aBufferLengthMax )
{
}

DevIOIENapbusDevioType::DevIOIENapbusDevioType(USHORT aType, const _DEVIO_VALUE & aDevioValue)
	: type( (e_DEVIO_Objects) aType )
	, bufferType( (e_DEVIO_Objects) aDevioValue.sBuffer.usObjectType )
	, bufferLengthMax( aDevioValue.sBuffer.usLengthMax )
{
}

DevIOIENapbusDevioType & DevIOIENapbusDevioType::operator=(USHORT aType)
{
	type = (e_DEVIO_Objects) aType;
	bufferType = DEVIO_MAX_OBJECTS;
	bufferLengthMax = 0;
	return *this;
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusPduValue
//-----------------------------------------------------------------------------
const USHORT	DevIOIENapbusPduValue::stringLengthMaxForScalar	= 32;

const USHORT	DevIOIENapbusPduValue::m_napbusVariantSize		= 10;
const USHORT	DevIOIENapbusPduValue::variantStringSize		= 8;
const ULONG		DevIOIENapbusPduValue::m_secondsFrom1970To1980	= (365 * 10 + 1) * 24 * 3600;

DevIOIENapbusPduValue::DevIOIENapbusPduValue(USHORT devioType, _DEVIO_VALUE & devioValue, BOOL booleanInverse)
	: m_devioType( (e_DEVIO_Objects) devioType )
	, m_devioValue( devioValue )
	, m_booleanInverse( booleanInverse )
{
}

BOOL DevIOIENapbusPduValue::canDecodeToString(BYTE napbusDataType)
{
	switch ( napbusDataType )
	{
		case TypeBoolean:
		case TypeByte:
		case TypeChar:
		case TypeInt16:
		case TypeWord:
		case TypeLong:
		case TypeDWord:
		case TypeReal:
		case TypeIEEE:
		case TypeDouble:
		case TypeIWord:
		case TypeRBCD:
		case TypeRBCD3:
		case TypeStrin0:
		case TypePString:
		case TypeDateJ:
		case TypeLHeure: return TRUE;

		default: return FALSE;
	}
}

BOOL DevIOIENapbusPduValue::isScalar(BYTE napbusDataType)
{
	switch ( napbusDataType )
	{
		case TypeBoolean:
		case TypeByte:
		case TypeChar:
		case TypeInt16:
		case TypeWord:
		case TypeLong:
		case TypeDWord:
		case TypeReal:
		case TypeIEEE:
		case TypeDouble:
		case TypeIWord:
		case TypeRBCD:
		case TypeRBCD3: return TRUE;

		default: return FALSE;
	}
}

USHORT DevIOIENapbusPduValue::physicalDataTypeSize(PhysicalDataType physicalDataType, USHORT arraySizeMax)
{
	switch ( physicalDataType )
	{
		case TypeBoolean:	return 1;
		case TypeByte:		return 1;
		case TypeChar:		return 1;
		case TypeInt16:		return 2;
		case TypeWord:		return 2;
		case TypeIWord:		return 2;
		case TypeLong:		return 4;
		case TypeDWord:		return 4;
		case TypeReal:		return 4;
		case TypeIEEE:		return 4;
		case TypeDouble:	return 8;
		case TypeRBCD:		return 6;
		case TypeRBCD3:		return 3;
		case TypeStrin0:
		case TypePString:	return arraySizeMax;
		case TypeDate:		return 6;
		case TypeTimeT:		return 4;
		case TypeDateJ:
		case TypeLHeure:	return arraySizeMax;
		case TypeVariant:	return m_napbusVariantSize;

		default: return 0;
	}
}

BOOL DevIOIENapbusPduValue::deduceXflowPhysicalTypeFromDevioType(PhysicalDataType & physicalDataType, DevIOIENapbusDevioType devioType)
{
	switch ( devioType.type )
	{
		case DEVIO_DATA_BOOL:	physicalDataType = TypeBoolean; return TRUE;
		case DEVIO_DATA_BYTE:	physicalDataType = TypeByte; return TRUE;
		case DEVIO_DATA_UCHAR:	physicalDataType = TypeByte; return TRUE;
		case DEVIO_DATA_CHAR:	physicalDataType = TypeChar; return TRUE;
		case DEVIO_DATA_USHORT:	physicalDataType = TypeWord; return TRUE;
		case DEVIO_DATA_SHORT:	physicalDataType = TypeInt16; return TRUE;
		case DEVIO_DATA_UINT:	physicalDataType = TypeDWord; return TRUE;
		case DEVIO_DATA_INT:	physicalDataType = TypeLong; return TRUE;
		case DEVIO_DATA_ULONG:	physicalDataType = TypeDWord; return TRUE;
		case DEVIO_DATA_LONG:	physicalDataType = TypeLong; return TRUE;
		case DEVIO_DATA_FLOAT:	physicalDataType = TypeIEEE; return TRUE;
		case DEVIO_DATA_DOUBLE:	physicalDataType = TypeDouble; return TRUE;

		case DEVIO_DATA_ARRAY:
			{
				switch ( devioType.bufferType )
				{
					case DEVIO_DATA_BYTE:
					case DEVIO_DATA_UCHAR:
					case DEVIO_DATA_CHAR:	physicalDataType = TypeStrin0; return TRUE;

					default:
						DevIOScreenMsg(DEVIO_SCR_RED,
							"\n Error: the DevIO type array of %s is not supported",
							DevIOObjectType2Text( devioType.bufferType ) );
						return FALSE;
				}
			}

		default:
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: the DevIO type %s is not supported",
				DevIOObjectType2Text( devioType.type ) );
			return FALSE;
	}
}

BOOL DevIOIENapbusPduValue::deduceDevioTypeFromPhysicalType(DevIOIENapbusDevioType & devioType, PhysicalDataType physicalDataType)
{
	switch ( physicalDataType )
	{
		case TypeBoolean:	devioType = DEVIO_DATA_BOOL; return TRUE;
		case TypeByte:		devioType = DEVIO_DATA_BYTE; return TRUE;
		case TypeChar:		devioType = DEVIO_DATA_CHAR; return TRUE;
		case TypeInt16:		devioType = DEVIO_DATA_SHORT; return TRUE;
		case TypeWord:		devioType = DEVIO_DATA_USHORT; return TRUE;
		case TypeIWord:		devioType = DEVIO_DATA_USHORT; return TRUE;
		case TypeLong:		devioType = DEVIO_DATA_LONG; return TRUE;
		case TypeDWord:		devioType = DEVIO_DATA_ULONG; return TRUE;
		case TypeReal:		devioType = DEVIO_DATA_FLOAT; return TRUE;
		case TypeIEEE:		devioType = DEVIO_DATA_FLOAT; return TRUE;
		case TypeDouble:	devioType = DEVIO_DATA_DOUBLE; return TRUE;
		case TypeRBCD:		devioType = DEVIO_DATA_DOUBLE; return TRUE;
		case TypeRBCD3:		devioType = DEVIO_DATA_FLOAT; return TRUE;
		case TypeStrin0:
		case TypePString:	devioType = DevIOIENapbusDevioType(DEVIO_DATA_ARRAY, DEVIO_DATA_CHAR); return TRUE;
		case TypeDateJ:
		case TypeLHeure:	devioType = DevIOIENapbusDevioType(DEVIO_DATA_ARRAY, DEVIO_DATA_BYTE); return TRUE;
		case TypeBBT:		devioType = DEVIO_DATA_BOOL; return TRUE;
		case TypeBWD:		devioType = DEVIO_DATA_BOOL; return TRUE;

		default:
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: the physical type %d is not supported",
				physicalDataType);
			return FALSE;
	}
}

USHORT DevIOIENapbusPduValue::decode(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType, USHORT bitIndex)
{
	if ( napbusDataType == TypeVariant )
	{
		return decodeVariant(pduFirst, pduLast, bitIndex);
	}

	return decodeFixed(pduFirst, pduLast, napbusDataType, bitIndex);
}

USHORT DevIOIENapbusPduValue::decodeVariant(BYTE * pduFirst, BYTE * pduLast, USHORT bitIndex)
{
	BYTE * pduVariantLast = pduFirst + m_napbusVariantSize;
	if ( pduVariantLast > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	// Lire le sous-type du variant
	BYTE napbusDataType = *pduFirst++;

	// Ignorer la longueur du variant
	pduFirst++;

	// Décoder la valeur du variant
	return decodeFixed(pduFirst, pduVariantLast, napbusDataType, bitIndex);
}

USHORT DevIOIENapbusPduValue::decodeFixed(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType, USHORT bitIndex)
{
	#define DEVIOIE_NAPBUS_DECODE_NUMERIC( DataPduType ) \
		DevIOIENapbusPduValueDecodeNumeric( \
			reinterpret_cast<const DataPduType *>( pduFirst ), \
			pduLast, \
			m_devioType, \
			m_devioValue, \
			m_booleanInverse )

	switch ( napbusDataType )
	{
		case TypeBoolean:	return DEVIOIE_NAPBUS_DECODE_NUMERIC( BYTE );
		case TypeByte:		return DEVIOIE_NAPBUS_DECODE_NUMERIC( BYTE );
		case TypeChar:		return DEVIOIE_NAPBUS_DECODE_NUMERIC( signed char );
		case TypeInt16:		return DEVIOIE_NAPBUS_DECODE_NUMERIC( SHORT );
		case TypeWord:		return DEVIOIE_NAPBUS_DECODE_NUMERIC( USHORT );
		case TypeLong:		return DEVIOIE_NAPBUS_DECODE_NUMERIC( LONG );
		case TypeDWord:		return DEVIOIE_NAPBUS_DECODE_NUMERIC( ULONG );
		case TypeReal:		return DEVIOIE_NAPBUS_DECODE_NUMERIC( FLOAT );
		case TypeIEEE:		return DEVIOIE_NAPBUS_DECODE_NUMERIC( FLOAT );
		case TypeDouble:	return DEVIOIE_NAPBUS_DECODE_NUMERIC( DOUBLE );
		case TypeIWord:		return decodeIWord(pduFirst, pduLast);
		case TypeRBCD:		return decodeRBCD(pduFirst, pduLast);
		case TypeRBCD3:		return decodeRBCD3(pduFirst, pduLast);
		case TypeStrin0:
		case TypePString:
		case TypeDateJ:
		case TypeLHeure:	return decodeString(pduFirst, pduLast, napbusDataType);
		case TypeDate:		return decodeDate(pduFirst, pduLast);
		case TypeTimeT:		return decodeTimeT(pduFirst, pduLast);
		case TypeBBT:		return decodeBBT(pduFirst, pduLast, bitIndex);
		case TypeBWD:		return decodeBWD(pduFirst, pduLast, bitIndex);

		default:
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: the physical type %d is not supported",
				napbusDataType);
			return DEVIO_NOT_SUPPORTED;
	}

	#undef DEVIOIE_NAPBUS_DECODE_NUMERIC
}

USHORT DevIOIENapbusPduValue::decodeIWord(BYTE * pduFirst, BYTE * pduLast)
{
	if ( pduFirst + sizeof(USHORT) > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	USHORT pduValue;
	BYTE *pduValueByte = reinterpret_cast<BYTE *>( &pduValue );

	pduValueByte[0] = pduFirst[1];
	pduValueByte[1] = pduFirst[0];

	return DevIOIENapbusCValueToDevioValue(pduValue, m_devioType, m_devioValue, m_booleanInverse);
}

USHORT DevIOIENapbusPduValue::decodeString(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType)
{
	if ( m_devioType != DEVIO_DATA_ARRAY )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: the DevIO type %s is not supported",
			DevIOObjectType2Text( m_devioType ) );
		return DEVIO_NOT_SUPPORTED;
	}

	switch ( m_devioValue.sBuffer.usObjectType )
	{
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
		{
			// Copier les caractères
			BYTE * devioFirst = reinterpret_cast<BYTE *>( m_devioValue.sBuffer.pvData );
			BYTE * devioLast = devioFirst + m_devioValue.sBuffer.usLengthMax;
			BYTE * devioIt = devioFirst;

			while (	pduFirst < pduLast &&
					devioIt < devioLast &&
					(napbusDataType != TypePString || *pduFirst != '\0') )
			{
				*devioIt = *pduFirst;

				pduFirst++;
				devioIt++;
			}

			m_devioValue.sBuffer.usLength = devioIt - devioFirst;

			if ( napbusDataType == TypeStrin0 )
			{
				devioLast = devioFirst + m_devioValue.sBuffer.usLength;

				for ( devioIt = devioFirst; devioIt != devioLast; ++devioIt )
				{
					if ( *devioIt == '\0' )
					{
						m_devioValue.sBuffer.usLength = devioIt - devioFirst;
						break;
					}
				}
			}

			return DEVIO_OK;
		}

		default:
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: the DevIO type array of %s is not supported",
				DevIOObjectType2Text( (e_DEVIO_Objects) m_devioValue.sBuffer.usObjectType ) );
			return DEVIO_NOT_SUPPORTED;
	}
}

USHORT DevIOIENapbusPduValue::decodeRBCD(BYTE * pduFirst, BYTE * pduLast)
{
	if ( pduFirst + 6 > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	// Convertir de BCD en binaire
	std::stringstream ss;

	// Signe
	if ( pduFirst[4] ) ss << "-";

	// Mantisse
	ss << "0.";
	BYTE * pduMantissaLast = pduFirst + 4;
	while ( pduFirst != pduMantissaLast )
	{
		UINT digit = *pduFirst >> 4;
		ss << digit;

		digit = *pduFirst & 0x0F;
		ss << digit;

		pduFirst++;
	}

	// Ignorer le signe
	pduFirst++;

	// Puissance
	INT exponent = *pduFirst;
	exponent -= 0x80;
	ss << "e" << exponent;

	// Obtenir la valeur binaire
	DOUBLE binaryValue;
	ss >> binaryValue;

	if ( !ss )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n PDU value is not a valid BCD6");
		return DEVIO_NO_OK;
	}

	return DevIOIENapbusCValueToDevioValue(binaryValue, m_devioType, m_devioValue, m_booleanInverse);
}

USHORT DevIOIENapbusPduValue::decodeRBCD3(BYTE * pduFirst, BYTE * pduLast)
{
	if ( pduFirst + 3 > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	// Convertir de BCD en binaire
	std::stringstream ss;

	// Signe
	if ( pduFirst[2] & 0x80 ) ss << "-";

	// Mantisse
	ss << "0.";
	BYTE * pduMantissaLast = pduFirst + 2;
	while ( pduFirst != pduMantissaLast )
	{
		UINT digit = *pduFirst >> 4;
		ss << digit;

		digit = *pduFirst & 0x0F;
		ss << digit;

		pduFirst++;
	}

	// Puissance
	INT exponent = *pduFirst & 0x7F;
	exponent -= 0x40;
	ss << "e" << exponent;

	// Obtenir la valeur binaire
	DOUBLE binaryValue;
	ss >> binaryValue;

	if ( !ss )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n PDU value is not a valid BCD3");
		return DEVIO_NO_OK;
	}

	return DevIOIENapbusCValueToDevioValue(binaryValue, m_devioType, m_devioValue, m_booleanInverse);
}

USHORT DevIOIENapbusPduValue::decodeDate(BYTE * pduFirst, BYTE * pduLast)
{
	if ( m_devioType != DEVIO_DATA_DAY_TIME )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: the DevIO type %s is not supported",
			DevIOObjectType2Text( m_devioType ) );
		return DEVIO_NOT_SUPPORTED;
	}

	DevIOIENapbusHorodate horodate;

	USHORT usErreur = horodate.decode(pduFirst, pduLast);
	if ( usErreur != DEVIO_OK )
		return usErreur;

	m_devioValue.sTime = horodate;

	return DEVIO_OK;
}

USHORT DevIOIENapbusPduValue::decodeTimeT(BYTE * pduFirst, BYTE * pduLast)
{
	if ( m_devioType != DEVIO_DATA_DAY_TIME )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: the DevIO type %s is not supported",
			DevIOObjectType2Text( m_devioType ) );
		return DEVIO_NOT_SUPPORTED;
	}

	if ( pduFirst + sizeof(ULONG) > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	time_t localTime = reinterpret_cast<const ULONG &>( *pduFirst ) + m_secondsFrom1970To1980;

	// Convertir de local en utc
	tm * pTm = gmtime( &localTime );
	if ( !pTm ) 
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n PDU value is not a valid time");
		return DEVIO_NO_OK;
	}

	pTm->tm_isdst = -1;
	m_devioValue.sTime.ulTimeT = mktime( pTm );
	if ( m_devioValue.sTime.ulTimeT == (time_t) -1 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n PDU value is not a valid time");
		return DEVIO_NO_OK;
	}

	m_devioValue.sTime.usMs = 0;

	return DEVIO_OK;
}

USHORT DevIOIENapbusPduValue::decodeBBT(BYTE * pduFirst, BYTE * pduLast, USHORT bitIndex)
{
	if ( pduFirst + 1 > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	// Obtenir la valeur booléenne
	BOOL boolValue = *pduFirst & (1 << bitIndex) ? TRUE : FALSE;

	return DevIOIENapbusCValueToDevioValue(boolValue, m_devioType, m_devioValue, m_booleanInverse);
}

USHORT DevIOIENapbusPduValue::decodeBWD(BYTE * pduFirst, BYTE * pduLast, USHORT bitIndex)
{
	if ( pduFirst + 2 > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	// Obtenir la valeur booléenne
	BOOL boolValue = reinterpret_cast<USHORT &>(*pduFirst) & (1 << bitIndex) ? TRUE : FALSE;

	return DevIOIENapbusCValueToDevioValue(boolValue, m_devioType, m_devioValue, m_booleanInverse);
}

USHORT DevIOIENapbusPduValue::encode(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType, USHORT * pPduLen) const
{
	if ( napbusDataType == TypeVariant )
	{
		return encodeVariant(pduFirst, pduLast, pPduLen);
	}

	return encodeFixed(pduFirst, pduLast, napbusDataType, pPduLen);
}

USHORT DevIOIENapbusPduValue::encodeVariant(BYTE * pduFirst, BYTE * pduLast, USHORT * pPduLen) const
{
	BYTE * pduVariantLast = pduFirst + m_napbusVariantSize;
	if ( pduVariantLast > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Frame Size too small");
		return DEVIO_BAD_CONFIG;
	}

	// Spécifier la taille (fixe) du variant
	if ( pPduLen ) *pPduLen += m_napbusVariantSize;

	// Déduire le sous-type du variant (XFLOW) à partir du type DevIO
	PhysicalDataType physicalDataType;
	if ( !deduceXflowPhysicalTypeFromDevioType(physicalDataType, DevIOIENapbusDevioType(m_devioType, m_devioValue)) )
	{
		return DEVIO_BAD_CONFIG;
	}

	BYTE napbusDataType = physicalDataType;

	// Ecrire le sous-type du variant
	*pduFirst++ = napbusDataType;

	// Ecrire la longueur du variant (début)
	BYTE * pVariantDataSize = pduFirst++;
	USHORT usVariantDataSize = 0;

	// Encoder la valeur du variant
	USHORT usErreur = encodeFixed(pduFirst, pduVariantLast, napbusDataType, &usVariantDataSize);
	if ( usErreur != DEVIO_OK )
		return usErreur;

	// Ecrire la longueur du variant (fin)
	*pVariantDataSize = usVariantDataSize;

	return usErreur;
}

USHORT DevIOIENapbusPduValue::encodeFixed(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType, USHORT * pPduLen) const
{
	#define DEVIOIE_NAPBUS_ENCODE_NUMERIC( DataPduType ) \
		DevIOIENapbusPduValueEncodeNumeric( \
			reinterpret_cast<DataPduType &>( *pduFirst ), \
			pduLast, \
			m_devioType, \
			m_devioValue, \
			pPduLen )

	switch ( napbusDataType )
	{
		case TypeBoolean:	return DEVIOIE_NAPBUS_ENCODE_NUMERIC( BYTE );
		case TypeByte:		return DEVIOIE_NAPBUS_ENCODE_NUMERIC( BYTE );
		case TypeChar:		return DEVIOIE_NAPBUS_ENCODE_NUMERIC( signed char );
		case TypeInt16:		return DEVIOIE_NAPBUS_ENCODE_NUMERIC( SHORT );
		case TypeWord:		return DEVIOIE_NAPBUS_ENCODE_NUMERIC( USHORT );
		case TypeLong:		return DEVIOIE_NAPBUS_ENCODE_NUMERIC( LONG );
		case TypeDWord:		return DEVIOIE_NAPBUS_ENCODE_NUMERIC( ULONG );
		case TypeReal:		return DEVIOIE_NAPBUS_ENCODE_NUMERIC( FLOAT );
		case TypeIEEE:		return DEVIOIE_NAPBUS_ENCODE_NUMERIC( FLOAT );
		case TypeDouble:	return DEVIOIE_NAPBUS_ENCODE_NUMERIC( DOUBLE );
		case TypeIWord:		return encodeIWord(pduFirst, pduLast, pPduLen);
		case TypeRBCD:		return encodeRBCD(pduFirst, pduLast, pPduLen);
		case TypeRBCD3:		return encodeRBCD3(pduFirst, pduLast, pPduLen);
		case TypeStrin0:
		case TypePString:
		case TypeDateJ:
		case TypeLHeure:	return encodeString(pduFirst, pduLast, napbusDataType, pPduLen);

		default:
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: the physical type %d is not supported",
				napbusDataType);
			return DEVIO_BAD_CONFIG;
	}

	#undef DEVIOIE_NAPBUS_ENCODE_NUMERIC
}

USHORT DevIOIENapbusPduValue::encodeIWord(BYTE * pduFirst, BYTE * pduLast, USHORT * pPduLen) const
{
	if ( pduFirst + sizeof(USHORT) > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Frame Size too small");
		return DEVIO_BAD_CONFIG;
	}

	// Taille de la valeur de la variable
	if ( pPduLen ) *pPduLen += sizeof(USHORT);

	USHORT pduValue;

	USHORT usErreur = DevIOIENapbusDevioValueToCValue(pduValue, m_devioType, m_devioValue);
	if ( usErreur != DEVIO_OK )
		return usErreur;

	BYTE *pduValueByte = reinterpret_cast<BYTE *>( &pduValue );

	pduFirst[0] = pduValueByte[1];
	pduFirst[1] = pduValueByte[0];

	return DEVIO_OK;
}

USHORT DevIOIENapbusPduValue::encodeRBCD(BYTE * pduFirst, BYTE * pduLast, USHORT * pPduLen) const
{
	if ( pduFirst + 6 > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Frame Size too small");
		return DEVIO_BAD_CONFIG;
	}

	// Taille de la valeur de la variable
	if ( pPduLen ) *pPduLen += 6;

	// Convertir de binaire en BCD
	DOUBLE binaryValue;

	USHORT usErreur = DevIOIENapbusDevioValueToCValue(binaryValue, m_devioType, m_devioValue);
	if ( usErreur != DEVIO_OK )
		return usErreur;

	std::stringstream ss;
	ss << std::scientific << std::showpos << std::setprecision(7) << binaryValue;

	// Signe (début)
	BYTE sign;
	ss >> sign;

	// Mantisse
	bool firstDigit = true;
	BYTE * pduMantissaLast = pduFirst + 4;
	while ( pduFirst != pduMantissaLast )
	{
		BYTE highDigit;
		ss >> highDigit;
		highDigit -= '0';
		highDigit <<= 4;

		if ( firstDigit )
		{
			firstDigit = false;

			// Point décimal
			BYTE decimalPoint;
			ss >> decimalPoint;
		}

		BYTE lowDigit;
		ss >> lowDigit;
		lowDigit -= '0';

		*pduFirst++ = highDigit | lowDigit;
	}

	// Signe (fin)
	*pduFirst++ = (sign == '-') ? 1 : 0;

	// Puissance
	BYTE exponentTag;
	INT exponent;
	ss >> exponentTag >> exponent;
	exponent += 0x80 + 1;

	if ( !ss || exponentTag != 'e' || exponent < 0 || exponent > 0xFF )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Value can't be converted to a valid BCD6");
		return DEVIO_NO_OK;
	}

	*pduFirst = exponent;

	return DEVIO_OK;
}

USHORT DevIOIENapbusPduValue::encodeRBCD3(BYTE * pduFirst, BYTE * pduLast, USHORT * pPduLen) const
{
	if ( pduFirst + 3 > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Frame Size too small");
		return DEVIO_BAD_CONFIG;
	}

	// Taille de la valeur de la variable
	if ( pPduLen ) *pPduLen += 3;

	// Convertir de binaire en BCD
	DOUBLE binaryValue;

	USHORT usErreur = DevIOIENapbusDevioValueToCValue(binaryValue, m_devioType, m_devioValue);
	if ( usErreur != DEVIO_OK )
		return usErreur;

	std::stringstream ss;
	ss << std::scientific << std::showpos << std::setprecision(3) << binaryValue;

	// Signe (début)
	BYTE sign;
	ss >> sign;

	// Mantisse
	bool firstDigit = true;
	BYTE * pduMantissaLast = pduFirst + 2;
	while ( pduFirst != pduMantissaLast )
	{
		BYTE highDigit;
		ss >> highDigit;
		highDigit -= '0';
		highDigit <<= 4;

		if ( firstDigit )
		{
			firstDigit = false;

			// Point décimal
			BYTE decimalPoint;
			ss >> decimalPoint;
		}

		BYTE lowDigit;
		ss >> lowDigit;
		lowDigit -= '0';

		*pduFirst++ = highDigit | lowDigit;
	}

	// Signe (fin)
	*pduFirst = (sign == '-') ? 0x80 : 0x00;

	// Puissance
	BYTE exponentTag;
	INT exponent;
	ss >> exponentTag >> exponent;
	exponent += 0x40 + 1;

	if ( !ss || exponentTag != 'e' || exponent < 0 || exponent > 0x7F )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Value can't be converted to a valid BCD6");
		return DEVIO_NO_OK;
	}

	*pduFirst += exponent;

	return DEVIO_OK;
}

USHORT DevIOIENapbusPduValue::encodeString(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType, USHORT * pPduLen) const
{
	if ( m_devioType != DEVIO_DATA_ARRAY )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: the DevIO type %s is not supported",
			DevIOObjectType2Text( m_devioType ) );
		return DEVIO_BAD_CONFIG;
	}

	switch ( m_devioValue.sBuffer.usObjectType )
	{
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
		{
			// Copier les caractères
			BYTE * devioFirst = reinterpret_cast<BYTE *>( m_devioValue.sBuffer.pvData );
			BYTE * devioLast = devioFirst + m_devioValue.sBuffer.usLength;
			BYTE * pduIt = pduFirst;

			while ( pduIt < pduLast && devioFirst < devioLast )
			{
				if ((napbusDataType == TypePString) &&
					(*devioFirst == '\0' || (devioFirst + 1 == devioLast)))
				{
					*pduIt = '\0';
					pduIt++;
					break;
				}
				else
				{
					*pduIt = *devioFirst;
				}

				pduIt++;
				devioFirst++;
			}

			// Taille de la valeur de la variable
			if ( pPduLen ) *pPduLen += pduIt - pduFirst;

			return DEVIO_OK;
		}

		default:
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: the DevIO type array of %s is not supported",
				DevIOObjectType2Text( (e_DEVIO_Objects) m_devioValue.sBuffer.usObjectType ) );
			return DEVIO_BAD_CONFIG;
	}
}
