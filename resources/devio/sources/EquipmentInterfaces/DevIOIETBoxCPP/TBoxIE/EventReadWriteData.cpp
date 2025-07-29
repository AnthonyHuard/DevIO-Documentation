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
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "TBoxIE/EventReadWriteData.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/ActionReadData.h"
#include "TBoxIE/ActionWriteData.h"
#include "DevIOKitTrace.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace TBoxIE {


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


} }
