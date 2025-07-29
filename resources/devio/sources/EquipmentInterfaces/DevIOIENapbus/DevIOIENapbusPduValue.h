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

#ifndef DevIOIENapbusPduValue_h
#define DevIOIENapbusPduValue_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
}

#include <sstream>

//-----------------------------------------------------------------------------
/// @brief Représente le type d'une valeur DevIO
class DevIOIENapbusDevioType
{
	public:
		DevIOIENapbusDevioType(USHORT aType = DEVIO_MAX_OBJECTS, USHORT aBufferType = DEVIO_MAX_OBJECTS, USHORT aBufferLengthMax = 0);
		DevIOIENapbusDevioType(USHORT aType, const _DEVIO_VALUE & aDevioValue);

		DevIOIENapbusDevioType & operator=(USHORT aType);

		e_DEVIO_Objects type;
		e_DEVIO_Objects bufferType;
		USHORT			bufferLengthMax;
};

//-----------------------------------------------------------------------------
/// @brief Représente une valeur DevIO codée dans un PDU napbus
class DevIOIENapbusPduValue
{
	public:
		DevIOIENapbusPduValue(USHORT devioType, _DEVIO_VALUE & devioValue, BOOL booleanInverse = FALSE);

		USHORT decode(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType, USHORT bitIndex = 0);
		USHORT encode(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType, USHORT * pPduLen) const;

		enum PhysicalDataType
		{
			TypeBoolean	= 00,
			TypeByte	= 01,
			TypeChar	= 02,
			TypeInt16	= 03,
			TypeWord	= 05,
			TypeIWord	= 15,
			TypeLong	= 04,
			TypeDWord	= 28,
			TypeReal	= 06,
			TypeIEEE	= 26,
			TypeDouble	= 27,
			TypeRBCD	= 14,
			TypeRBCD3	= 18,
			TypeStrin0	= 13,
			TypePString	= 32,
			TypeDate	= 07,
			TypeTimeT	= 31,
			TypeDateJ	= 16,
			TypeLHeure	= 17,
			TypeVariant	= 33,
			TypeBBT		= 19,
			TypeBWD		= 20
		};

		enum LogicalDataType
		{
			LogicalTypeValue		= 26,
			LogicalTypeCptTps		= 45,
			LogicalTypeCptImp		= 46,

			LogicalTypeFieldOpSans		= 19,	// No
			LogicalTypeFieldOpMin		= 171,	// Minima
			LogicalTypeFieldOpMax		= 172,	// Maxima
			LogicalTypeFieldOpMoy		= 173,	// Average
			LogicalTypeFieldOpOn		= 174,	// Time_sup_0
			LogicalTypeFieldOpOff		= 175,	// Time_to_0
			LogicalTypeFieldOpFront		= 176,	// EdgeCounter
			LogicalTypeFieldOpDelta		= 177,	// Different
			LogicalTypeFieldOpRaz		= 178,	// CounterInit
			LogicalTypeFieldOpEcart		= 179,	// stddeviation
		};

		static const USHORT	variantStringSize;

		static BOOL canDecodeToString(BYTE napbusDataType);
		static BOOL isScalar(BYTE napbusDataType);
		static USHORT physicalDataTypeSize(PhysicalDataType physicalDataType, USHORT arraySizeMax = 0);
		static BOOL deduceXflowPhysicalTypeFromDevioType(PhysicalDataType & physicalDataType, DevIOIENapbusDevioType devioType);
		static BOOL deduceDevioTypeFromPhysicalType(DevIOIENapbusDevioType & devioType, PhysicalDataType physicalDataType);

		static const USHORT stringLengthMaxForScalar;

