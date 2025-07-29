//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_KeyboardManager_h_
#define _icnull2_KeyboardManager_h_

#include "Event.h"
#include "DevIOKitThreads.h"
#include "DevIoKitAutoRequest.h"

#include <queue>

namespace DevIO { namespace ICNull2
{

	class KeyboardManager
	{
		public:
			typedef DevIOScopedLockPtr<KeyboardManager> Locked;
		
			KeyboardManager();

			void startKeyboardProcessing() volatile;
			void stopKeyboardProcessing() volatile;
			void quit() volatile;
			
			volatile DevIOMutex & mutex() volatile;
			


		private:
			
			DWORD keyboardProcessing(LPVOID unused) volatile;
			


			volatile DevIO::kit::Thread	m_keyboardProcessingThread;
			volatile DevIOMutex			m_eventQueueMutex;
			volatile DevIOSemaphore		m_eventQueueSemaphore;

			bool m_stopping;
	};

} }

#endif // _icsocket_EventManager_h_
