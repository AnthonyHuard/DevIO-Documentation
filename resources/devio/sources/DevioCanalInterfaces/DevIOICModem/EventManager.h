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

#ifndef EventManager_h
#define EventManager_h

#include "Event.h"
#include "DevIOKitThreads.h"

#include <queue>

namespace DevIO { namespace ICModem {

	class EventManager
	{
		friend class EventManagerStarter;
		friend class ActionQuit;

		public:
			typedef DevIOScopedLockPtr<EventManager> Locked;
			
			EventManager();
			~EventManager();

			void pushEvent(Event * pEvent) volatile;
			void pushPriorityEvent(Event * pEvent) volatile;
			
			volatile DevIOMutex & mutex() volatile;

		private:
			void startEventProcessing() volatile;
			void stopEventProcessing() volatile;
			void quit() volatile;
			Event::Ptr pullEvent() volatile;
			
			DWORD eventProcessing(LPVOID unused) volatile;

			typedef std::queue<Event::Ptr> EventQueue;

			volatile DevIO::kit::Thread	m_eventProcessingThread;
			volatile DevIOMutex			m_eventQueueMutex;
			volatile DevIOSemaphore		m_eventQueueSemaphore;
			EventQueue					m_eventQueue;
			EventQueue					m_priorityEventQueue;

			bool m_stopping;
	};

	class EventManagerStarter
	{
		public:
			EventManagerStarter(volatile EventManager & eventManager);
			~EventManagerStarter();

		private:
			volatile EventManager & m_eventManager;
	};

} }

#endif // EventManager_h
