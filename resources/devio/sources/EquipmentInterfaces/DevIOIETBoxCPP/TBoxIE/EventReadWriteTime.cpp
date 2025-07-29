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

#include "TBoxIE/EventReadWriteTime.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/ActionTime.h"

#include "DevIOKitTrace.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace TBoxIE {


EventReadWriteTime::EventReadWriteTime(DevIOAutoRequest<DEVIO_SRV_TIME> timeRequest)
	: m_timeRequest( timeRequest )
{
}

void EventReadWriteTime::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

void EventReadWriteTime::process()
{
	

	EquipmentId equipmentId(
		m_timeRequest->aucEquipmentAddress,
		m_timeRequest->aucEquipmentCallAddress );

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}
	
	equipment->startAction( new ActionTime(*equipment, m_timeRequest) );
		
}

void EventReadWriteTime::setState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();
	m_timeRequest->usState = usState;
	m_timeRequest->sTime = now;
	
}


} }
