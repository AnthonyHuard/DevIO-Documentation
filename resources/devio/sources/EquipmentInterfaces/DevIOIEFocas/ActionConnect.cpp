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

#include "ActionConnect.h"
#include "EventFocas.h"
#include "Equipment.h"
#include "EventReadWriteData.h"
#include "Interface.h"
#include <DevIOKitTrace.h>

#if defined(_M_AMD64)
#include <fwlib64.h>
#else
#include <fwlib32.h>
#endif


namespace DevIO { namespace Focas {


// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: ActionFocas( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::start()
{
	if (m_equipment.connected())
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	// Maj des paramètres de l'équipement
	if ( m_equipment.hostName().empty() || m_equipment.port() == 0 || !m_equipment.setEquipmentParameters(m_connectRequest.data()) )
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	startTimer(m_equipment.timeout());

	Job::Ptr job( new ConnectJob(m_equipment.id.equipmentAddress, m_equipment.hostName(), m_equipment.port(), 10, m_equipment.unsolicited(), Interface::global().getHwnd(), m_equipment.allocateId()) );
	submitJob(job);
	commitJobs();

	return StillActive;
}

Action::Result ActionConnect::processEvent(const EventTimerEquipment & event)
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

	return Failed;
}

Action::Result ActionConnect::processEvent(const EventFocas & event)
{
	stopTimer();

	if (event.result != EW_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) - bad return code : %d - %s") % m_equipment.id % event.result % resultCodeToText(event.result);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	ConnectJob* connectJob = dynamic_cast<ConnectJob*>(event.job.get());
	m_equipment.setHandles(connectJob->handle, connectJob->bill);
	m_equipment.setThreadAffinity(connectJob->threadId);
	m_equipment.binaryMacroType(connectJob->macro_type != 0);
	m_equipment.cncType(connectJob->cnc_type);
	m_equipment.axisCount(connectJob->axis_count);
	m_equipment.controlledAxisCount(connectJob->controlled_axis_count);
	m_equipment.spindleCount(connectJob->max_spindles);
	m_equipment.controlledSpindleCount(connectJob->controlled_spindles);
	m_equipment.iseries(connectJob->iseries);
	m_equipment.model(connectJob->model);
	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;

	return Completed;
}

ActionConnect::ConnectJob::ConnectJob(const std::string &m, const std::string &a, unsigned short p, long t, bool u, HWND hw, short n)
	: ActionFocas::Job(m, -1)
	, address(a)
	, port(p)
	, timeout(t)
	, handle(-1)
	, unsolicited(u)
	, number(n)
	, hwnd(hw)
	, bill(0)
	, macro_type(0)
	, cnc_type(0)
	, axis_count(96)
	, max_spindles(8)
	, iseries(false)
	, model(0)
	, controlled_spindles(1)
	, controlled_axis_count(5)
{
}

#define SCR_COLOR(r) ((r) == EW_OK ? DEVIO_SCR_BLUE : DEVIO_SCR_RED)

void ActionConnect::ConnectJob::process(ActionFocas::Job::Ptr self)
{
	if (Interface::global().simulate())
	{
		handle = 65535;
		short res = 0;
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Simulated Equipment(%s) - Th %s : cnc_allclibhndl3(%s) = %s - %s") % machine % GetCurrentThreadId() % handle % res % resultCodeToText(res);
		Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
		return;
	}
	short res = cnc_allclibhndl3( address.c_str(), port, timeout, &handle );
	DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_allclibhndl3(%s) = %s - %s") % machine % GetCurrentThreadId() % handle % res % resultCodeToText(res);
	if (res == EW_OK && unsolicited)
	{
		res = cnc_unsolicstart( handle, 1, hwnd, number, 30, &bill );
		DevIO::kit::ScreenMsg(SCR_COLOR(res), "\n Equipment(%s) - Th %s : cnc_unsolicstart(%s) = %s - %s") % machine % GetCurrentThreadId() % handle % res % resultCodeToText(res);
	}
	if (res == EW_OK)
	{
		short type = -1, r;
		if ((r = cnc_getmactype(handle, &type)) == EW_OK)
			macro_type = type;
		DevIO::kit::ScreenMsg(SCR_COLOR(r), "\n Equipment(%s) - Th %s : cnc_getmactype(%s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % type % r % resultCodeToText(r);
	}
	if (res == EW_OK)
	{
		short r;
		ODBSYS sysinfo;
		if ((r = cnc_sysinfo(handle, &sysinfo)) == EW_OK)
		{
			cnc_type = sysinfo.cnc_type[1] * 256 + sysinfo.cnc_type[0];
			axis_count = sysinfo.max_axis;
			iseries = (sysinfo.addinfo & 0x2) == 0 ? false : true;
			model =  (sysinfo.addinfo >> 8 ) & 0x00ff;
		}
		DevIO::kit::ScreenMsg(SCR_COLOR(r), "\n Equipment(%s) - Th %s : cnc_sysinfo(%s, '%c%c', %s) = %s - %s") % machine % GetCurrentThreadId() % handle % sysinfo.cnc_type[0] % sysinfo.cnc_type[1] % sysinfo.max_axis % r % resultCodeToText(r);

		ODBSYSEX sysinfoex;
		if ((r = cnc_sysinfo_ex(handle, &sysinfoex)) == EW_OK)
		{
			max_spindles = sysinfoex.max_spdl;
			controlled_axis_count = sysinfoex.ctrl_axis;
			controlled_spindles = sysinfoex.ctrl_spdl;
		}
		DevIO::kit::ScreenMsg(SCR_COLOR(r), "\n Equipment(%s) - Th %s : cnc_sysinfo_ex(%s, %s) = %s - %s") % machine % GetCurrentThreadId() % handle % sysinfoex.max_spdl % r % resultCodeToText(r);
	}
	Interface::global().eventManager.pushEvent( new EventFocas(orderNum, machine, self, res) );
}

} }
