//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning( disable : 4275 4786 )

#include "IotHubServer.h"

namespace DevIO { namespace IoTHubServer {

void Mutex::acquire(const std::string& file, const std::string& function, unsigned long line) volatile
{
	if (!tryAcquire())
	{
		IoTHubServer::global().logMessage(IoTHubServer::IOTHUBSERVER_TRACE_LEVELS::IOTHUBSERVER_TRACE_LOCK_MESSAGES, 
			(boost::format("acquire : tryAcquire failed (thread %1% already owns the critical section -> lockCount %2% recursionCount %3%) \nfile[%4%] function[%5%] line[%6%]")
			% HandleToUlong(m_criticalSection.OwningThread)
			% (LONG)m_criticalSection.LockCount
			% (LONG)m_criticalSection.RecursionCount
			% file % function %line).str());
		// Blocks until the thread can take ownership of the critical section
		// Once a thread owns a critical section, it can make additional calls for enrcricalsection or tryentercriticalsection without blocking its execution
		EnterCriticalSection(const_cast<CRITICAL_SECTION*>(&m_criticalSection));
	}
}

bool Mutex::tryAcquire() volatile
{
	// TryAcquire : TRUE -> the critical section is correctly entered or if the current thread already has the critical section
	// TryAcquire : FALSE -> another thread already has the critical section (a thread can only take ownership of the critical section if RecursionCount is 0)
	BOOL locked = FALSE;	
	int i;
	for (i = 0; (locked = TryEnterCriticalSection(const_cast<CRITICAL_SECTION*>(&m_criticalSection))) == 0 && i < 2000; ++i)
		;
	return (locked != 0) ? true : false;
}

void Mutex::release() volatile
{
	// The thread must call leavecriticalsection once it enters the critical section
	LeaveCriticalSection(const_cast<CRITICAL_SECTION*>(&m_criticalSection));
}
}}