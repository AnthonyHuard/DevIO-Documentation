//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef DevIoKitMutex_h
#define DevIoKitMutex_h

#include "DevIoKitNonCopiable.h"
#include "DevIOKit.h"

//-----------------------------------------------------------------------------
class DEVIO_KIT DevIOMutex : private DevIONonCopiable
{
	public:
		DevIOMutex()
		{
			InitializeCriticalSection( &m_criticalSection );
		}

		~DevIOMutex()
		{
			DeleteCriticalSection( &m_criticalSection );
		}

	private:
		void acquire() volatile
		{
			EnterCriticalSection( const_cast<CRITICAL_SECTION *>(&m_criticalSection) );
		}

		void release() volatile
		{
			LeaveCriticalSection( const_cast<CRITICAL_SECTION *>(&m_criticalSection) );
		}

		CRITICAL_SECTION m_criticalSection;

	friend class DevIOScopedLock;
	friend class DevIOScopedUnLock;
};


//-----------------------------------------------------------------------------
class DEVIO_KIT DevIOScopedUnLock : private DevIONonCopiable
{
	public:
		DevIOScopedUnLock(volatile DevIOMutex & mutex)
			: m_mutex( mutex )
		{
			m_mutex.release();
		}

		~DevIOScopedUnLock()
		{
			m_mutex.acquire();
		}

	private:
		volatile DevIOMutex & m_mutex;
};
//-----------------------------------------------------------------------------
class DEVIO_KIT DevIOScopedLock : private DevIONonCopiable
{
	public:
		DevIOScopedLock(volatile DevIOMutex & mutex)
			: m_mutex( mutex )
		{
			m_mutex.acquire();
		}

		~DevIOScopedLock()
		{
			m_mutex.release();
		}

	private:
		volatile DevIOMutex & m_mutex;
};

//-----------------------------------------------------------------------------
template <class VolatileClass> class DevIOScopedLockPtr : public DevIOScopedLock
{
	public:
		typedef VolatileClass VolatileClass_type;

		explicit DevIOScopedLockPtr(volatile VolatileClass * pVolatileObject)
			: DevIOScopedLock( pVolatileObject->mutex() )
			, m_volatileObject( const_cast<VolatileClass *>(pVolatileObject) )
		{
		}

		~DevIOScopedLockPtr()
		{
		}

		VolatileClass * get() const
		{
			return m_volatileObject;
		}

		VolatileClass * operator->() const
		{
			return m_volatileObject;
		}

		VolatileClass & operator*() const
		{
			return *m_volatileObject;
		}

	private:
		VolatileClass * m_volatileObject;
};

//-----------------------------------------------------------------------------
class DEVIO_KIT DevIOSemaphore : private DevIONonCopiable
{
	public:
		DevIOSemaphore(LONG lMaximumCount = 100000)
		{
			m_handle = CreateSemaphore(0, 0, lMaximumCount, 0);
		}

		~DevIOSemaphore()
		{
			CloseHandle(m_handle);
		}

		BOOL wait(DWORD dwMilliseconds = INFINITE) volatile
		{
			return WaitForSingleObject(m_handle, dwMilliseconds) == WAIT_OBJECT_0;
		}

		void signal() volatile
		{
			ReleaseSemaphore(m_handle, 1, 0);
		}

	private:
		HANDLE m_handle;
};

//-----------------------------------------------------------------------------
class DEVIO_KIT DevIOEvent : private DevIONonCopiable
{
	public:
		enum ResetType
		{
			AutoReset = 0,
			ManualReset = 1
		};

		enum InitialState
		{
			NonSignaled = 0,
			Signaled = 1
		};

		DevIOEvent(ResetType resetType, InitialState initialState)
		{
			m_handle = CreateEvent(0, resetType, initialState, 0);
		}

		~DevIOEvent()
		{
			CloseHandle(m_handle);
		}

		BOOL wait(DWORD dwMilliseconds = INFINITE) volatile
		{
			return WaitForSingleObject(m_handle, dwMilliseconds) == WAIT_OBJECT_0;
		}

		void reset() volatile
		{
			ResetEvent(m_handle);
		}

		void set() volatile
		{
			SetEvent(m_handle);
		}

		void pulse() volatile
		{
			PulseEvent(m_handle);
		}

		const HANDLE & handle() const volatile
		{
			return const_cast<const HANDLE &>( m_handle );
		}

	private:
		HANDLE m_handle;
};

#endif // DevIoKitMutex_h
