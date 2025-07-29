//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 )
#endif

#include "DNSManager.h"
#include "Error.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace ICSocket {

DNSManager::DNSManager()
	: m_stopping(false)
{
}

volatile DevIOMutex & DNSManager::mutex() volatile
{
	return m_eventQueueMutex;
}

void DNSManager::startEventProcessing() volatile
{
	m_eventProcessingThread.start(this, &DNSManager::eventProcessing);
}

void DNSManager::stopEventProcessing() volatile
{
	// Envoyer l'évenement d'arret
	pushEvent( new EventQuit() );

	// Attendre la fin du traitement
	m_eventProcessingThread.wait();

	// Vider la queue des évenements non traités
	DNSManager::Locked selfLocked(this);
	while ( !selfLocked->m_eventQueue.empty() )
	{
		Event::Ptr pEvent = selfLocked->m_eventQueue.front();
		selfLocked->m_eventQueue.pop();
		pEvent->clean();
	}
}

void DNSManager::quit() volatile
{
	DNSManager::Locked selfLocked(this);
	selfLocked->m_stopping = true;
}

void DNSManager::pushEvent(Event * pEvent) volatile
{
	DNSManager::Locked selfLocked(this);

	Event::Ptr event(pEvent);

	// Empiler l'évenement
	selfLocked->m_eventQueue.push( event );

	// Signaler l'évenement
	m_eventQueueSemaphore.signal();
}

Event::Ptr DNSManager::pullEvent() volatile
{
	// Attendre qu'un evenement soit signalé
	m_eventQueueSemaphore.wait();

	DNSManager::Locked selfLocked(this);

	// Dépiler l'évenement
	Event::Ptr pEvent = selfLocked->m_eventQueue.front();
	selfLocked->m_eventQueue.pop();

	return pEvent;
}

DWORD DNSManager::eventProcessing(LPVOID unused) volatile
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
