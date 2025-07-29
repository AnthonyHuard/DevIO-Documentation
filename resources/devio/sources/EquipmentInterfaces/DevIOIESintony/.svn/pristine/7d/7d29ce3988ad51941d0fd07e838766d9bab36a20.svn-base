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

#include "stdafx.h"

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "IESintonyEventManager.h"
#include "IESintonyInterface.h"
#include "DevIOCreateThread.h"

IESintonyEventManager::IESintonyEventManager()
	: m_stopping(false)
{
}

volatile DevIOMutex & IESintonyEventManager::mutex() volatile
{
	return m_eventQueueMutex;
}

void IESintonyEventManager::startEventProcessing() volatile
{
	IESintonyEventManager::Locked selfLocked(this);
	m_eventProcessingThread = DevIOCreateThread(0, 0, eventProcessing, selfLocked.get(), 0, 0);
}

void IESintonyEventManager::stopEventProcessing() volatile
{
	// Envoyer l'évenement d'arret
	pushEvent( new IESintonyEventQuit() );

	// Attendre la fin du traitement
	WaitForSingleObject(m_eventProcessingThread, INFINITE);

	CloseHandle(m_eventProcessingThread);

	// Vider la queue des évenements non traités
	IESintonyEventManager::Locked selfLocked(this);
	while ( !selfLocked->m_eventQueue.empty() )
	{
		IESintonyEventPtr pEvent = selfLocked->m_eventQueue.front();
		selfLocked->m_eventQueue.pop();
		pEvent->clean();
	}
}

void IESintonyEventManager::quit() volatile
{
	IESintonyEventManager::Locked selfLocked(this);
	selfLocked->m_stopping = true;
}

void IESintonyEventManager::pushEvent(IESintonyEvent * pEvent) volatile
{
	IESintonyEventManager::Locked selfLocked(this);

	// Empiler l'évenement
	selfLocked->m_eventQueue.push( IESintonyEventPtr(pEvent) );

	// Signaler l'évenement
	m_eventQueueSemaphore.signal();
}

IESintonyEventPtr IESintonyEventManager::pullEvent() volatile
{
	// Attendre qu'un evenement soit signalé
	m_eventQueueSemaphore.wait();

	IESintonyEventManager::Locked selfLocked(this);

	// Dépiler l'évenement
	IESintonyEventPtr pEvent = selfLocked->m_eventQueue.front();
	selfLocked->m_eventQueue.pop();

	return pEvent;
}

DWORD WINAPI IESintonyEventManager::eventProcessing(LPVOID lpParameter)
{
	IESintonyEventManager & self = *reinterpret_cast<IESintonyEventManager *>(lpParameter);
	self.eventProcessing();
	return 0;
}

void IESintonyEventManager::eventProcessing()
{
	IESintonyEquipments & equipments = IESintonyInterface::global().equipments();
	
	do
	{
		// Dépiler l'évenement
		IESintonyEventPtr pEvent = pullEvent();

		// Traiter l'évenement
		pEvent->process(equipments);
	}
	while ( !m_stopping || !equipments.empty() );
}
