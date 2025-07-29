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

#include "stdafx.h"

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "IESintonyActionWriteData.h"
#include "IESintonyEquipment.h"
#include "IESintonyInterface.h"

IESintonyActionWriteData::IESintonyActionWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: IESintonyActionReadWriteData(readWriteRequest)
{
}

void IESintonyActionWriteData::start(IESintonyEquipment & equipment)
{
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if ( strcmp( (PCSTR) m_readWriteRequest->aucBlocAddress, "" ) != 0 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad bloc address: %s", m_readWriteRequest->aucBlocAddress);
		setAllDataState( DEVIO_BAD_CONFIG );
	}
	
	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_OUTPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for output");
		setAllDataState( DEVIO_ILLEGAL );
		return;
	}

	DevIOParameter dataCommandParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamDataCommand ]
		.in( (PCSTR) m_readWriteRequest->sObject[0].aucAddress );
		
	unsigned char dataCommand;
	if ( !dataCommandParam.getValue(dataCommand) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", dataCommandParam.formal().key);
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}
	
	DevIOParameter dataIndexParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamDataIndex ]
		.in( (PCSTR) m_readWriteRequest->sObject[0].aucAddress );
		
	IESintonyWORD dataIndex;
	if ( !dataIndexParam.getValue(dataIndex) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", dataIndexParam.formal().key);
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}
	
	DevIOParameter userParam = IESintonyInterface::global()
		.parameters[ IESintonyInterface::ParamEquipmentUser ]
		.in( equipment.equipmentParameters().c_str() );
		
	IESintonyWORD userId;
	if ( !userParam.getValue(userId) )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad parameter %s", userParam.formal().key);
		setAllDataState( DEVIO_BAD_CONFIG );
		return;
	}
	
	const _DEVIO_VALUE & value = m_readWriteRequest->sObject[0].sValue;
	
	unsigned char commutationLevel;
	switch ( m_readWriteRequest->sObject[0].usType )
	{
		case DEVIO_DATA_BOOL:	commutationLevel = static_cast<unsigned char>(value.b); break;
		case DEVIO_DATA_BYTE:	commutationLevel = static_cast<unsigned char>(value.by); break;
		case DEVIO_DATA_UCHAR:	commutationLevel = static_cast<unsigned char>(value.uc); break;
		case DEVIO_DATA_CHAR:	commutationLevel = static_cast<unsigned char>(value.c); break;
		case DEVIO_DATA_USHORT:	commutationLevel = static_cast<unsigned char>(value.us); break;
		case DEVIO_DATA_SHORT:	commutationLevel = static_cast<unsigned char>(value.s); break;
		case DEVIO_DATA_UINT:	commutationLevel = static_cast<unsigned char>(value.ui); break;
		case DEVIO_DATA_INT:	commutationLevel = static_cast<unsigned char>(value.i); break;
		case DEVIO_DATA_ULONG:	commutationLevel = static_cast<unsigned char>(value.ul); break;
		case DEVIO_DATA_LONG:	commutationLevel = static_cast<unsigned char>(value.l); break;
		case DEVIO_DATA_FLOAT:	commutationLevel = static_cast<unsigned char>(value.f); break;
		case DEVIO_DATA_DOUBLE:	commutationLevel = static_cast<unsigned char>(value.d); break;
		default:
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad type for data %s", m_readWriteRequest->sObject[0].aucAddress);
			setAllDataState( DEVIO_BAD_CONFIG );
			return;
		}
	}
	
	if ( commutationLevel ) commutationLevel = '\x80';
	
	std::ostringstream requestFrame;
	requestFrame	<< 'F'			// Function call
					<< '\x29'		// Function requested
					<< '\x05'		// Number of data byte for this action
					<< dataIndex
					<< static_cast<unsigned char>(commutationLevel | dataCommand)
					<< userId;

	e_DEVIO_Status status = equipment.sendRequest( IESintonyFrame::DataTag, requestFrame.str() );
	
	if ( status != DEVIO_OK )
	{
		setAllDataState( status );
	}
	else
	{
		m_active = true;
	}
}

void IESintonyActionWriteData::process(IESintonyEquipment & equipment, e_DEVIO_Status status)
{
	m_active = false;
	
	if ( status != DEVIO_OK )
	{
		setAllDataState( status );
		return;
	}
	
	char ack;
	equipment.answerData >> ack;
	
	if ( !equipment.answerData || ack != 'O' )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad procedure acknowledge");
		setAllDataState( DEVIO_NO_OK );
		return;
	}
	
	setAllDataState( DEVIO_OK );
}
