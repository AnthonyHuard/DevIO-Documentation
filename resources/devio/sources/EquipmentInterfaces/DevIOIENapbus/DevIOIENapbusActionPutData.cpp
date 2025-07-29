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
   #pragma warning( disable : 4786 4503 4250 4275 4251 )
#endif

#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusActionPutData.h"

#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionPutData
//-----------------------------------------------------------------------------
DevIOIENapbusActionPutData::DevIOIENapbusActionPutData(USHORT usNumberOfData)
	: DevIOIENapbusActionReadWriteData( DevIOAutoRequestGeneric::createEmptyRequest(
		DEVIO_RID_WRITE,
		sizeof(DEVIO_SRV_READWRITE) + sizeof(DEVIO_SRV_OBJECT) * usNumberOfData
		) )
	, DevIOIENapbusActionWriteData(0) // Jamais appelé
{
	m_readWriteRequest->usNumberOfData = usNumberOfData;
	m_readWriteRequest->usBlocTypeIO = DEVIO_OUTPUT;

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usTypeIO = DEVIO_OUTPUT;
	}
}

_DEVIO_VALUE & DevIOIENapbusActionPutData::value(USHORT usDataIndex)
{
	return m_readWriteRequest->sObject[usDataIndex].sValue;
}

VOID DevIOIENapbusActionPutData::setValue(USHORT usDataIndex, const DevIOIENapbusDevioValue & aValue)
{
	if ( aValue.type() == DEVIO_DATA_ARRAY )
	{
		setDataType( usDataIndex, aValue.type(), aValue->sBuffer.usLengthMax );
		value(usDataIndex).sBuffer.usObjectType = aValue->sBuffer.usObjectType;
		value(usDataIndex).sBuffer.usLength = aValue->sBuffer.usLength;
		memcpy( value(usDataIndex).sBuffer.pvData, aValue->sBuffer.pvData, value(usDataIndex).sBuffer.usLength );
	}
	else
	{
		setDataType( usDataIndex, aValue.type() );
		value(usDataIndex) = *aValue;
	}
}

VOID DevIOIENapbusActionPutData::setValue(USHORT usDataIndex, const std::string & aValue)
{
	setDataType( usDataIndex, DEVIO_DATA_ARRAY, static_cast<USHORT>(aValue.size()) );
	aValue.copy( (PSTR) value(usDataIndex).sBuffer.pvData, aValue.size() );
}

#define DEVIOIE_NAPBUS_DEFINE_SETVALUE( DataType, UnionMember ) \
	VOID DevIOIENapbusActionPutData::setValue(USHORT usDataIndex, const DataType & aValue)\
	{ \
		setDataType(usDataIndex, DEVIO_DATA_##DataType); \
		value(usDataIndex).UnionMember = aValue; \
	}

	DEVIOIE_NAPBUS_DEFINE_SETVALUE(BYTE,	by)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(CHAR,	c)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(USHORT,	us)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(SHORT,	s)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(UINT,	ui)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(INT,		i)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(ULONG,	ul)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(LONG,	l)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(FLOAT,	f)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(DOUBLE,	d)

#undef DEVIOIE_NAPBUS_DEFINE_SETVALUE
