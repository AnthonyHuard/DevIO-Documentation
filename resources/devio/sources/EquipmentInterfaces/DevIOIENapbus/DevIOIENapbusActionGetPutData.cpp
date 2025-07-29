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
#include "DevIOIENapbusActionGetPutData.h"

#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionGetPutData
//-----------------------------------------------------------------------------
DevIOIENapbusActionGetPutData::DevIOIENapbusActionGetPutData()
	: DevIOIENapbusActionReadWriteData(0) // Jamais appelé
{
}

DevIOIENapbusActionGetPutData::~DevIOIENapbusActionGetPutData()
{
	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if (m_readWriteRequest->sObject[usDataIndex].usType == DEVIO_DATA_ARRAY &&
			m_readWriteRequest->sObject[usDataIndex].sValue.sBuffer.usLengthMax > 0 )
		{
			delete m_readWriteRequest->sObject[usDataIndex].sValue.sBuffer.pvData;
		}
	}
}

USHORT DevIOIENapbusActionGetPutData::numberOfData() const
{
	return m_readWriteRequest->usNumberOfData;
}

BOOL DevIOIENapbusActionGetPutData::setBlocAddress(
	int parameterId,
	const std::string & parameterValue
	)
{
	return setParameter(
		parameterId,
		parameterValue,
		(PSZ) m_readWriteRequest->aucBlocAddress,
		sizeof(m_readWriteRequest->aucBlocAddress)
		);
}

BOOL DevIOIENapbusActionGetPutData::setBlocAddress(
	int parameterId,
	long parameterValue
	)
{
	return setParameter(
		parameterId,
		parameterValue,
		(PSZ) m_readWriteRequest->aucBlocAddress,
		sizeof(m_readWriteRequest->aucBlocAddress)
		);
}

BOOL DevIOIENapbusActionGetPutData::setBlocAddress(
	int parameterId,
	const DevIOParameter & parameter
	)
{
	return setParameter(
		parameterId,
		parameter,
		(PSZ) m_readWriteRequest->aucBlocAddress,
		sizeof(m_readWriteRequest->aucBlocAddress)
		);
}

BOOL DevIOIENapbusActionGetPutData::setBlocParameter(
	int parameterId,
	const std::string & parameterValue
	)
{
	return setParameter(
		parameterId,
		parameterValue,
		(PSZ) m_readWriteRequest->aucBlocParameters,
		sizeof(m_readWriteRequest->aucBlocParameters)
		);
}

BOOL DevIOIENapbusActionGetPutData::setBlocParameter(
	int parameterId,
	long parameterValue
	)
{
	return setParameter(
		parameterId,
		parameterValue,
		(PSZ) m_readWriteRequest->aucBlocParameters,
		sizeof(m_readWriteRequest->aucBlocParameters)
		);
}

BOOL DevIOIENapbusActionGetPutData::setBlocParameter(
	int parameterId,
	const DevIOParameter & parameter
	)
{
	return setParameter(
		parameterId,
		parameter,
		(PSZ) m_readWriteRequest->aucBlocParameters,
		sizeof(m_readWriteRequest->aucBlocParameters)
		);
}

BOOL DevIOIENapbusActionGetPutData::setDataAddress(
	USHORT usDataIndex,
	int parameterId,
	const std::string & parameterValue
	)
{
	return setParameter(
		parameterId,
		parameterValue,
		(PSZ) m_readWriteRequest->sObject[usDataIndex].aucAddress,
		sizeof(m_readWriteRequest->sObject[usDataIndex].aucAddress)
		);
}

BOOL DevIOIENapbusActionGetPutData::setDataAddress(
	USHORT usDataIndex,
	int parameterId,
	long parameterValue
	)
{
	return setParameter(
		parameterId,
		parameterValue,
		(PSZ) m_readWriteRequest->sObject[usDataIndex].aucAddress,
		sizeof(m_readWriteRequest->sObject[usDataIndex].aucAddress)
		);
}

BOOL DevIOIENapbusActionGetPutData::setDataAddress(
	USHORT usDataIndex,
	int parameterId,
	const DevIOParameter & parameter
	)
{
	return setParameter(
		parameterId,
		parameter,
		(PSZ) m_readWriteRequest->sObject[usDataIndex].aucAddress,
		sizeof(m_readWriteRequest->sObject[usDataIndex].aucAddress)
		);
}