	private:
		USHORT decodeVariant(BYTE * pduFirst, BYTE * pduLast, USHORT bitIndex = 0);
		USHORT decodeFixed(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType, USHORT bitIndex = 0);
		USHORT decodeString(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType);
		USHORT decodeIWord(BYTE * pduFirst, BYTE * pduLast);
		USHORT decodeRBCD(BYTE * pduFirst, BYTE * pduLast);
		USHORT decodeRBCD3(BYTE * pduFirst, BYTE * pduLast);
		USHORT decodeDate(BYTE * pduFirst, BYTE * pduLast);
		USHORT decodeTimeT(BYTE * pduFirst, BYTE * pduLast);
		USHORT decodeBBT(BYTE * pduFirst, BYTE * pduLast, USHORT bitIndex);
		USHORT decodeBWD(BYTE * pduFirst, BYTE * pduLast, USHORT bitIndex);

		USHORT encodeVariant(BYTE * pduFirst, BYTE * pduLast, USHORT * pPduLen) const;
		USHORT encodeFixed(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType, USHORT * pPduLen) const;
		USHORT encodeIWord(BYTE * pduFirst, BYTE * pduLast, USHORT * pPduLen) const;
		USHORT encodeRBCD(BYTE * pduFirst, BYTE * pduLast, USHORT * pPduLen) const;
		USHORT encodeRBCD3(BYTE * pduFirst, BYTE * pduLast, USHORT * pPduLen) const;
		USHORT encodeString(BYTE * pduFirst, BYTE * pduLast, BYTE napbusDataType, USHORT * pPduLen) const;

		e_DEVIO_Objects	m_devioType;
		_DEVIO_VALUE &	m_devioValue;
		BOOL m_booleanInverse;

		static const USHORT	m_napbusVariantSize;
		static const ULONG	m_secondsFrom1970To1980;
};


//-----------------------------------------------------------------------------
// Fonctions génériques de conversion
//-----------------------------------------------------------------------------

template <class DataPduType>
USHORT DevIOIENapbusCValueToDevioValue(
	const DataPduType & dataPduValue,
	e_DEVIO_Objects devioType,
	_DEVIO_VALUE & devioValue,
	BOOL booleanInverse
	)
{
	// Convertir le DataPduType en type DevIO
	switch ( devioType )
	{
		case DEVIO_DATA_BOOL:
			devioValue.b = (static_cast<BYTE>(dataPduValue) & 1) ? !booleanInverse : booleanInverse;
			break;

		case DEVIO_DATA_BYTE:
			devioValue.by = dataPduValue;
			break;

		case DEVIO_DATA_UCHAR:
			devioValue.uc = dataPduValue;
			break;

		case DEVIO_DATA_CHAR:
			devioValue.c = dataPduValue;
			break;

		case DEVIO_DATA_USHORT:
			devioValue.us = dataPduValue;
			break;

		case DEVIO_DATA_SHORT:
			devioValue.s = dataPduValue;
			break;

		case DEVIO_DATA_UINT:
			devioValue.ui = dataPduValue;
			break;

		case DEVIO_DATA_INT:
			devioValue.i = dataPduValue;
			break;

		case DEVIO_DATA_ULONG:
			devioValue.ul = dataPduValue;
			break;

		case DEVIO_DATA_LONG:
			devioValue.l = dataPduValue;
			break;

		case DEVIO_DATA_FLOAT:
			devioValue.f = dataPduValue;
			break;

		case DEVIO_DATA_DOUBLE:
			devioValue.d = dataPduValue;
			break;

		case DEVIO_DATA_ARRAY:
			switch ( devioValue.sBuffer.usObjectType )
			{
				case DEVIO_DATA_BYTE:
				case DEVIO_DATA_UCHAR:
				case DEVIO_DATA_CHAR:
				{
					std::ostringstream os;
					os << dataPduValue;
					std::string valueText = os.str();

					BYTE * devioFirst = reinterpret_cast<BYTE *>( devioValue.sBuffer.pvData );
					BYTE * devioLast = devioFirst + devioValue.sBuffer.usLengthMax;
					BYTE * devioIt = devioFirst;
					std::string::const_iterator valueIt = valueText.begin();

					while ( valueIt != valueText.end() && devioIt != devioLast )
					{
						*devioIt = *valueIt;

						++valueIt;
						++devioIt;
					}

					devioValue.sBuffer.usLength = devioIt - devioFirst;

					break;
				}

				default:
					DevIOScreenMsg(DEVIO_SCR_RED,
						"\n Error: the DevIO type array of %s is not supported",
						DevIOObjectType2Text( (e_DEVIO_Objects) devioValue.sBuffer.usObjectType ) );
					return DEVIO_NOT_SUPPORTED;
			}
			break;

		default:
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: the DevIO type %s is not supported",
				DevIOObjectType2Text( devioType ) );
			return DEVIO_NOT_SUPPORTED;
	}

	return DEVIO_OK;
}

