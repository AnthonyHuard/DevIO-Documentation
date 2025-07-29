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

#ifndef _mevths_Lock_
#define _mevths_Lock_

#include "DevIOKitMutex.h"

namespace DevIO { namespace EventHubServer {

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
			void acquire() volatile
			{
				EnterCriticalSection(const_cast<CRITICAL_SECTION *>(&m_criticalSection));
			}

			bool tryAcquire() volatile
			{
				return TryEnterCriticalSection(const_cast<CRITICAL_SECTION *>(&m_criticalSection)) != FALSE;
			}

			void release() volatile
			{
				LeaveCriticalSection(const_cast<CRITICAL_SECTION *>(&m_criticalSection));
			}

			CRITICAL_SECTION m_criticalSection;

			friend class ScopedLock;
			friend class ScopedUnlock;
	};

	class ScopedLock : private DevIONonCopiable
	{
		public:
			ScopedLock(volatile Mutex & mutex)
				: m_mutex(mutex)
			{
				m_mutex.acquire();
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
			ScopedUnlock(volatile Mutex & mutex)
				: m_mutex(mutex)
			{
				m_mutex.release();
			}

			~ScopedUnlock()
			{
				m_mutex.acquire();
			}

		private:
			volatile Mutex & m_mutex;
	};

}}

#endif _mevths_Lock_

