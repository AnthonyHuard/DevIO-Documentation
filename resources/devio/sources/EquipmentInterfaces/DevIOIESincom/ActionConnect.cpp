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

#include "ActionConnect.h"
#include "Equipment.h"
#include "EventReadWriteData.h"
#include "Interface.h"
#include "EventRpcComplete.h"
#include <DevIOKitTrace.h>


namespace DevIO { namespace Sincom {


// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: ActionRpc( equipment )
	, m_connectRequest( connectRequest )
	, m_waitingEndConnect( false )
	, m_alarmsRequested( false )
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	stopTimer();
	m_waitingEndConnect = false;
	m_alarmsRequested = false;
	Action::clean();

	if (m_connectRequest.valid())
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

RpcResult ActionConnect::doRequest(RPC_BINDING_HANDLE binding, const unsigned char *hostName, const unsigned char *machine, long orderNum)
{
	std::ostringstream oss;
	oss	<< "T_REPORT_M("
		<< "host=" << hostName
		<< ", machine=" << machine
		<< ", orderNum=" << orderNum
		<< ")";
	m_requestText = oss.str();

	return m_equipment.getRpcMachine()->t_report_m(	binding,
													const_cast<unsigned char *>(hostName),
													const_cast<unsigned char *>(machine),
													orderNum );
}

Action::Result ActionConnect::start()
{
	m_equipment.connect(m_connectRequest.data());

	m_connectRequest = DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT>(); // Acquitter la connexion

	m_waitingEndConnect = true;
	startTimer(0); // Il faut détruire l'event, donc sortir du start

	return StillActive;
}

Action::Result ActionConnect::processEvent(const EventTimerEquipment & event)
{
	if (m_waitingEndConnect)
	{
		m_waitingEndConnect = false;

		DEVIO_SRV_WRITE sSrvWrite;
		memset( &sSrvWrite, 0, sizeof sSrvWrite );
		sSrvWrite.sHeader.usAcces				= DEVIO_ASYNCHRONE;
		sSrvWrite.sHeader.sStatus.usEquipment	= DEVIO_OK;
		sSrvWrite.hEquipmentHandle				= DEVIO_NO_HANDLE;
		sSrvWrite.hBlocHandle					= DEVIO_NO_HANDLE;
		sSrvWrite.sHeader.sPassport.ulNumBloc	= DEVIO_UNSIGNIFIANT;
		sSrvWrite.usNumberOfData = 1;
		strcpy( (PSZ)sSrvWrite.aucEquipmentAddress, m_equipment.id.equipmentAddress.c_str() );

		strcpy( (PSZ)sSrvWrite.aucBlocAddress, "ALARMS" );
		sSrvWrite.usBlocTypeIO = DEVIO_INPUT;

		DevIOReqSendL(	(PSZ) Interface::global().serverName().c_str(),
						DEVIO_RID_UNSOLLICITED_WRITE,
						&sSrvWrite,
						sizeof(DEVIO_SRV_WRITE),
						DEVIO_PRIORITY_MIDDLE_HIGH );

		startTimer(1000);

		return StillActive;
	}
	else if (m_equipment.requestPendingAlarms() && !m_alarmsRequested)
	{
		SincomResult result = callRequest();

		if (result == ActionRpc::Async)
		{
			return StillActive;
		}
		else if (result == ActionRpc::Timeout)
		{
			startTimer(m_equipment.timeout());
			m_alarmsRequested = true;
			return StillActive;
		}

		if (result == ActionRpc::ResultOk)
			return Completed;

		return Failed;
	}

	return Completed;
}

Action::Result ActionConnect::processEvent(const EventReadWriteData & event)
{
	stopTimer();
	m_equipment.recordAlarmNumbers(const_cast<EventReadWriteData &>(event).m_readWriteRequest.data());
	const_cast<EventReadWriteData &>(event).resetRequest();

	if (m_equipment.requestPendingAlarms())
	{
		SincomResult result = callRequest();

		if (result == ActionRpc::Async)
		{
			return StillActive;
		}
		else if (result == ActionRpc::Timeout)
		{
			startTimer(m_equipment.timeout());
			m_alarmsRequested = true;
			return StillActive;
		}

		if (result == ActionRpc::ResultOk)
			return Completed;

		return Failed;
	}

	return Completed;
}

Action::Result ActionConnect::processEvent(const EventRpcComplete & event)
{
	if (event.m_result == ActionRpc::Timeout)
	{
		startTimer(m_equipment.timeout());
		m_alarmsRequested = true;
		return StillActive;
	}

	if (event.m_result == ActionRpc::ResultOk)
		return Completed;

	return Failed;
}

Action::Result ActionConnect::processEvent(const EventRpc & event)
{
	stopTimer();
	m_equipment.processAlarmReport(event);
	return Completed;
}


} }
