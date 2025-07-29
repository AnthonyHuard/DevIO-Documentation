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
#include "BACnetIE/EventTimerEquipment.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


// class EventTimerEquipment

EventTimerEquipment::EventTimerEquipment(
	const EquipmentId & aId,
	const DevIOTimerEvent & timerEvent )
	: DevIOTimerEvent( timerEvent )
	, id( aId )
{
}

void EventTimerEquipment::process()
{
	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Processing EventTimerEquipment for Equipment(%s)") % id;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}


// class EventTimerEquipmentInactivity

EventTimerEquipmentInactivity::EventTimerEquipmentInactivity(
	const EquipmentId & aId,
	const DevIOTimerEvent & timerEvent )
	: DevIOTimerEvent( timerEvent )
	, id( aId )
{
}

void EventTimerEquipmentInactivity::process()
{
	LoggerDevIO(DEVIO_SCR_YELLOW, "\n Processing EventTimerEquipmentInactivity for Equipment(%s)") % id;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}


} }
