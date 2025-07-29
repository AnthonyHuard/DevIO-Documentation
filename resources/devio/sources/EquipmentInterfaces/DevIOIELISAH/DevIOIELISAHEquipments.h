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

#ifndef DevIOIELISAHEquipments_h
#define DevIOIELISAHEquipments_h

#define GLISSANT	1
#define	COLLECTE	2

//#include <windows.h>	      

extern "C"
{
#include "DevIOKit.h"
}

#include "DevIOKitThreads.h"
#include "DevIOKitAutoRequest.h"
#include "DevIoKitMemory.h"
#include "DevIOIELISAHEquipment.h"

#include <set>
#include <map>
#include <queue>
#include <stdlib.h>

class DevIOIELISAHEvent;


//-----------------------------------------------------------------------------


/// @brief Représente la liste des équipements connectés.
/// Gère la queue des évenements à destination des équipements.
class DevIOIELISAHEquipments
{
	private:
		typedef std::map<DevIOIELISAHEquipmentId, DevIOIELISAHEquipment::Ptr> EquipmentMap;

	public:	
		typedef EquipmentMap::iterator EquipmentIterator;

		DevIOIELISAHEquipments();
		~DevIOIELISAHEquipments();

		// *** 
		// *** Fonctions volatiles (protégées) appelables depuis tous les threads ***
		// *** 

		/// @brief Usage réservé à DevIOScopedLockPtr
		volatile DevIOMutex & mutex() volatile;

		/// Démarrer le thread eventProcessing
		VOID startEventProcessing() volatile;

		/// Arrête et attend la fin du thread eventProcessing
		VOID stopEventProcessing() volatile;

		// Empiler un évenement de connection/déconnection
		VOID pushConnectDisconnectEvent( DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest ) volatile;

		// Empiler un évenement de lecture d'historique
		VOID pushHistoricalEvent( DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest ) volatile;

		// Empiler un évenement de retour msg hwnd dll gen	
		VOID pushHwndEvent(HWND hwnd,UINT message,WPARAM wParam,LPARAM lParam) volatile;

		// *** 
		// *** Fonctions non volatiles (non protégées) appelables depuis le thread eventProcessing ***
		// *** 

		/// Positionne l'indicateur de demande d'arret du thread eventProcessing
		VOID quit();

		/// Retourne un itérateur sur l'équipement connecté dont l'adresse
		/// complète est passée en paramètres.
		EquipmentIterator find(
			PUCHAR pszEquipmentAddress,
			PUCHAR pszEquipmentParameters,
			PUCHAR pszEquipmentCallAddress );
		
		/// Retourne un itérateur sur l'équipement connecté dont l'adresse
		/// complète est passée en paramètres.
		/// Si l'équipement n'existe pas, il est créé.
		EquipmentIterator get(	PUCHAR pszEquipmentAddress,
								PUCHAR pszEquipmentParameters,
								PUCHAR pszEquipmentCallAddress );


		/// Supprime l'équipement référencé par equipmentIterator
		EquipmentIterator erase( EquipmentIterator equipmentIterator );

		/// Retourne un itérateur sur le debut de la liste des équipements
		EquipmentIterator begin();

		/// Retourne un itérateur sur la fin de la liste des équipements
		EquipmentIterator end();


	private:
		VOID pushEvent( DevIOIELISAHEvent * pEvent ) volatile;
		DevIOIELISAHEvent * pullEvent() volatile;
		static DWORD WINAPI eventProcessing(LPVOID lpParameter);

		typedef std::queue<DevIOIELISAHEvent *> EventQueue;

		EquipmentMap					m_equipments;

		volatile HANDLE					m_eventProcessingThread;
		volatile DevIOMutex				m_eventQueueMutex;
		volatile DevIOSemaphore			m_eventQueueSemaphore;
		EventQueue						m_eventQueue;	
		BOOL m_stopping; ///< Indicateur de demande d'arret du thread eventProcessing
		int m_incomingCallCounter;
};


typedef DevIOScopedLockPtr<DevIOIELISAHEquipments> DevIOIELISAHEquipmentsLocked; // Step 8

#endif // DevIOIELISAHEquipments_h
