//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mopcs_Lock_
#define _mopcs_Lock_

#include "DevIOKitMutex.h"

namespace DevIO { namespace IoTHubServer {

	class Mutex : private DevIONonCopiable
	{
		public:
			Mutex()
			{
				InitializeCriticalSection(&m_criticalSection);
			}

			~Mutex()
			{
				DeleteCriticalSection(&m_criticalSection);
			}

		private:
			void acquire(const std::string& file, const std::string& function, unsigned long line) volatile;
			void release() volatile;
			bool tryAcquire() volatile;

			DWORD owningThreadId() volatile
			{ 
				return HandleToUlong(m_criticalSection.OwningThread);
			}

			LONG lockCount() volatile
			{
				return m_criticalSection.LockCount;
			}

			LONG recursionCount() volatile
			{
				return m_criticalSection.RecursionCount;
			}

			CRITICAL_SECTION m_criticalSection;

			friend class ScopedLock;
			friend class ScopedUnlock;
	};

	class ScopedLock : private DevIONonCopiable
	{
		public:
			ScopedLock(volatile Mutex & mutex, const std::string& file, const std::string& function, unsigned long line)
				: m_mutex(mutex)
			{
				m_mutex.acquire(file, function, line);
				m_locked = true;
			}

			ScopedLock(volatile Mutex & mutex, bool)
				: m_mutex(mutex)
			{
				m_locked = m_mutex.tryAcquire();
			}

			~ScopedLock()
			{
				if (m_locked)
					m_mutex.release();
			}

			bool locked() const
			{
				return m_locked;
			}

		private:
			volatile Mutex & m_mutex;
			bool m_locked;
	};

	class ScopedUnlock : private DevIONonCopiable
	{
		public:
			ScopedUnlock(volatile Mutex & mutex, const std::string& file, const std::string& function, unsigned long line)
				: m_mutex(mutex)
				, m_file(file)
				, m_function(function)
				, m_line(line)
			{
				m_mutex.release();
			}

			~ScopedUnlock()
			{
				m_mutex.acquire(m_file, m_function, m_line);
			}

		private:
			volatile Mutex & m_mutex;
			std::string m_file;
			std::string m_function;
			unsigned long m_line;
	};

}}

#endif _mopcs_Lock_

