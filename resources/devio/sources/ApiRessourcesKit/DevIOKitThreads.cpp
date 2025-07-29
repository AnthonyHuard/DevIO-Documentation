//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2008					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning( disable: 4275 )

#define _DEVIO_KIT_

#include "DevIOKitThreads.h"
#include "DevIOCreateThread.h"

namespace DevIO { namespace kit {
	typedef DevIOScopedLockPtr<ThreadBase> ThreadBaseLocked;
} }

DevIO::kit::ThreadBase::~ThreadBase()
{
	if ( m_handle )
	{
		CloseHandle( m_handle );
		m_handle = 0;
	}
}

volatile DevIOMutex & DevIO::kit::ThreadBase::mutex() volatile
{
	return m_mutex;
}

void DevIO::kit::ThreadBase::start(BaseCallBackInvocator * callBackInvocator) volatile
{
	ThreadBaseLocked selfLocked(this);

	if ( m_handle )
	{
		CloseHandle( m_handle );
		m_handle = 0;
	}

	DWORD id;
	m_handle = DevIOCreateThread( NULL, 0, internalCallback, callBackInvocator, 0, &id );

	if ( m_handle == NULL ) throw ErrorStart();
}

bool DevIO::kit::ThreadBase::wait( unsigned long milliseconds ) volatile
{
	HANDLE handle;

	// Bloc protégé
	{
		ThreadBaseLocked selfLocked(this);
		handle = m_handle;
	}

	if ( !handle ) return true;

	DWORD result = WaitForSingleObject( handle, milliseconds );

	if ( result == WAIT_FAILED ) throw ErrorWait();
	if ( result == WAIT_TIMEOUT ) return false;
	return true;
}

DWORD WINAPI DevIO::kit::ThreadBase::internalCallback(LPVOID pParameter)
{
	BaseCallBackInvocator * callBackInvocator = static_cast<BaseCallBackInvocator *>(pParameter);

	DWORD result = callBackInvocator->call();
	delete callBackInvocator;

	return result;
}