BOOL DevIOIENapbusActionGetPutData::setDataParameter(
	USHORT usDataIndex,
	int parameterId,
	const std::string & parameterValue
	)
{
	return setParameter(
		parameterId,
		parameterValue,
		(PSZ) m_readWriteRequest->sObject[usDataIndex].aucParameters,
		sizeof(m_readWriteRequest->sObject[usDataIndex].aucParameters)
		);
}

BOOL DevIOIENapbusActionGetPutData::setDataParameter(
	USHORT usDataIndex,
	int parameterId,
	long parameterValue
	)
{
	return setParameter(
		parameterId,
		parameterValue,
		(PSZ) m_readWriteRequest->sObject[usDataIndex].aucParameters,
		sizeof(m_readWriteRequest->sObject[usDataIndex].aucParameters)
		);
}

BOOL DevIOIENapbusActionGetPutData::setDataParameter(
	USHORT usDataIndex,
	int parameterId,
	const DevIOParameter & parameter
	)
{
	return setParameter(
		parameterId,
		parameter,
		(PSZ) m_readWriteRequest->sObject[usDataIndex].aucParameters,
		sizeof(m_readWriteRequest->sObject[usDataIndex].aucParameters)
		);
}

VOID DevIOIENapbusActionGetPutData::setDataType(USHORT usDataIndex, USHORT usType, USHORT usLengthMax)
{
	if (m_readWriteRequest->sObject[usDataIndex].usType == DEVIO_DATA_ARRAY &&
		m_readWriteRequest->sObject[usDataIndex].sValue.sBuffer.usLengthMax > 0 )
	{
		delete m_readWriteRequest->sObject[usDataIndex].sValue.sBuffer.pvData;
	}

	m_readWriteRequest->sObject[usDataIndex].usType = usType;

	if (usType == DEVIO_DATA_ARRAY && usLengthMax > 0 )
	{
		m_readWriteRequest->sObject[usDataIndex].sValue.sBuffer.usObjectType = DEVIO_DATA_BYTE;
		m_readWriteRequest->sObject[usDataIndex].sValue.sBuffer.usLengthMax = usLengthMax;
		m_readWriteRequest->sObject[usDataIndex].sValue.sBuffer.pvData = new char[usLengthMax];
	}
}

USHORT DevIOIENapbusActionGetPutData::getState() const
{
	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		if ( m_readWriteRequest->sObject[usDataIndex].usState != DEVIO_OK )
		{
			return m_readWriteRequest->sObject[usDataIndex].usState;
		}
	}

	return DEVIO_OK;
}

BOOL DevIOIENapbusActionGetPutData::setParameter(
	int parameterId,
	const std::string & parameterValue,
	PSZ pszAddress,
	size_t addressSize
	)
{
	std::string newValue = pszAddress;

	// Trouver la clef du paramètre parameterId
	const char * key = DevIOIENapbusInterface::global().parameters[ parameterId ].key;
	if ( !key )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: the parameter %d doesn't exist",
			parameterId);
		return FALSE;
	}

	// Ajouter la clef
	if ( !newValue.empty() ) newValue += " ";
	newValue += key;

	// Ajouter la valeur
	newValue += " ";
	newValue += parameterValue;

	if ( newValue.size() >= addressSize )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: the %s parameter is too large",
			key);
		return FALSE;
	}

	newValue.copy(pszAddress, addressSize);

	return TRUE;
}

BOOL DevIOIENapbusActionGetPutData::setParameter(
	int parameterId,
	long parameterValue,
	PSZ pszAddress,
	size_t addressSize
	)
{
	std::ostringstream os;
	os << parameterValue;

	return setParameter(parameterId, os.str(), pszAddress, addressSize);
}

BOOL DevIOIENapbusActionGetPutData::setParameter(
	int parameterId,
	const DevIOParameter & parameter,
	PSZ pszAddress,
	size_t addressSize
	)
{
	std::string parameterValue;
	if ( !parameter.getValue(parameterValue) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: the %s parameter is not specified",
			parameter.formal().key);
		return FALSE;
	}

	return setParameter(parameterId, parameterValue, pszAddress, addressSize);
}
