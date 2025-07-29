//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _EventManager_h_
#define _EventManager_h_

#include "Event.h"
#include "DevIOKitThreads.h"

#include <queue>

class EventManager
{
	public:
		typedef DevIOScopedLockPtr<EventManager> Locked;
		
		EventManager();

		void startEventProcessing() volatile;
		void stopEventProcessing() volatile;
		void pushEvent(Event * pEvent) volatile;
		void quit() volatile;
		
		volatile DevIOMutex & mutex() volatile;

	private:
		Event::Ptr pullEvent() volatile;
		
		DWORD eventProcessing(LPVOID unused) volatile;

		typedef std::queue<Event::Ptr> EventQueue;

		volatile DevIO::kit::Thread	m_eventProcessingThread;
		volatile DevIOMutex			m_eventQueueMutex;
		volatile DevIOSemaphore		m_eventQueueSemaphore;
		EventQueue					m_eventQueue;

		bool m_stopping;
};

#endif // _EventManager_h_
