//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "ActionFocas.h"
#include "EventFocas.h"
#include "EventTimerEquipment.h"
#include "Interface.h"
#include <DevIOKitTrace.h>

#if defined(_M_AMD64)
#include <fwlib64.h>
#else
#include <fwlib32.h>
#endif

namespace DevIO { namespace Focas {

ActionFocas::SynchronizedJobQueue ActionFocas::m_synchronizedJobQueue;
std::vector<DevIOSharedPtr<DevIO::kit::Thread> > ActionFocas::m_focasThreads;
unsigned long ActionFocas::m_nextOrderNumber = 0;
unsigned long ActionFocas::m_nextJobNumber = 0;

ActionFocas::ActionFocas(Equipment& equipment)
:	Action(equipment)
{
	m_orderNum = nextOrderNumber();

	m_timer.setCallBack(this, &ActionFocas::timerTimeout);
}

ActionFocas::~ActionFocas()
{
	m_timer.stop();
}

void ActionFocas::clean()
{
}

void ActionFocas::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% m_equipment.id;

	m_timer.start(delay);
}

void ActionFocas::stopTimer()
{
	m_timer.stop();
}

void ActionFocas::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipment( m_equipment.id, event, m_orderNum, EventTimerEquipment::TO_RESPONSE )
		);
}

const char * ActionFocas::resultCodeToText(short resultCode)
{
	char *msg;
	switch (resultCode)
	{
		case EW_PROTOCOL: msg = "Protocol error (Ethernet version only)"; break;
		case EW_SOCKET: msg = "Socket error (Ethernet version only)"; break;
		case EW_NODLL: msg = "DLL file error"; break;
		case EW_BUS: msg = "Bus error (HSSB version only)"; break;
		case EW_SYSTEM2: msg = "System error (2) (HSSB version only)"; break;
		case EW_HSSB: msg = "Communication error of HSSB (HSSB version only)"; break;
		case EW_HANDLE: msg = "Handle number error"; break;
		case EW_VERSION: msg = "Version mismatch between the CNC/PMC and library"; break;
		case EW_UNEXP: msg = "Abnormal library state"; break;
		case EW_SYSTEM: msg = "System error (HSSB version only)"; break;
		case EW_PARITY: msg = "Shared RAM parity error (HSSB version only)"; break;
		case EW_MMCSYS: msg = "FANUC drivers installation error (HSSB version only)"; break;
		case EW_RESET: msg = "Reset or stop request"; break;
		case EW_BUSY: msg = "Busy"; break;
		case EW_OK: msg = "Normal termination"; break;
		case EW_FUNC: msg = "Error(function is not executed, or not available)"; break;
		case EW_LENGTH: msg = "Error(data block length error, error of number of data)"; break;
		case EW_NUMBER: msg = "Error(data number error)"; break;
		case EW_ATTRIB: msg = "Error(data attribute error)"; break;
		case EW_DATA: msg = "Error(data error)"; break;
		case EW_NOOPT: msg = "Error(no option)"; break;
		case EW_PROT: msg = "Error(write protection)"; break;
		case EW_OVRFLOW: msg = "Error(memory overflow)"; break;
		case EW_PARAM: msg = "Error(CNC parameter error)"; break;
		case EW_BUFFER: msg = "Error(buffer empty/full)"; break;
		case EW_PATH: msg = "Error(path number error)"; break;
		case EW_MODE: msg = "Error(CNC mode error)"; break;
		case EW_REJECT: msg = "Error(CNC execution rejection)"; break;
		case EW_DTSRVR: msg = "Error(Data server error)"; break;
		case EW_ALARM: msg = "Error(alarm)"; break;
		case EW_STOP: msg = "Error(stop)"; break;
		case EW_PASSWD: msg = "Error(State of data protection)"; break;
		default: msg = ""; break;
	}

	return msg;
}

