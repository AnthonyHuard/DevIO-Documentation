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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 )
#endif

#include "EventManager.h"

#include <DevIOKitTrace.h>
#include <ServError.h>

namespace DevIO { namespace IEOpenProtocol {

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
	pushEvent( new EventQuit() );

	// Attendre la fin du traitement
	m_eventProcessingThread.wait();

	// Vider la queue des évenements non traités
	EventManager::Locked selfLocked(this);
	while ( !selfLocked->m_eventQueue.empty() )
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
	EventManager::Locked selfLocked(this);

	Event::Ptr event(pEvent);

	// Empiler l'évenement
	selfLocked->m_eventQueue.push( event );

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
		catch (const ServNT::Error &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n%s") % e;
			pEvent->clean();
		}
		catch (const std::exception &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n%s") % e.what();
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
