//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251)
#endif

#include "ActionDiscovery.h"
#include "DevIOKitTrace.h"
#include "interface.h"
#include "pduIterator.h"
#include "Kapta.h"
#include "EventDiscovery.h"
#include "DevioIdParameters.h"
#include "sms.h"
#include <time.h>
#include <sstream>

namespace DevIO { namespace IESMS {

 EventDiscovery::EventDiscovery(DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	 :m_discoveryRequest(discoveryRequest)
{
}


void EventDiscovery::process()
{

	 EquipmentId equipmentId(
	m_discoveryRequest->sHeader.aucChannelAddress,
	m_discoveryRequest->aucEquipmentCallAddress,
	m_discoveryRequest->sHeader.aucChannelInterface,
 	m_discoveryRequest->aucEquipmentAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventDiscovery for Equipment KAPTA(%s)")
		% equipmentId;
	
	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId);

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n EventDiscovery :: Equipment KAPTA  (%s) Error" ) % equipmentId;
		return;
	}
	
	equipment->startAction( new ActionDiscovery(*equipment, m_discoveryRequest) );

}



}}