template <class DataPduType>
USHORT DevIOIENapbusPduValueDecodeNumeric(
	const DataPduType * pDataPduValue,
	const BYTE * pduLast,
	e_DEVIO_Objects devioType,
	_DEVIO_VALUE & devioValue,
	BOOL booleanInverse
	)
{
	// Lire la valeur de la variable
	if ( reinterpret_cast<const BYTE *>(pDataPduValue + 1) > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad PDU Length");
		return DEVIO_NO_OK;
	}

	return DevIOIENapbusCValueToDevioValue(*pDataPduValue, devioType, devioValue, booleanInverse);
}

template <class DataPduType>
USHORT DevIOIENapbusDevioValueToCValue(
	DataPduType & dataPduValue,
	e_DEVIO_Objects devioType,
	_DEVIO_VALUE & devioValue
	)
{
	// Convertir le type DevIO en DataPduType
	switch ( devioType )
	{
		case DEVIO_DATA_BOOL:
			dataPduValue = (devioValue.b ? 1 : 0);
			break;

		case DEVIO_DATA_BYTE:
			dataPduValue = devioValue.by;
			break;

		case DEVIO_DATA_UCHAR:
			dataPduValue = devioValue.uc;
			break;

		case DEVIO_DATA_CHAR:
			dataPduValue = devioValue.c;
			break;

		case DEVIO_DATA_USHORT:
			dataPduValue = devioValue.us;
			break;

		case DEVIO_DATA_SHORT:
			dataPduValue = devioValue.s;
			break;

		case DEVIO_DATA_UINT:
			dataPduValue = devioValue.ui;
			break;

		case DEVIO_DATA_INT:
			dataPduValue = devioValue.i;
			break;

		case DEVIO_DATA_ULONG:
			dataPduValue = devioValue.ul;
			break;

		case DEVIO_DATA_LONG:
			dataPduValue = devioValue.l;
			break;

		case DEVIO_DATA_FLOAT:
			dataPduValue = devioValue.f;
			break;

		case DEVIO_DATA_DOUBLE:
			dataPduValue = devioValue.d;
			break;

		default:
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Error: the DevIO type %s is not supported",
				DevIOObjectType2Text( devioType ) );
			return DEVIO_BAD_CONFIG;
	}

	return DEVIO_OK;
}

template <class DataPduType>
USHORT DevIOIENapbusPduValueEncodeNumeric(
	DataPduType & dataPduValue,
	BYTE * pduLast,
	e_DEVIO_Objects devioType,
	_DEVIO_VALUE & devioValue,
	USHORT * pPduLen
	)
{
	// Ecrire la valeur de la variable
	if ( reinterpret_cast<BYTE *>(&dataPduValue + 1) > pduLast )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Frame Size too small");
		return DEVIO_BAD_CONFIG;
	}

	// Taille de la valeur de la variable
	if ( pPduLen ) *pPduLen += sizeof(DataPduType);

	return DevIOIENapbusDevioValueToCValue(dataPduValue, devioType, devioValue);
}

#endif // DevIOIENapbusPduValue_h
