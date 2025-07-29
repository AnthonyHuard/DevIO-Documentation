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
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "EventDiscovery.h"
#include "ActionDiscovery.h"
#include "interface.h"
#include "DevIOKitTrace.h"
#include "Data.h"

namespace DevIO { namespace TrsIIIE {

EventDiscovery::EventDiscovery(DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: m_discoveryRequest( discoveryRequest )
{
}

void EventDiscovery::clean()
{
	DevIO::kit::DiscoveredEquipment discoveredEquipment;
	discoveredEquipment.setState( DEVIO_EQUIPMENT_DISCONNECTION );
	discoveredEquipment.apply( m_discoveryRequest.data() );
	m_discoveryRequest->sHeader.sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void EventDiscovery::process()
{
	EquipmentId equipmentId(
		m_discoveryRequest->sHeader.aucChannelAddress,
		m_discoveryRequest->sHeader.aucChannelInterface,
		m_discoveryRequest->aucEquipmentAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventDiscovery for Equipment(%s)")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId  );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}
	equipment->startAction( new ActionDiscovery(*equipment, m_discoveryRequest) );
}

} }