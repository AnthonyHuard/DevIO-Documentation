//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning( disable: 4275 4251 4786 )

#include "EventRpc.h"
#include "Interface.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace Sincom {

EventRpc::EventRpc(const char *hostName, const char *machine, long orderNum, long type, long  number[10], long  time[10], char  flag[10])
:	m_kind(Report)
,	m_hostname(hostName)
,	m_machine(machine)
,	m_orderNum(orderNum)
,	m_reportType(type)
{
	for (int i = 0; i < 10; ++i)
	{
		m_number[i] = number[i];
		m_time[i] = time[i];
		m_flag[i] = flag[i];
	}
}

EventRpc::EventRpc(const char *hostName, const char *machine, long orderNum, const char *remoteFullFileName, const char *localFullFileName, long fileDate)
:	m_kind(EndOfUpload)
,	m_hostname(hostName)
,	m_machine(machine)
,	m_orderNum(orderNum)
,	m_remoteFullFileName(remoteFullFileName)
,	m_localFullFileName(localFullFileName)
,	m_fileDate(fileDate)
{
}

EventRpc::EventRpc(const char *hostName, const char *machine, long orderNum, long varMode, const char *varSet, const char *varDescription, const char *varData)
:	m_kind(EndOfRead)
,	m_hostname(hostName)
,	m_machine(machine)
,	m_orderNum(orderNum)
,	m_varMode(varMode)
,	m_varSet(varSet)
,	m_varDescription(varDescription)
,	m_varData(varData)
{
}

EventRpc::EventRpc(const char *hostName, const char *machine, long orderNum, long machineStatus)
:	m_kind(MachineStatus)
,	m_hostname(hostName)
,	m_machine(machine)
,	m_orderNum(orderNum)
,	m_machineStatus(machineStatus)
{
}

EventRpc::EventRpc(const std::string& hostName, const std::string& machine, long orderNum, bool error)
:	m_kind(EndOfCopy)
,	m_hostname(hostName)
,	m_machine(machine)
,	m_orderNum(orderNum)
,	m_copyError(error)
{
}

EventRpc::EventRpc(const std::string& hostName, const std::string& machine)
:	m_kind(EndOfDelete)
,	m_hostname(hostName)
,	m_machine(machine)
,	m_orderNum(0)
,	m_copyError(false)
{
}


void EventRpc::process()
{
	EquipmentId equipmentId(m_machine);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventRpc for Equipment(%s)")
		% equipmentId;

	if (isUnsolicited())
	{
		EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );
		equipment->processUnsolicited( *this );
	}
	else
	{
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

}

bool EventRpc::isUnsolicited() const
{
	return	(m_kind == EndOfRead && (m_orderNum <= 0 || m_orderNum >= 1000)) ||
			(m_kind == Report && m_reportType == 1 && (m_orderNum <= 0 || m_orderNum >= 1000)) ||
			(m_kind == MachineStatus);
}

} }
