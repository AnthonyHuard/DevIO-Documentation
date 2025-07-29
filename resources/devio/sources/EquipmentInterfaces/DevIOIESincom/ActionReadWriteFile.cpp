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

#include "ActionReadWriteFile.h"
#include "Equipment.h"
#include "EventRpc.h"
#include "Interface.h"

#include <DevIoKitTime.h>
#include <DevIOKitTrace.h>

namespace DevIO { namespace Sincom {

ActionReadWriteFile::SynchronizedJobQueue ActionReadWriteFile::m_synchronizedJobQueue;
std::vector<DevIOSharedPtr<DevIO::kit::Thread> > ActionReadWriteFile::m_copyThreads;

ActionReadWriteFile::ActionReadWriteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest, bool synchronous)
	: ActionRpc( equipment, synchronous )
	, m_fileRequest( fileRequest )
	, m_fileProcessingIndex(-1)
	, m_fileStateIndex(-1)
	, m_filePercentIndex(-1)
	, m_fileSizeIndex(-1)
	, m_fileLineIndex(-1)
	, m_fileSizeTransferedIndex(-1)
	, m_finalResult(ActionRpc::ResultOk)
{
}

void ActionReadWriteFile::clean()
{
	Action::clean();
	setState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

void ActionReadWriteFile::setState(USHORT usState)
{
	m_fileRequest->usState = usState;
	m_fileRequest->sTime = DevIOTime::now();

}

Action::Result ActionReadWriteFile::processEvent(const EventTimerEquipment & event)
{
	setState( DEVIO_MAX_ECHANGES );
	return Failed;
}

void ActionReadWriteFile::prepareCopyJobs()
{
	if (m_copyThreads.size())
		return;

	SYSTEM_INFO sysinfo;
	GetSystemInfo( &sysinfo );
	DWORD numCPU = sysinfo.dwNumberOfProcessors;

	for (DWORD i = 0; i < numCPU; ++i)
	{
		DevIOSharedPtr<DevIO::kit::Thread> thread( new DevIO::kit::Thread );
		m_copyThreads.push_back(thread);
		thread->start( &ActionReadWriteFile::copyProcessing );
	}
}

DWORD ActionReadWriteFile::copyProcessing(LPVOID unused)
{
	try {
		while(true)
		{
			Job::Ptr job = m_synchronizedJobQueue.getJob();

			std::string sharedDir;
			if (job->source.find("\\\\") == 0)
			{
				if (job->source.find("\\\\{m}\\") == 0)
				{
					sharedDir = "\\\\" + job->machineHostname + "\\" + job->source.substr(6);
					job->source = sharedDir;
				}
				else
					sharedDir = job->source;
			}
			else if (job->destination.find("\\\\") == 0)
			{
				if (job->destination.find("\\\\{m}\\") == 0)
				{
					sharedDir = "\\\\" + job->machineHostname + "\\" + job->destination.substr(6);
					job->destination = sharedDir;
				}
				else
					sharedDir = job->destination;
			}
			bool ok = true;
			if (!sharedDir.empty())
			{
				LogInfo logInfo = job->logInfo;

				size_t p1 = sharedDir.find("\\", 2);
				if (p1 != std::string::npos)
				{
					size_t p2 = sharedDir.find("\\", p1 + 1);
					if (p2 != std::string::npos)
						sharedDir.erase(p2);
				}
				logInfo.sharedDirectory = sharedDir;

				Login login(job->machine, logInfo);
				try {
					login.connect(job->session, Login::ForceNewLogin);
				}
				catch (ServNT::Error& e)
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Login::connect: connect error : %s")
						% e;
					ok = false;
				}

				if (ok)
				{
					ok = (CopyFile(job->source.c_str(), job->destination.c_str(), FALSE) != 0);
					if (!ok)
						DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n CopyFile(%s, %s) error : %s (%s)")
							% job->source.c_str()
							% job->destination.c_str()
							% errorCodeToText(GetLastError())
							% GetLastError();
				}
			}
			else
			{
				ok = (CopyFile(job->source.c_str(), job->destination.c_str(), FALSE) != 0);
				if (!ok)
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n CopyFile(%s, %s) error : %s (%s)")
						% job->source.c_str()
						% job->destination.c_str()
						% errorCodeToText(GetLastError())
						% GetLastError();
			}
			Interface::global().eventManager.pushEvent(new EventRpc(job->hostname, job->machine, job->orderNum, !ok));
		}
	}
	catch (SynchronizedJobQueue::Error& )
	{
	}

	return 0;
}

void ActionReadWriteFile::deleteTmpFile(bool put)
{
	if (m_equipment.ftpOk())
	{
		m_actionSincomFtp.reset(new ActionSincomFtp(m_equipment, m_orderNum, m_source, m_destination, m_tmpFile) );
		m_actionSincomFtp->startProcessFTP(DEVIO_DEL, put);
		return;
	}

	std::string tmpDir = put ? m_equipment.putDirectory() : m_equipment.getDirectory();
	std::string sharedDir;
	if (tmpDir.find("\\\\") == 0)
	{
		if (tmpDir.find("\\\\{m}\\") == 0)
		{
			sharedDir = "\\\\" + m_equipment.machineHostname() + "\\" + tmpDir.substr(6);
			tmpDir = sharedDir;
		}
		else
			sharedDir = tmpDir;
	}
	bool ok = true;
	if (!sharedDir.empty())
	{
		LogInfo logInfo = m_equipment.logInfo();

		size_t p1 = sharedDir.find("\\", 2);
		if (p1 != std::string::npos)
		{
			size_t p2 = sharedDir.find("\\", p1 + 1);
			if (p2 != std::string::npos)
				sharedDir.erase(p2);
		}
		logInfo.sharedDirectory = sharedDir;

		Login login(m_equipment.id.equipmentAddress, logInfo);
		try {
			login.connect(m_equipment.session(), Login::ForceNewLogin);
		}
		catch (ServNT::Error& e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Login::connect: connect error : %s")
				% e;
			ok = false;
		}

		if (ok)
			DeleteFile((tmpDir + "\\" + m_tmpFile).c_str());
	}
	else
		DeleteFile((tmpDir + "\\" + m_tmpFile).c_str());
}

std::string ActionReadWriteFile::errorCodeToText(unsigned long aErrorCode)
{
	class FormatMessageBuffer
	{
		public:
			FormatMessageBuffer() : buffer( 0 ){}
			~FormatMessageBuffer() { if ( buffer ) LocalFree( buffer ); }
			LPVOID & get() { return buffer; }
 		private:
			LPVOID buffer;
	};

	FormatMessageBuffer buffer;

	if ( FormatMessage(	FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_FROM_SYSTEM,
						0,
						aErrorCode,
						0,
						reinterpret_cast<LPTSTR>( &buffer.get() ),
						0,
						0 ) == 0 )
	{
		// Message d'erreur introuvable
		return "";
	}
	else
	{
		// Message d'erreur obtenu
		std::string msg = static_cast<LPTSTR>( buffer.get() );
		while (msg.length() > 0 && (msg[msg.length() - 1] == '\n' || msg[msg.length() - 1] == '\r'))
			msg.erase(msg.length() - 1);
		return msg;
	}
}

//---------------------------------------------------------------

ActionReadWriteFile::SynchronizedJobQueue::SynchronizedJobQueue()
{
	m_sem = CreateSemaphore(0, 0, 0x7fffffff, 0);
	m_mutex = CreateMutex(0, 0, 0);
}

void ActionReadWriteFile::SynchronizedJobQueue::submitJob(Job::Ptr job)
{
	DWORD r = WaitForSingleObject(m_mutex, INFINITE);
	if (r != WAIT_OBJECT_0)
	{
		throw SynchronizedJobQueue::Error::create("Mutex Error");
	}
	m_jobQueue.push(job);
	ReleaseMutex(m_mutex);
	ReleaseSemaphore(m_sem, 1, 0);
}

ActionReadWriteFile::Job::Ptr ActionReadWriteFile::SynchronizedJobQueue::getJob()
{
	Job::Ptr job;
	DWORD r = WaitForSingleObject(m_sem, INFINITE);
	if (r != WAIT_OBJECT_0)
	{
		throw SynchronizedJobQueue::Error::create("Semaphore Error");
	}
	r = WaitForSingleObject(m_mutex, INFINITE);
	if (r != WAIT_OBJECT_0)
	{
		throw SynchronizedJobQueue::Error::create("Mutex Error");
	}
	job = m_jobQueue.front();
	m_jobQueue.pop();
	ReleaseMutex(m_mutex);
	return job;
}

ActionReadWriteFile::SynchronizedJobQueue::~SynchronizedJobQueue()
{
	CloseHandle(m_sem);
	CloseHandle(m_mutex);
}

} }
