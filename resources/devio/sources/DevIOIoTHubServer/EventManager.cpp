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

#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 )
#endif

#include "EventManager.h"
#include <DevIOKitError.h>
#include <DevIOKitTrace.h>

namespace DevIO { namespace IoTHubServer {

	EventManager::EventManager()
		: m_stopping(false)
	{
	}

	volatile DevIOMutex & EventManager::mutex() volatile
	{
		return m_eventQueueMutex;
	}

	void EventManager::startEventProcessing() volatile
	{
		m_eventProcessingThread.start(this, &EventManager::eventProcessing);
	}

	void EventManager::stopEventProcessing() volatile
	{
		// Envoyer l'évenement d'arret
		pushEvent(new EventQuit());

		// Attendre la fin du traitement
		m_eventProcessingThread.wait();

		// Vider la queue des évenements non traités
		EventManager::Locked selfLocked(this);
		while (!selfLocked->m_eventQueue.empty())
		{
			Event::Ptr pEvent = selfLocked->m_eventQueue.front();
			selfLocked->m_eventQueue.pop();
			pEvent->clean();
		}
	}

	void EventManager::quit() volatile
	{
		EventManager::Locked selfLocked(this);
		selfLocked->m_stopping = true;
	}

	void EventManager::pushEvent(Event * pEvent) volatile
	{
		Event::Ptr evnt(pEvent);

		pushEvent(evnt);
	}

	void EventManager::pushEvent(Event::Ptr pEvent) volatile
	{
		EventManager::Locked selfLocked(this);

		// Empiler l'évenement
		selfLocked->m_eventQueue.push(pEvent);

		// Signaler l'évenement
		m_eventQueueSemaphore.signal();
	}

	Event::Ptr EventManager::pullEvent() volatile
	{
		// Attendre qu'un evenement soit signalé
		m_eventQueueSemaphore.wait();

		EventManager::Locked selfLocked(this);

		// Dépiler l'évenement
		Event::Ptr pEvent = selfLocked->m_eventQueue.front();
		selfLocked->m_eventQueue.pop();

		return pEvent;
	}

}}