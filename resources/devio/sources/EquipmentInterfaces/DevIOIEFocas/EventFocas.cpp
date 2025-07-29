//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning( disable: 4275 4786 4251 )

#include "EventFocas.h"
#include "Interface.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace Focas {

EventFocas::EventFocas(unsigned long o, const std::string &m, ActionFocas::Job::Ptr j, short r)
	: orderNum(o)
	, machine(m)
	, job(j)
	, result(r)
{
}

void EventFocas::process()
{
	EquipmentId equipmentId(machine);
	if (isUnsolicited())
	{
		EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );
		equipment->processEvent( *this );
	}
	else
	{
		EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
		if ( !equipment )
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
			return;
		}
		equipment->processEvent( *this );
	}

}

bool EventFocas::isUnsolicited() const
{
	return false;
}

} }
