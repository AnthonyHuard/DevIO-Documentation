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
   #pragma warning( disable : 4275 4786 4503 4251 4250 )
#endif

#include "EventDiscovery.h"
#include "Interface.h"
#include "ActionDiscoverySofbus.h"
#include "ActionDiscoveryLacbus.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {


EventDiscovery::EventDiscovery(DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: m_discoveryRequest( discoveryRequest )
{
}

void EventDiscovery::clean()
{
	DevIO::kit::DiscoveredEquipment discoveredEquipment;
	discoveredEquipment.setState( DEVIO_EQUIPMENT_DISCONNECTION );
	discoveredEquipment.apply( m_discoveryRequest.data() );
}

void EventDiscovery::process()
{
	EquipmentId equipmentId(
		m_discoveryRequest->sHeader.aucChannelInterface,
		m_discoveryRequest->sHeader.aucChannelAddress,
		m_discoveryRequest->aucEquipmentAddress );

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}
	if(equipment->isLacbus())
		equipment->startAction( new ActionDiscoveryLacbus(*equipment, m_discoveryRequest) );
	else
		equipment->startAction( new ActionDiscoverySofbus(*equipment, m_discoveryRequest) );
}


} }
