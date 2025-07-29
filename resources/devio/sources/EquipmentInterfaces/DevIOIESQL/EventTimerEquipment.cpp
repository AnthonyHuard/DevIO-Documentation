//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "Interface.h"
#include "EventTimerEquipment.h"
#include "ActionDisconnect.h"
#include "DevIOKitTrace.h"


namespace DevIO { namespace IESQL {

EventTimerEquipment::EventTimerEquipment( const EquipmentId & aId, const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
	, id( aId )
{
}

void EventTimerEquipment::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTimerEquipment for Equipment(%s)") % id ;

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
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventTimerEquipmentInactivity for Equipment(%s)") % id;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( id );
	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}

}}
