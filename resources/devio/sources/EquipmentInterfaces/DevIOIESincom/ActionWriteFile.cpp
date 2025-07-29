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
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#define _WIN32_WINNT 0x0400

#include "ActionWriteFile.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventRpc.h"
#include "EventRpcComplete.h"
#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

namespace DevIO { namespace Sincom {

ActionWriteFile::ActionWriteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWriteFile( equipment, fileRequest )
	, m_fileType(0)
	, m_firstStageOk(false)
{
}

std::string ActionWriteFile::traceName() const
{
	return "writing file";
}

RpcResult ActionWriteFile::doRequest(RPC_BINDING_HANDLE binding, const unsigned char *hostName, const unsigned char *machine, long orderNum)
{
	if (m_firstStageOk)
	{
		std::ostringstream oss;
		oss	 << "C_ORDER_M("
			<< "host=" << hostName
			<< ", machine=" << machine
			<< ", orderNum=" << orderNum
			<< ", sfc=" << 2
			<< ", name1=" << m_destination
			<< ", name2="
			<< ", name3="
			<< ", name4="
			<< ", parameter1=" << 0
			<< ", parameter2=" << 0
			<< ", parameter3=" << 0
			<< ", parameter4=" << 0
			<< ")";
		m_requestText = oss.str();

		RpcMachine::Fct_c_order_m c_order_m = m_equipment.getRpcMachine()->c_order_m;
		if ( c_order_m == 0 )
		{
			throw ErrorBadVersion();
		}

		return c_order_m(	binding,
							const_cast<unsigned char *>(hostName),
							const_cast<unsigned char *>(machine),
							orderNum,
							2,
							reinterpret_cast<unsigned char *>( const_cast<char *>(m_destination.c_str()) ),
							reinterpret_cast<unsigned char *>( const_cast<char *>("") ),
							reinterpret_cast<unsigned char *>( const_cast<char *>("") ),
							reinterpret_cast<unsigned char *>( const_cast<char *>("") ),
							0,
							0,
							0,
							0 );
	}
	else
	{
		std::ostringstream oss;
		oss	<< "R_DATA_M("
			<< "host=" << hostName
			<< ", machine=" << machine
			<< ", orderNum=" << orderNum
			<< ", sfc=" << 1
			<< ", name1=" << m_destination
			<< ", name2=" << m_tmpFile
			<< ", date=" << 0
			<< ", lastFile=" << 1
			<< ")";
		m_requestText = oss.str();

		return m_equipment.getRpcMachine()->r_data_m(	binding,
														const_cast<unsigned char *>(hostName),
														const_cast<unsigned char *>(machine),
														orderNum,
														1,
														reinterpret_cast<unsigned char *>( const_cast<char *>(m_destination.c_str()) ),
														reinterpret_cast<unsigned char *>( const_cast<char *>(m_tmpFile.c_str()) ),
														0, // Date
														1 );
	}
}

Action::Result ActionWriteFile::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_fileRequest->usTypeIO != DEVIO_OUTPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setState( DEVIO_ILLEGAL );
		return Failed;
	}

	for (DEVIO_OBJECT_NUMBER i = 0; i < m_fileRequest->usNumberOfData; ++i)
	{
		if (strcmp((PSZ)m_fileRequest->sObject[i].aucAddress, "-FT") == 0)
		{
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(m_fileRequest->sObject[i].usType), m_fileRequest->sObject[i].sValue );
			devioValue >> m_fileType;
		}
		else if (strcmp((PSZ)m_fileRequest->sObject[i].aucAddress, "FILE_PROCESSING") == 0)
		{
			m_fileProcessingIndex = i;
		}
		else if (strcmp((PSZ)m_fileRequest->sObject[i].aucAddress, "FILE_STATE") == 0)
		{
			m_fileStateIndex = i;
		}
		else if (strcmp((PSZ)m_fileRequest->sObject[i].aucAddress, "FILE_%_LOAD") == 0)
		{
			m_filePercentIndex = i;
		}
		else if (strcmp((PSZ)m_fileRequest->sObject[i].aucAddress, "FILE_SIZE") == 0)
		{
			m_fileSizeIndex = i;
		}
		else if (strcmp((PSZ)m_fileRequest->sObject[i].aucAddress, "FILE_LINE") == 0)
		{
			m_fileLineIndex = i;
		}
		else if (strcmp((PSZ)m_fileRequest->sObject[i].aucAddress, "FILE_SIZE_TRANSFERED") == 0)
		{
			m_fileSizeTransferedIndex = i;
		}
	}

	m_source = (PSZ)m_fileRequest->sFile.aucDirFileSource;
	std::string::size_type p = m_source.rfind("\\");
	if (p != std::string::npos)
		m_tmpFile = m_source.substr(p+1);
	else
		m_tmpFile = m_source;
	m_destination = (PSZ)m_fileRequest->sFile.aucDirFileEquipment;

	if (m_equipment.ftpOk())
	{
		m_actionSincomFtp.reset(new ActionSincomFtp(m_equipment, m_orderNum, m_source, m_destination, m_tmpFile) );
		m_actionSincomFtp->startProcessFTP(DEVIO_LOAD);
		
		return StillActive;
	}

	try {
		prepareCopyJobs();
		Job::Ptr job(new Job(	m_equipment.hostname(),
								m_equipment.machineHostname(),
								(PSZ)m_fileRequest->aucEquipmentAddress,
								m_orderNum,
								m_source,
								m_equipment.getDirectory() + "\\" + m_tmpFile,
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

Action::Result ActionWriteFile::processEvent(const EventRpcComplete & event)
{
	SincomResult result = event.m_result;

	if (result == ActionRpc::Timeout)
	{
		startTimer(m_equipment.timeout());
		return StillActive;
	}

	return Failed;
}

Action::Result ActionWriteFile::processEvent(const EventRpc & event)
{
	if (event.m_kind == EventRpc::EndOfDelete)
	{
		return m_fileRequest->usState == DEVIO_OK ? Completed : Failed;
	}

	if (event.m_kind == EventRpc::EndOfCopy)
	{
		if (event.m_copyError)
			return Failed;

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

		deleteTmpFile(false);
		if (m_equipment.ftpOk())
			return StillActive;

		if (result == ActionRpc::ResultOk)
			return Completed;
	}

	if (event.m_kind == EventRpc::Report)
	{
		if (event.m_reportType == 5)
		{
			if (m_fileType == DEVIO_TYPE_FILE_DNC_MEM)
			{
				m_firstStageOk = true;

				SincomResult result = callRequest(true);

				if (result == ActionRpc::Async)
				{
					return StillActive;
				}
				else if (result == ActionRpc::Timeout)
				{
					startTimer(m_equipment.timeout());
					return StillActive;
				}

				return Failed;
			}

			m_fileRequest->usState = DEVIO_OK;

			deleteTmpFile(false);
			if (m_equipment.ftpOk())
				return StillActive;

			return Completed;
		}
		else if (event.m_reportType == 6 && m_fileType == DEVIO_TYPE_FILE_DNC_MEM)
		{
			m_fileRequest->usState = DEVIO_OK;

			deleteTmpFile(false);
			if (m_equipment.ftpOk())
				return StillActive;

			return Completed;
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): Receiving an error report %s for request %s")
							% m_equipment.id
							% event.m_number[0]
							% m_requestText;

		m_fileRequest->usState = DEVIO_NO_OK;

		deleteTmpFile(false);
		if (m_equipment.ftpOk())
			return StillActive;
	}

	return Failed;
}

} }
