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

#ifndef _bacnetie_EventManager_h_
#define _bacnetie_EventManager_h_

#include "BACnetIE/Event.h"
#include "DevIOKitThreads.h"

#include <queue>

namespace DevIO { namespace BACnetIE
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

} }

#endif // _bacnetie_EventManager_h_
