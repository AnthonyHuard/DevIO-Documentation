//
#include "DevioIETrendNonCopiable.h"

class DevIOIETrendMutex : private DevIOIETrendNonCopiable
{
	public:
		DevIOIETrendMutex()
		{		
			InitializeCriticalSection( &m_criticalSection );
		}
		~DevIOIETrendMutex()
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
	friend class DevIOIETrendScopedLock;
};

//-----------------------------------------------------------------------------
class DevIOIETrendScopedLock : private DevIOIETrendNonCopiable
{
	public:
		DevIOIETrendScopedLock(volatile DevIOIETrendMutex & mutex)
			: m_mutex( mutex )
		{
			m_mutex.acquire();
		}
		~DevIOIETrendScopedLock()
		{
			m_mutex.release();
		}
	private:
		volatile DevIOIETrendMutex & m_mutex;
};

//-----------------------------------------------------------------------------
template <class VolatileClass> class DevIOIETrendScopedLockPtr : public DevIOIETrendScopedLock
{
	public:
		typedef VolatileClass VolatileClass_type;

		explicit DevIOIETrendScopedLockPtr(volatile VolatileClass * pVolatileObject)
			: DevIOIETrendScopedLock( pVolatileObject->mutex() )
			, m_volatileObject( const_cast<VolatileClass *>(pVolatileObject) )
		{
		}
		~DevIOIETrendScopedLockPtr()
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
class DevIOIETrendSemaphore
{
	public:
		DevIOIETrendSemaphore(LONG lMaximumCount = 100000)
		{
			m_handle = CreateSemaphore(0, 0, lMaximumCount, 0);
		}

		~DevIOIETrendSemaphore()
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