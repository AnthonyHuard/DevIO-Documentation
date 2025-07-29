//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "ActionReadDayTime.h"
#include "ActionWriteDayTime.h"
#include "EventReadWriteDayTime.h"
#include "interface.h"
#include "Actiontime.h"
#include "ActionDate.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace TrsIIIE {


EventReadWriteDayTime::EventReadWriteDayTime(DevIOAutoRequest<DEVIO_SRV_TIME> readWriteRequest)
	: m_readWriteRequest( readWriteRequest )
{
}

void EventReadWriteDayTime::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

void EventReadWriteDayTime::process()
{
	EquipmentId equipmentId(
		m_readWriteRequest->sHeader.aucChannelAddress,
		m_readWriteRequest->sHeader.aucChannelInterface,
		m_readWriteRequest->aucEquipmentAddress);

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}

	switch ( m_readWriteRequest.rid() )
	{
		case DEVIO_RID_READ_DAYTIME:
			equipment->startAction( new ActionReadDayTime(*equipment, m_readWriteRequest) );
			break;

		case DEVIO_RID_WRITE_DAYTIME:
			equipment->startAction( new ActionWriteDayTime(*equipment, m_readWriteRequest) );
			break;

		default:
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Unsupported request for equipment %s" ) % equipmentId;
			setState( DEVIO_NOT_SUPPORTED );
	}
}

void EventReadWriteDayTime::setState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

}

} }
