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

#ifndef _hs_technik_EventManager_h_
#define _hs_technik_EventManager_h_

#include "Event.h"

#include <DevIOKitThreads.h>
#include <DevIOKitMutex.h>
#include <queue>

namespace DevIO { namespace HSTechnikIE
{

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

	class EventManagerStarter
	{
		public:
			EventManagerStarter(volatile EventManager & eventManager);
			~EventManagerStarter();

		private:
			volatile EventManager & m_eventManager;
	};

} }

#endif
