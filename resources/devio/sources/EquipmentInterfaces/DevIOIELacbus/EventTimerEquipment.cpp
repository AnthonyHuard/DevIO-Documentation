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
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "EventTimerEquipment.h"
#include "ActionDisconnect.h"
#include "Interface.h"
#include "DevIOKitTrace.h"


namespace DevIO { namespace LacbusIE {

EventTimerEquipment::EventTimerEquipment( const EquipmentId & aId, const DevIOTimerEvent & timerEvent, EventKind k )
	: DevIOTimerEvent( timerEvent )
	, id( aId )
	, kind( k )
{
}

void EventTimerEquipment::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTimerEquipment for Equipment(%s): kind %u") % id % kind;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( id );
	if ( equipment )
	{
		if (kind == TO_CONNECT)
		{
			equipment->processEvent(*this);
			equipment->startAction(new ActionDisconnect(*equipment));
		}
		else
			equipment->keepAlive(false);
	}
}

} }
