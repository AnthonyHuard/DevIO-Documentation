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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/EventReadHistorical.h"
#include "BACnetIE/ActionReadHistorical.h"
#include "BACnetIE/Logger.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace BACnetIE {


EventReadHistorical::EventReadHistorical(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: m_historicalRequest( historicalRequest )
{
}

void EventReadHistorical::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

void EventReadHistorical::process()
{
	EquipmentId equipmentId(m_historicalRequest->aucEquipmentAddress);

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		LoggerDevIO( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}

	equipment->startAction( new ActionReadHistorical(*equipment, m_historicalRequest) );
}

void EventReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
}


} }
