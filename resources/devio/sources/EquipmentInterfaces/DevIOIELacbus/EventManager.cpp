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
   #pragma warning( disable : 4275 4251 4786 )
#endif

#include "EventManager.h"
#include "Error.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {

EventManager::EventManager()
	: m_stopping(false)
	, m_lastPulled(clock())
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
	
	//DDM10199: Sécurité pour contourner le cas de plusieurs push simultannés (>5) suite à une période d'accalmie
	// qui nous fait rentrer dans le Watchdog
	if(selfLocked->m_eventQueue.size() == 1)
		m_lastPulled = clock();
	// Watchdog : si on n'a pas extrait de message depuis plus de 10s et il y a plus de 5 messages dans la queue
	//  alors on provoque un arrêt avec minidump
	if ( (clock() - m_lastPulled) > 10 * CLOCKS_PER_SEC && selfLocked->m_eventQueue.size() > 5 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Détection de blocage du traitement des événements.");
		//DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Arrêt du processus avec création de dump");
		//(*(char*)0) = 0; // Access violation : le dump doit nous dire ou sont les autres threads
	}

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

	m_lastPulled = clock();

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
		catch ( Error & e )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
			pEvent->clean();
		}
	}
	while ( !m_stopping );

	return 0;
}

} }