USHORT ActionFocas::resultCodeToDevIO(short resultCode)
{
	USHORT err;
	switch (resultCode)
	{
		case EW_PROTOCOL: err = DEVIO_SYSTEM_ERROR; break;
		case EW_SOCKET: err = DEVIO_SYSTEM_ERROR; break;
		case EW_NODLL: err = DEVIO_SYSTEM_ERROR; break;
		case EW_BUS: err = DEVIO_NOT_SUPPORTED; break;
		case EW_SYSTEM2: err = DEVIO_NOT_SUPPORTED; break;
		case EW_HSSB: err = DEVIO_NOT_SUPPORTED; break;
		case EW_HANDLE: err = DEVIO_NOT_READY; break;
		case EW_VERSION: err = DEVIO_NOT_AVAILABLE; break;
		case EW_UNEXP: err = DEVIO_SYSTEM_ERROR; break;
		case EW_SYSTEM: err = DEVIO_SYSTEM_ERROR; break;
		case EW_PARITY: err = DEVIO_SYSTEM_ERROR; break;
		case EW_MMCSYS: err = DEVIO_SYSTEM_ERROR; break;
		case EW_RESET: err = DEVIO_BUSY; break;
		case EW_BUSY: err = DEVIO_BUSY; break;
		case EW_OK: err = DEVIO_OK; break;
		case EW_FUNC: err = DEVIO_NOT_AVAILABLE; break;
		case EW_LENGTH: err = DEVIO_BAD_PARAMETERS; break;
		case EW_NUMBER: err = DEVIO_BAD_PARAMETERS; break;
		case EW_ATTRIB: err = DEVIO_BAD_PARAMETERS; break;
		case EW_DATA: err = DEVIO_NO_DATA; break;
		case EW_NOOPT: err = DEVIO_NOT_AVAILABLE; break;
		case EW_PROT: err = DEVIO_ACCES_DENIED; break;
		case EW_OVRFLOW: err = DEVIO_OVERRUN_ERROR; break;
		case EW_PARAM: err = DEVIO_BAD_PARAMETERS; break;
		case EW_BUFFER: err = DEVIO_BUSY; break;
		case EW_PATH: err = DEVIO_BAD_PARAMETERS; break;
		case EW_MODE: err = DEVIO_ILLEGAL; break;
		case EW_REJECT: err = DEVIO_SYSTEM_ERROR; break;
		case EW_DTSRVR: err = DEVIO_SYSTEM_ERROR; break;
		case EW_ALARM: err = DEVIO_ILLEGAL; break;
		case EW_STOP: err = DEVIO_ILLEGAL; break;
		case EW_PASSWD: err = DEVIO_AUTHENTICATION_FAILURE; break;
		default: err = DEVIO_NO_OK; break;
	}

	return err;
}

void ActionFocas::prepareJobThreads(short tc)
{
	if (m_focasThreads.size())
		return;

	DWORD nbThread = tc;
	if (nbThread == (DWORD)-1)
	{
		SYSTEM_INFO sysinfo;
		GetSystemInfo( &sysinfo );
		nbThread = sysinfo.dwNumberOfProcessors;
	}

	for (DWORD i = 0; i < nbThread; ++i)
	{
		DevIOSharedPtr<DevIO::kit::Thread> thread( new DevIO::kit::Thread );
		m_focasThreads.push_back(thread);
		thread->start( &ActionFocas::focasProcessing );
	}
}

DWORD ActionFocas::focasProcessing(LPVOID unused)
{
	try {
		while(true)
		{
			Job::Ptr job = m_synchronizedJobQueue.getJob();
			job->process(job);
		}
	}
	catch (SynchronizedJobQueue::Error& )
	{
	}

	return 0;
}

void ActionFocas::submitJob(Job::Ptr job)
{
	job->setOrderNum( m_orderNum );
	m_jobs.insert(job);
}

void ActionFocas::commitJobs()
{
	for (JobPtrSet::iterator ii = m_jobs.begin(); ii != m_jobs.end(); ++ii)
		m_synchronizedJobQueue.submitJob(*ii);
}

void ActionFocas::rollbackJobs()
{
	m_jobs.clear();
}

bool ActionFocas::jobEnded(Job::Ptr job)
{
	m_jobs.erase(job);
	return m_jobs.size() == 0;
}

unsigned long ActionFocas::nextOrderNumber()
{
	return ++m_nextOrderNumber;
}

unsigned long ActionFocas::nextJobNumber()
{
	return ++m_nextJobNumber;
}

//---------------------------------------------------------------

ActionFocas::SynchronizedJobQueue::SynchronizedJobQueue()
{
	m_sem = CreateSemaphore(0, 0, 0x7fffffff, 0);
	m_mutex = CreateMutex(0, 0, 0);
}

void ActionFocas::SynchronizedJobQueue::submitJob(Job::Ptr job)
{
	DWORD r = WaitForSingleObject(m_mutex, INFINITE);
	if (r != WAIT_OBJECT_0)
	{
		throw SynchronizedJobQueue::Error::create("Mutex Error");
	}
	m_jobQueue.push_back(job);
	ReleaseMutex(m_mutex);
	ReleaseSemaphore(m_sem, 1, 0);
}

ActionFocas::Job::Ptr ActionFocas::SynchronizedJobQueue::getJob()
{
	Job::Ptr job;
	do {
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

		DWORD threadId = GetCurrentThreadId();

		for (JobQueue::iterator ii = m_jobQueue.begin(); ii != m_jobQueue.end(); ++ii)
		{
			if ((*ii)->threadAffinity != (DWORD)-1 && (*ii)->threadAffinity != threadId)
				continue;

			job = *ii;
			m_jobQueue.erase(ii);
			break;
		}

		ReleaseMutex(m_mutex);

		if (job.get() == 0)
			ReleaseSemaphore(m_sem, 1, 0);

	} while (job.get() == 0);
	job->threadId = GetCurrentThreadId();
	return job;
}

ActionFocas::SynchronizedJobQueue::~SynchronizedJobQueue()
{
	CloseHandle(m_sem);
	CloseHandle(m_mutex);
}

} }
