//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "EventTimerEquipment.h"
#include "ActionDisconnect.h"
#include "Interface.h"
#include "DevIOKitTrace.h"


namespace DevIO { namespace Sincom {

EventTimerEquipment::EventTimerEquipment( const EquipmentId & aId, const DevIOTimerEvent & timerEvent, EventKind k )
	: DevIOTimerEvent( timerEvent )
	, id( aId )
	, kind( k )
	, orderNum( 0 )
{
}

EventTimerEquipment::EventTimerEquipment( const EquipmentId & aId, const DevIOTimerEvent & timerEvent, long o, EventKind k )
	: DevIOTimerEvent( timerEvent )
	, id( aId )
	, kind( k )
	, orderNum( o )
{
}

void EventTimerEquipment::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTimerEquipment for Equipment(%s): kind %u") % id % kind;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( id );
	if ( equipment )
	{
		if ( kind == TO_CONNECT )
			equipment->startAction( new ActionDisconnect( *equipment ) );
		else
			equipment->processEvent( *this );
	}
}

} }
