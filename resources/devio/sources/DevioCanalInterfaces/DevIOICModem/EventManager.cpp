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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 )
#endif

#include "EventManager.h"
#include "EventQuit.h"
#include "ServError.h"

namespace DevIO { namespace ICModem {


// class EventManager

EventManager::EventManager()
	: m_stopping(false)
{
}

EventManager::~EventManager()
{
	// Vider la queue des évenements prioritaires non traités
	while ( !m_priorityEventQueue.empty() )
	{
		m_priorityEventQueue.front()->clean();
		m_priorityEventQueue.pop();
	}

	// Vider la queue des évenements non traités
	while ( !m_eventQueue.empty() )
	{
		m_eventQueue.front()->clean();
		m_eventQueue.pop();
	}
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
	pushEvent( new EventQuit() );

	// Attendre la fin du traitement
	m_eventProcessingThread.wait();
}

void EventManager::quit() volatile
{
	EventManager::Locked selfLocked(this);
	selfLocked->m_stopping = true;
}

void EventManager::pushEvent(Event * pEvent) volatile
{
	EventManager::Locked selfLocked(this);

	Event::Ptr event(pEvent);

	// Empiler l'évenement
	selfLocked->m_eventQueue.push( event );

	// Signaler l'évenement
	m_eventQueueSemaphore.signal();
}

void EventManager::pushPriorityEvent(Event * pEvent) volatile
{
	EventManager::Locked selfLocked(this);

	Event::Ptr event(pEvent);

	// Empiler l'évenement
	selfLocked->m_priorityEventQueue.push( event );

	// Signaler l'évenement
	m_eventQueueSemaphore.signal();
}

Event::Ptr EventManager::pullEvent() volatile
{
	// Attendre qu'un evenement soit signalé
	m_eventQueueSemaphore.wait();

	EventManager::Locked selfLocked(this);

	// Dépiler l'évenement
	if ( selfLocked->m_priorityEventQueue.empty() )
	{
		Event::Ptr pEvent = selfLocked->m_eventQueue.front();
		selfLocked->m_eventQueue.pop();
		return pEvent;
	}
	else
	{
		Event::Ptr pEvent = selfLocked->m_priorityEventQueue.front();
		selfLocked->m_priorityEventQueue.pop();
		return pEvent;
	}
}

DWORD EventManager::eventProcessing(LPVOID unused) volatile
{
	do
	{
		// Dépiler l'évenement
		Event::Ptr pEvent = pullEvent();

		// Traiter l'évenement
		try
		{
			pEvent->process();
		}
		catch ( ServNT::Error & e )
		{
			DevIOAnalyserError( const_cast<char *>( e.why().c_str() ) );
			pEvent->clean();
		}
	}
	while ( !m_stopping );

	return 0;
}


// class EventManagerStarter

EventManagerStarter::EventManagerStarter(volatile EventManager & eventManager)
	: m_eventManager( eventManager )
{
	m_eventManager.startEventProcessing();
}

EventManagerStarter::~EventManagerStarter()
{
	m_eventManager.stopEventProcessing();
}


} }
