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
   #pragma warning( disable : 4786 4275 4251)
#endif

//DLLGEN
#include "stdafx.h"
#include <winsock.h>
#include "APIGEN.h"

#include "DevIOIELISAHEvents.h"
#include "DevIOIELISAHAction.h"
#include "DevIOCreateThread.h"
#include "DevIOIELISAHEquipments.h"
#include "DevIOIELISAHInterface.h"

#include <time.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>


//-----------------------------------------------------------------------------
// class DevIOIELISAHEquipments
//-----------------------------------------------------------------------------

DevIOIELISAHEquipments::DevIOIELISAHEquipments()
	: m_stopping( FALSE ), m_incomingCallCounter( 0 )
{
}

DevIOIELISAHEquipments::~DevIOIELISAHEquipments()
{
}

volatile DevIOMutex & DevIOIELISAHEquipments::mutex() volatile
{
	return m_eventQueueMutex;
}

DevIOIELISAHEquipments::EquipmentIterator DevIOIELISAHEquipments::erase(EquipmentIterator equipmentIterator)
{
	return m_equipments.erase(equipmentIterator);
}

VOID DevIOIELISAHEquipments::startEventProcessing() volatile
{
	DevIOIELISAHEquipmentsLocked selfLocked( this );
	m_eventProcessingThread = DevIOCreateThread( 0, 0, eventProcessing, selfLocked.get(), 0, 0 );
}

VOID DevIOIELISAHEquipments::stopEventProcessing() volatile
{
	// Envoyer l'évenement d'arret
	pushEvent( new DevIOIELISAHEventQuit() );

	// Attendre la fin du traitement
	WaitForSingleObject( m_eventProcessingThread, INFINITE );

	CloseHandle( m_eventProcessingThread );

	// Vider la queue des évenements non traités
	DevIOIELISAHEquipmentsLocked selfLocked( this );
	while( !selfLocked->m_eventQueue.empty() )
	{
		DevIOIELISAHEvent * pEvent = selfLocked->m_eventQueue.front();
		selfLocked->m_eventQueue.pop();
		pEvent->clean();
		delete pEvent;
	}
}

VOID DevIOIELISAHEquipments::pushConnectDisconnectEvent( DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest ) volatile
{ // Step 4
	if( connectRequest->usNumberOfEquipment == 0 ) // Not in this condition
	{
		connectRequest->sHeader.sStatus.usEquipmentInterface = DEVIO_BAD_CONFIG;
		DevIOScreenMsg( DEVIO_SCR_RED, "\n No equipment to connect or disconnect" );
		return;
	}

	pushEvent( new DevIOIELISAHEventConnectDisconnect( connectRequest )); // Step 5
}

VOID DevIOIELISAHEquipments::pushHistoricalEvent( DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest ) volatile
{
	pushEvent( new DevIOIELISAHEventHistorical( historicalRequest ));
}

VOID DevIOIELISAHEquipments::pushHwndEvent(HWND hwnd,UINT message,WPARAM wParam,LPARAM lParam) volatile
{
	pushEvent( new DevIOIELISAHEventHwnd(hwnd,message,wParam,lParam) );
}

VOID DevIOIELISAHEquipments::pushEvent( DevIOIELISAHEvent * pEvent ) volatile // Step 6
{
	DevIOIELISAHEquipmentsLocked selfLocked( this ); // Step 7 ...... Object DevIOScopedLockPtr

	// Empiler l'évenement
	selfLocked->m_eventQueue.push( pEvent );   // m_eventQueue member of class DevIOIEPeraxEquipment

	// Signaler l'évenement
	m_eventQueueSemaphore.signal(); // Step 9
}

DevIOIELISAHEvent * DevIOIELISAHEquipments::pullEvent() volatile
{
	// Attendre qu'un evenement soit signalé
	m_eventQueueSemaphore.wait();

	DevIOIELISAHEquipmentsLocked selfLocked(this);

	// Dépiler l'évenement
	DevIOIELISAHEvent * pEvent = selfLocked->m_eventQueue.front();
	selfLocked->m_eventQueue.pop();

	return pEvent;
}

VOID DevIOIELISAHEquipments::quit()
{
	m_stopping = TRUE;
}

DevIOIELISAHEquipments::EquipmentIterator DevIOIELISAHEquipments::find(
	PUCHAR pszEquipmentAddress,
	PUCHAR pszEquipmentParameters,
	PUCHAR pszEquipmentCallAddress )
{
	return m_equipments.find( DevIOIELISAHEquipmentId( pszEquipmentAddress, pszEquipmentParameters, pszEquipmentCallAddress ));
}

DevIOIELISAHEquipments::EquipmentIterator DevIOIELISAHEquipments::get(
	PUCHAR pszEquipmentAddress,
	PUCHAR pszEquipmentParameters,
	PUCHAR pszEquipmentCallAddress
	)
{
	typedef std::pair<EquipmentMap::iterator, bool> InsertResult;

	DevIOIELISAHEquipmentId id(pszEquipmentAddress, pszEquipmentParameters, pszEquipmentCallAddress);

	InsertResult result = m_equipments.insert( EquipmentMap::value_type( id, DevIOIELISAHEquipment::Ptr() ) );
		
	if ( result.second )
	{
		// l'Equipment n'existe pas, on l'ajoute
		result.first->second.reset( new DevIOIELISAHEquipment(id) );
	}

	return result.first;
}

DevIOIELISAHEquipments::EquipmentIterator DevIOIELISAHEquipments::begin()
{
	return m_equipments.begin();
}

DevIOIELISAHEquipments::EquipmentIterator DevIOIELISAHEquipments::end()
{
	return m_equipments.end();
}

DWORD WINAPI DevIOIELISAHEquipments::eventProcessing( LPVOID lpParameter )
{
	DevIOIELISAHEquipments & equipments = *reinterpret_cast<DevIOIELISAHEquipments *>(lpParameter);

	do
	{
		// Dépiler l'évenement
		DevIOIELISAHEvent * pEvent = equipments.pullEvent();

		// Traiter l'évenement
		pEvent->process( equipments );

		delete pEvent;
	}
	while ( !equipments.m_stopping || !equipments.m_equipments.empty() );

	return 0;
}
