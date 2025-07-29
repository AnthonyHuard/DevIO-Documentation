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
#include "DevIOIENapbusActionReadWriteData.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionReadWriteData
//-----------------------------------------------------------------------------
DevIOIENapbusActionReadWriteData::DevIOIENapbusActionReadWriteData(
	DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest
	)
	: m_readWriteRequest(readWriteRequest)
	, m_active(FALSE)
	, m_skipAlarmAcknowledgeOnError(FALSE)
{
}

BOOL DevIOIENapbusActionReadWriteData::active()
{
	return m_active;
}

VOID DevIOIENapbusActionReadWriteData::clean()
{
	setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
}

BOOL DevIOIENapbusActionReadWriteData::setReqTableNumber(
	const DevIOIENapbusEquipment & equipment,
	DevIOIENapbusSendReceive & sSend
	)
{
	DevIOParameter tableNumberParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamDataTableIndex ].get();

	DevIOParameter dataIsAlarmParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamDataSkipAlarmAckOnError ].get();

	if ( m_readWriteRequest->aucBlocAddress[0] == '\0' && m_readWriteRequest->usNumberOfData == 1 )
	{
		// Variable unique hors bloc devio
		tableNumberParam.orIn( (PCSTR) m_readWriteRequest->sObject[0].aucAddress );
		dataIsAlarmParam.orIn( (PCSTR) m_readWriteRequest->sObject[0].aucAddress );
	}
	else
	{
		// Variables dans un bloc devio
		tableNumberParam.orIn( (PCSTR) m_readWriteRequest->aucBlocAddress );
		dataIsAlarmParam.orIn( (PCSTR) m_readWriteRequest->aucBlocAddress );
	}

	tableNumberParam.orIn( equipment.actualEquipmentParameters().c_str() );
	dataIsAlarmParam.orIn( equipment.actualEquipmentParameters().c_str() );

	if ( !tableNumberParam.getValue( sSend.abyPDU[ sSend.usPDULen++ ] ) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: the %s parameter is not specified", tableNumberParam.formal().key);
		setAllDataState( DEVIO_BAD_CONFIG );
		return FALSE;
	}

	m_skipAlarmAcknowledgeOnError = dataIsAlarmParam.isSet();

	return TRUE;
}

BOOL DevIOIENapbusActionReadWriteData::setReqDataAddress(
	const DevIOIENapbusEquipment & equipment,
	USHORT usDataIndex,
	DevIOIENapbusSendReceive & sSend,
	BOOL extendedFrame
	)
{
	USHORT napbusReqDataAddressSize = extendedFrame ?
		m_napbusReqExtDataAddressSize : m_napbusReqStdDataAddressSize;

	if ( sSend.usPDULen + napbusReqDataAddressSize + equipment.modbusAdrFctAndBccSize > napbusFrameSize(equipment) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Frame Size too small");
		setAllDataState( DEVIO_BAD_CONFIG );
		return FALSE;
	}

	// Numéro de Ligne
	DevIOParameter lineNumberParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamDataLineIndex ]
		.in( (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucAddress )
		.orIn( (PCSTR) m_readWriteRequest->aucBlocAddress )
		.orIn( equipment.actualEquipmentParameters().c_str() );

	if ( !lineNumberParam.getValue( reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) ) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: the %s parameter is not specified for data #%d",
			lineNumberParam.formal().key,
			usDataIndex);
		setAllDataState( DEVIO_BAD_CONFIG );
		return FALSE;
	}

	sSend.usPDULen += sizeof(USHORT);

	// Numéro de Colonne
	DevIOParameter columnNumberParam =
		DevIOIENapbusInterface::global()
		.parameters[ DevIOIENapbusInterface::ParamDataColumnIndex ]
		.in( (PCSTR) m_readWriteRequest->sObject[usDataIndex].aucAddress )
		.orIn( (PCSTR) m_readWriteRequest->aucBlocAddress )
		.orIn( equipment.actualEquipmentParameters().c_str() );

	bool columnNumberParamOk;

	if ( extendedFrame )
	{
		columnNumberParamOk = columnNumberParam.getValue(
			reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] )
			);

		sSend.usPDULen += sizeof(USHORT);
	}
	else
	{
		columnNumberParamOk = columnNumberParam.getValue(
			sSend.abyPDU[ sSend.usPDULen++ ]
			);
	}

	if ( !columnNumberParamOk )
	{
		DevIOScreenMsg(DEVIO_SCR_RED,
			"\n Error: the %s parameter is not specified for data #%d",
			columnNumberParam.formal().key,
			usDataIndex);
		setAllDataState( DEVIO_BAD_CONFIG );
		return FALSE;
	}

	// Nombre de variables dans le bloc requête
	if ( extendedFrame )
	{
		reinterpret_cast<USHORT &>( sSend.abyPDU[ sSend.usPDULen ] ) = 1;
		sSend.usPDULen += sizeof(USHORT);
	}
	else
	{
		sSend.abyPDU[ sSend.usPDULen++ ] = 1;
	}

	return TRUE;
}

VOID DevIOIENapbusActionReadWriteData::setAllDataState(USHORT usState)
{
	_DEVIO_TIME sTime;
	DevIOGetTime( &sTime );

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = sTime;
	}
}
