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

#ifndef OverlappedManager_h
#define OverlappedManager_h

#include "DevIOKitThreads.h"
#include "ServOverlappedResult.h"
#include <vector>

namespace DevIO { namespace ICModem {

	/// @brief Cette classe maintient un thread qui est réveillé à chaque fois qu'une fonctions Windows overlapped est terminée.
	class OverlappedManager
	{
		friend class OverlappedManagerStarter;

		public:
			typedef DevIOScopedLockPtr<OverlappedManager> Locked;
			
			/// @brief Erreur system lancée par OverlappedManager.
			class ErrorSystem : public ServNT::ErrorSystem<ErrorSystem> {};
			
			/// @brief Erreur message lancée par OverlappedManager.
			class ErrorMessage : public ServNT::ErrorMessage<ErrorMessage> {};

			OverlappedManager();

			void monitor(ServNT::OverlappedResult * pOverlappedResult) volatile;
			
			volatile DevIOMutex & mutex() volatile;

		private:
			typedef std::vector<HANDLE> Handles;
			typedef std::vector<ServNT::OverlappedResult::Ptr> OverlappedResults;

			void start() volatile;
			void stop() volatile;
			void fillHandleArray(Handles & handles) volatile;
			ServNT::OverlappedResult::Ptr removeFromHandleArray(size_t index) volatile;
			
			DWORD waitForCompletion(LPVOID unused) volatile;

			volatile DevIO::kit::Thread	m_waitForCompletionThread;
			volatile DevIOMutex			m_overlappedResultsMutex;
			volatile DevIOEvent			m_wakeUpEvent;
			OverlappedResults			m_overlappedResults;

			volatile bool m_stopping;
	};

	/// @brief Cette classe permet de démarrer et d'arrêter le thread d'un OverlappedManager.
	class OverlappedManagerStarter
	{
		public:
			OverlappedManagerStarter(volatile OverlappedManager & overlappedManager);
			~OverlappedManagerStarter();

		private:
			volatile OverlappedManager & m_overlappedManager;
	};

} }

#endif // OverlappedManager_h
