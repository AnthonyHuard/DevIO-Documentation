//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "ActionDisconnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventFocas.h"
#include <DevIOKitTrace.h>

#if defined(_M_AMD64)
#include <fwlib64.h>
#else
#include <fwlib32.h>
#endif

namespace DevIO { namespace Focas {

ActionDisconnect::ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: ActionFocas( equipment )
	, m_connectRequest( connectRequest )
{
}

ActionDisconnect::ActionDisconnect(Equipment & equipment)
	: ActionFocas( equipment )
{
}

std::string ActionDisconnect::traceName() const
{
	return "disconnecting equipment";
}

void ActionDisconnect::clean()
{
	Action::clean();

	if ( m_connectRequest.valid() )
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionDisconnect::start()
{
	if ( !m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already disconnected") % m_equipment.id;
		if ( m_connectRequest.valid() )
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Completed;
	}

	startTimer(m_equipment.timeout());

	Job::Ptr job( new DisconnectJob(m_equipment.id.equipmentAddress, m_equipment.getHandle(), m_equipment.getThreadAffinity(), m_equipment.unsolicited()) );
	submitJob(job);
	commitJobs();

	return StillActive;
}

Action::Result ActionDisconnect::processEvent(const EventTimerEquipment & event)
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	m_equipment.setConnected(false);

	return Failed;
}

Action::Result ActionDisconnect::processEvent(const EventFocas & event)
{
	stopTimer();
	m_equipment.setConnected(false);

	if (event.result != EW_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) - bad return code : %d for %d") % m_equipment.id % event.result % m_equipment.getHandle();
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

	return Completed;
}

///////----------------------------------------------------

#define SCR_COLOR(r) ((r) == EW_OK ? DEVIO_SCR_BLUE : DEVIO_SCR_RED)

ActionDisconnect::DisconnectJob::DisconnectJob(const std::string &m, unsigned short h, DWORD ta, bool u)
	: ActionFocas::Job(m, -1, ta)
	, handle(h)
	, unsolicited(u)
{
}

void ActionDisconnect::DisconnectJob::process(ActionFocas::Job::Ptr self)
{
	if (unsolicited)
	{
		short r = cnc_unsolicstop(handle, 1);
		DevIO::kit::ScreenMsg(SCR_COLOR(r), "\n Equipment(%s) - Th %s : cnc_unsolicstop(%s) = %s - %s") % machine % GetCurrentThreadId() % handle % r % resultCodeToText(r);
	}
	short res = cnc_freelibhndl( handle );
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_freelibhndl(%s) = %s - %s") % machine % GetCurrentThreadId() % handle % res % resultCodeToText(res);
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

} }
