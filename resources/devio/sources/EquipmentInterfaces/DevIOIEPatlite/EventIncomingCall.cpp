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
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "EventIncomingCall.h"
#include "Interface.h"
#include "Equipments.h"
#include "ActionIncomingCall.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace PatliteIE {

EventIncomingCall::EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data( channelData )
{
}

void EventIncomingCall::process()
{
	EquipmentId equipmentId(
			reinterpret_cast<const unsigned char *>(data.source()), 
			data->aucChannelAddress, 
			reinterpret_cast<const unsigned char *>(""), 
			data->aucEquipmentCallAddress );

	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );

	equipment->startAction( new ActionIncomingCall(*equipment) );
}

} }
