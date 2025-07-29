//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "ActionReadFile.h"
#include "Equipment.h"
#include "EventRpc.h"
#include "EventRpcComplete.h"
#include "Interface.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace Sincom {

ActionReadFile::ActionReadFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWriteFile( equipment, fileRequest )
{
}

std::string ActionReadFile::traceName() const
{
	return "reading file";
}

RpcResult ActionReadFile::doRequest(RPC_BINDING_HANDLE binding, const unsigned char *hostName, const unsigned char *machine, long orderNum)
{
	std::ostringstream oss;
	oss	<< "T_DATA_M("
		<< "host=" << hostName
		<< ", machine=" << machine
		<< ", orderNum=" << orderNum
		<< ", sfc=" << 1
		<< ", name1=" << m_source
		<< ", name2="
		<< ")";
	m_requestText = oss.str();

	return m_equipment.getRpcMachine()->t_data_m(	binding,
													const_cast<unsigned char *>(hostName),
													const_cast<unsigned char *>(machine),
													orderNum,
													1,
													reinterpret_cast<unsigned char *>( const_cast<char *>(m_source.c_str()) ),
													reinterpret_cast<unsigned char *>( const_cast<char *>("") ) );
}

Action::Result ActionReadFile::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_fileRequest->usTypeIO != DEVIO_INPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input")
			% m_equipment.id;
		setState( DEVIO_ILLEGAL );
		return Failed;
	}

	m_destination = (PSZ)m_fileRequest->sFile.aucDirFileSource;
	m_source = (PSZ)m_fileRequest->sFile.aucDirFileEquipment;

	SincomResult result = callRequest();

	if (result == ActionRpc::Async)
	{
		return StillActive;
	}
	else if (result == ActionRpc::Timeout)
	{
		startTimer(m_equipment.timeout());
		return StillActive;
	}

	if (result == ActionRpc::ResultOk)
		return Completed;

	return Failed;
}

Action::Result ActionReadFile::processEvent(const EventRpcComplete & event)
{
	SincomResult result = event.m_result;

	if (result == ActionRpc::Timeout)
	{
		startTimer(m_equipment.timeout());
		return StillActive;
	}

	if (result == ActionRpc::ResultOk)
		return Completed;

	return Failed;
}

Action::Result ActionReadFile::processEvent(const EventRpc & event)
{
	if ( event.m_kind == EventRpc::EndOfUpload )
	{
		std::string::size_type p = event.m_localFullFileName.rfind("\\");
		if (p != std::string::npos)
			m_tmpFile = event.m_localFullFileName.substr(p+1);
		else
			m_tmpFile = event.m_localFullFileName;

		if (m_equipment.ftpOk())
		{
			m_actionSincomFtp.reset(new ActionSincomFtp(m_equipment, m_orderNum, m_source, m_destination, m_tmpFile) );
			m_actionSincomFtp->startProcessFTP(DEVIO_UNLOAD);
			return StillActive;
		}

		try {
			prepareCopyJobs();
			Job::Ptr job(new Job(	m_equipment.hostname(),
									m_equipment.machineHostname(),
									(PSZ)m_fileRequest->aucEquipmentAddress,
									m_orderNum,
									m_equipment.putDirectory() + "\\" + m_tmpFile,
									m_destination,
									m_equipment.logInfo(),
									m_equipment.session()));
			m_synchronizedJobQueue.submitJob(job);
		}
		catch (SynchronizedJobQueue::Error&)
		{
			return Failed;
		}

		return StillActive;
	}

	if (event.m_kind == EventRpc::Report)
	{
		m_fileRequest->usState = DEVIO_NO_OK;
		return Failed;
	}

	if ( event.m_kind == EventRpc::EndOfCopy )
	{
		if (event.m_copyError)
		{
			m_fileRequest->usState = DEVIO_ACCES_DENIED;
			return Failed;
		}

		m_fileRequest->usState = DEVIO_OK;
		deleteTmpFile(true);
		if (m_equipment.ftpOk())
			return StillActive;

		return Completed;
	}

	if (event.m_kind == EventRpc::EndOfDelete)
	{
		return m_fileRequest->usState == DEVIO_OK ? Completed : Failed;
	}

	return Failed;
}

} }
