//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4251 4503 )
#endif

#include "ActionRpc.h"
#include "EventTimerEquipment.h"
#include "RpcHost.h"
#include "Interface.h"
#include "EventRpcComplete.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace Sincom {

ActionRpc::ActionRpc(Equipment& equipment, bool synchronous)
	: Action(equipment)
	, m_synchronous(synchronous)
{
	m_orderNum = m_equipment.nextOrderNumber();
}

ActionRpc::~ActionRpc()
{
	m_requestThread.wait();

	if (m_timer.get())
		m_timer->stop();
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n ActionRpc(%s - %s): destructor called")
		% m_equipment.id % m_orderNum;
}

void ActionRpc::clean()
{
}

ActionRpc::SincomResult ActionRpc::callRequest(bool inc)
{
	if (inc)
		m_orderNum = m_equipment.nextOrderNumber();

	m_requestThread.start(this, &ActionRpc::requestProcessing);

	return ActionRpc::Async;
}

DWORD ActionRpc::requestProcessing(LPVOID unused)
{
	ActionRpc::SincomResult callResult = ActionRpc::CallError;

	std::string hostname = m_equipment.hostname(),
				machine = m_equipment.id.equipmentAddress;
	long orderNum = m_orderNum;

	try {
		RpcResult rpcResult = doRequest(m_equipment.binding(),
										reinterpret_cast<const unsigned char *>( m_equipment.hostname().c_str() ),
										reinterpret_cast<const unsigned char *>( m_equipment.id.equipmentAddress.c_str() ),
										m_orderNum );
		if ( !rpcResult.rpcException )
		{
			if ( rpcResult.resultCode == 0 )
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\nEquipment(%s): Request %s %s") % m_equipment.id % m_requestText % (m_synchronous ? "executed" : "accepted");
				callResult = m_synchronous ? ActionRpc::ResultOk : ActionRpc::Timeout;
			}
			else
			{
				DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nEquipment(%s): Request %s refused : %s / %s") % m_equipment.id % m_requestText % rpcResult.resultCode % resultCodeToText(rpcResult.resultCode);
				callResult = ActionRpc::SincomError;
			}
		}
		else
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nEquipment(%s): Request %s with exception : %s / %s") % m_equipment.id % m_requestText % rpcResult.rpcExceptionCode % ServNT::ErrorSystemBase::errorCodeToText(rpcResult.rpcExceptionCode);
			callResult = ActionRpc::CallError;
		}
	}
	catch (const ErrorBadVersion &)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nEquipment(%s): Request %s with exception \"BadSincomVersion\"") % m_equipment.id % m_requestText;
	}

	Interface::global().eventManager.pushEvent(new EventRpcComplete(hostname.c_str(), machine.c_str(), orderNum, callResult));

	return 0;
}

void ActionRpc::startTimer(unsigned long delay)
{
	if (!m_timer.get())
		m_timer.reset(new DevIOTimer);

	m_timer->setCallBack(this, &ActionRpc::timerTimeout);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Waiting %d ms for Equipment(%s)")
		% delay
		% m_equipment.id;

	m_timer->start(delay);
}

void ActionRpc::stopTimer()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n ActionRpc timer stopped for Equipment(%s)")
		% m_equipment.id;
	if (m_timer.get())
		m_timer->stop();
}

void ActionRpc::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipment( m_equipment.id, event, m_orderNum, EventTimerEquipment::TO_RESPONSE )
		);
}

const char * ActionRpc::resultCodeToText(long resultCode)
{
	switch (resultCode)
	{
		case -70:
			return "(ERR_WAIT_TIMEOUT) Appears in log file after expiry of a waiting time after an unsuccessful attempt to send";

		case -97:
			return "(ERR_RESTARTING) RPC return value, if an RPC arrives during restart";

		case -98:
			return "(ERR_ORDERLIST_FULL) RPC return value, if the SINCOM internal order list is full. Wait and repeat call";

		case -99:
			return "(ERR_NOT_SUPPORTED) RPC return value, if RPC is not supported. E.g. T_TPS_M is sent to a machine";

		case -100:
			return "(ERR_WRONG_MACHINE) RPC return value, if the machine name is incorrect.";

		case -110:
			return "(ERR_WRONG_HOST) RPC return value, if the host name is incorrect.";

		case -200:
			return "(ERR_FUNCT_BUSY) 1: RPC return value if an identical function is already running. 2: With R_REPORT_H, if C_TPORDER_M arrives before the previous TPA is completed.";

		case -203:
			return "(ERR_R_NC4WPC_M) R_REPORT_H with an error after R_NC4WPC_M";

		case -250:
			return "(ERR_DEL_FILE) R_REPORT_H, if the file in the DH server cannot be deleted.";

		case -300:
			return "(ERR_GET_FILE) RPC return value, if the file cannot be obtained from the host computer.";

		case -301:
			return "(ERR_NC_RENAME) R_REPORT_H when a long file name is shortened to 8.3";

		case -302:
			return "(ERR_NC_FILESTATUS) R_REPORT_H when the file data is set with R_DATA_M (SFct=1)";

		case -310:
			return "(ERR_DH_CREATE) R_REPORT_H with an error in dh_create";

		case -320:
			return "(ERR_DH_GETFILE) R_REPORT_H with an error, when the program is not in data management";

		case -400:
			return "(ERR_PUT_FILE) RPC return value if the file cannot be transferred to the host computer";

		case -500:
			return "(ERR_DDE_CONNECT) R_REPORT_H with DDE connect error for R_DDEDATA_M";

		case -510:
			return "(ERR_DDE_POKE) R_REPORT_H with DDE poke error for R_DDEDATA_M";

		case -600:
			return "(ERR_TOOLDATADESCR) R_REPORT_H with tool request with wrong data structure number";

		case -610:
			return "(ERR_GET_TOOLDATA) R_REPORT_H with tool request, read error in tool data";

		case -700:
			return "(ERR_TPS) R_REPORT_H, if TPS acknowledges a TPA with error.";

		case -800:
			return "(ERR_T_VAR_M) R_REPORT_H on error of T_VAR_M";

		case -805:
			return "(ERR_R_VAR_M) R_REPORT_H on error of R_VAR_M";

		case -810:
			return "(ERR_VARSET) R_REPORT_H with unknown variable set (SCVARSET.INI)";

		case -820:
			return "(ERR_VARSET) R_REPORT_H on error in variable set";

		case -6003:
			return "(ERR_FILE_NOT_FOUND) R_REPORT_H after T_DATA_M (SFct=10), name 1 probably wrong";

		case -6020:
			return "(ERR_TOOL_NOT_FOUND) R_REPORT_M after T_DATA_H (SFct=21 to 23), when the tool required has not been found.";
	}

	return "";
}

} }
