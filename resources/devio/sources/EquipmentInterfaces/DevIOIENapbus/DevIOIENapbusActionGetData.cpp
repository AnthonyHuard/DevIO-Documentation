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
#include "DevIOIENapbusActionGetData.h"

#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionGetData
//-----------------------------------------------------------------------------
DevIOIENapbusActionGetData::DevIOIENapbusActionGetData(USHORT usNumberOfData)
	: DevIOIENapbusActionReadWriteData( DevIOAutoRequestGeneric::createEmptyRequest(
		DEVIO_RID_READ,
		sizeof(DEVIO_SRV_READWRITE) + sizeof(DEVIO_SRV_OBJECT) * usNumberOfData
		) )
	, DevIOIENapbusActionReadData(0) // Jamais appelé
{
	m_readWriteRequest->usNumberOfData = usNumberOfData;
	m_readWriteRequest->usBlocTypeIO = DEVIO_INPUT;

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usTypeIO = DEVIO_INPUT;
	}
}

const _DEVIO_VALUE & DevIOIENapbusActionGetData::getValue(USHORT usDataIndex) const
{
	return m_readWriteRequest->sObject[usDataIndex].sValue;
}

VOID DevIOIENapbusActionGetData::setCompatibleDataType(USHORT usDataIndex, const std::string &, USHORT usLengthMax)
{
	setDataType(usDataIndex, DEVIO_DATA_ARRAY, usLengthMax);
}

VOID DevIOIENapbusActionGetData::getValue(USHORT usDataIndex, std::string & value) const
{
	value.assign( (PCSTR) getValue(usDataIndex).sBuffer.pvData, getValue(usDataIndex).sBuffer.usLength );
}

#define DEVIOIE_NAPBUS_DEFINE_GETVALUE( DataType, UnionMember ) \
	VOID DevIOIENapbusActionGetData::setCompatibleDataType(USHORT usDataIndex, const DataType &) \
	{ \
		setDataType(usDataIndex, DEVIO_DATA_##DataType); \
	} \
	\
	VOID DevIOIENapbusActionGetData::getValue(USHORT usDataIndex, DataType & value) const \
	{ \
		value = getValue(usDataIndex).UnionMember; \
	}

	DEVIOIE_NAPBUS_DEFINE_GETVALUE(BYTE,	by)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(CHAR,	c)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(USHORT,	us)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(SHORT,	s)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(UINT,	ui)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(INT,		i)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(ULONG,	ul)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(LONG,	l)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(FLOAT,	f)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(DOUBLE,	d)

#undef DEVIOIE_NAPBUS_DEFINE_GETVALUE
