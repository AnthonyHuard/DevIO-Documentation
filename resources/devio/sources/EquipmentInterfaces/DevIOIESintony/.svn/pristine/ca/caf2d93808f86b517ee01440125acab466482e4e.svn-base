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

#ifndef IESintonyEventManager_h
#define IESintonyEventManager_h

#include "IESintonyEvents.h"
#include "DevIoKitMemory.h"

#include <queue>

typedef DevIOSharedPtr<IESintonyEvent> IESintonyEventPtr;

//-----------------------------------------------------------------------------
/// @brief Gère la queue des évenements à destination des équipements.
class IESintonyEventManager
{
	public:
		typedef DevIOScopedLockPtr<IESintonyEventManager> Locked;
		
		IESintonyEventManager();

		// *** 
		// *** Fonctions volatiles (protégées) appelables depuis tous les threads ***
		// *** 

		volatile DevIOMutex & mutex() volatile;

		/// Démarrer le thread eventProcessing
		void startEventProcessing() volatile;

		/// Arrête et attend la fin du thread eventProcessing
		void stopEventProcessing() volatile;
		
		/// Ajouter un événement à traiter par le thread eventProcessing
		void pushEvent(IESintonyEvent * pEvent) volatile;

		void quit() volatile;
		
	private:
		IESintonyEventPtr pullEvent() volatile;
		
		static DWORD WINAPI eventProcessing(LPVOID lpParameter);
		void eventProcessing();

		typedef std::queue<IESintonyEventPtr> EventQueue;

		volatile HANDLE			m_eventProcessingThread;
		volatile DevIOMutex		m_eventQueueMutex;
		volatile DevIOSemaphore	m_eventQueueSemaphore;
		EventQueue				m_eventQueue;

		bool m_stopping; ///< Indicateur de demande d'arret du thread eventProcessing
};

#endif // IESintonyEventManager_h
