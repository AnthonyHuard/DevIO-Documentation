//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning( disable: 4275 4251 4786 )

#include "EventRpcComplete.h"
#include "Interface.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace Sincom {

EventRpcComplete::EventRpcComplete(const char *hostName, const char *machine, long orderNum, ActionRpc::SincomResult result)
				:	m_hostname(hostName)
				,	m_machine(machine)
				,	m_orderNum(orderNum)
				,	m_result(result)
{
}

void EventRpcComplete::process()
{
	EquipmentId equipmentId(m_machine);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventRpcComplete for Equipment(%s)")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		return;
	}

	if (m_hostname != equipment->hostname())
		return;

	equipment->processEvent( *this );

}

} }
