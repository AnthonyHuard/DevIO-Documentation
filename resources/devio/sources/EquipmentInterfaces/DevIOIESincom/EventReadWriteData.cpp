//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "EventReadWriteData.h"
#include "interface.h"
#include "ActionReadData.h"
#include "ActionWriteData.h"
#include "DevIOKitTrace.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace Sincom {


EventReadWriteData::EventReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: m_readWriteRequest( readWriteRequest )
{
}

void EventReadWriteData::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

void EventReadWriteData::process()
{
	if ( m_readWriteRequest->usNumberOfData == 0 )
	{
		m_readWriteRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n No data to read or write");
		return;
	}

	EquipmentId equipmentId(
		m_readWriteRequest->aucEquipmentAddress,
		m_readWriteRequest->aucEquipmentCallAddress );

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}

	if (m_readWriteRequest->sHeader.usAcces == DEVIO_IE_REQUEST) // Unsolicited Write
	{
		equipment->processEvent(m_readWriteRequest);
		setState( DEVIO_OK );
		return;
	}

	switch ( m_readWriteRequest.rid() )
	{
		case DEVIO_RID_READ:
			equipment->startAction( new ActionReadData(*equipment, m_readWriteRequest) );
			break;

		case DEVIO_RID_WRITE:
			equipment->startAction( new ActionWriteData(*equipment, m_readWriteRequest) );
			break;

		default:
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Unsupported request for equipment %s" ) % equipmentId;
			setState( DEVIO_NOT_SUPPORTED );
	}
}

void EventReadWriteData::setState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}

void EventReadWriteData::resetRequest()
{
	m_readWriteRequest = DevIOAutoRequest<DEVIO_SRV_READWRITE>();
}


} }
