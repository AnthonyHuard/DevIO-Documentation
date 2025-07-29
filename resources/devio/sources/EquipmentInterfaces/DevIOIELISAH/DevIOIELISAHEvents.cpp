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
   #pragma warning( disable : 4786 4275 )
#endif

//DLLGEN
#include "stdafx.h"
#include <winsock.h>
#include "APIGEN.h"

#include "DevIOIELISAHEvents.h"
#include "DevIOIELISAHActionQuit.h"
#include "DevIOIELISAHActionConnect.h"
#include "DevIOIELISAHActionDisconnect.h"
#include "DevIOIELISAHActionHistorical.h"

#include "DevIOIELISAH.h"
#include "DevIOIELISAHInterface.h"

//-----------------------------------------------------------------------------
// class DevIOIELISAHEvent
//-----------------------------------------------------------------------------
DevIOIELISAHEvent::DevIOIELISAHEvent()
{
}

DevIOIELISAHEvent::~DevIOIELISAHEvent()
{
}

//-----------------------------------------------------------------------------
// class DevIOIELISAHEventQuit
//-----------------------------------------------------------------------------
DevIOIELISAHEventQuit::DevIOIELISAHEventQuit()
{
}

VOID DevIOIELISAHEventQuit::process( DevIOIELISAHEquipments & equipments )
{
	// Pour chaque équipement connecté
	DevIOIELISAHEquipments::EquipmentIterator equipmentIt = equipments.begin();
	while( equipmentIt != equipments.end() )
	{
		// Commencer une action d'arret de l'interface équipement
		equipmentIt->second->startAction( new DevIOIELISAHActionQuit() );

		if( equipmentIt->second->mustBeDeleted() )
		{
			// Retirer l'équipement de la liste et passer au suivant
			equipmentIt = equipments.erase( equipmentIt );
		}
		else
		{
			// Passer à l'équipement suivant
			++equipmentIt;
		}
	}

	// Positionner l'indicateur de demande d'arret du thread eventProcessing
	equipments.quit();
}


//-----------------------------------------------------------------------------
// class DevIOIELISAHEventConnectDisconnect
//-----------------------------------------------------------------------------
DevIOIELISAHEventConnectDisconnect::DevIOIELISAHEventConnectDisconnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
	)
	: m_connectRequest( connectRequest )
{
}

VOID DevIOIELISAHEventConnectDisconnect::clean()
{
	for( USHORT usEquipmentIndex = 0; usEquipmentIndex < m_connectRequest->usNumberOfEquipment; usEquipmentIndex++ )
	{
		m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	}
}

VOID DevIOIELISAHEventConnectDisconnect::process( DevIOIELISAHEquipments & equipments )
{
	for( USHORT usEquipmentIndex = 0; usEquipmentIndex < m_connectRequest->usNumberOfEquipment; usEquipmentIndex++ )
	{
		switch( m_connectRequest->sIoCtrl.usClass )
		{			
		case DEVIO_CNX:
			{
				switch( m_connectRequest->sIoCtrl.usFunction )
				{
					case DEVIO_CNX:
					{
						// Obtenir l'équipement
						DevIOIELISAHEquipments::EquipmentIterator equipmentIt = equipments.get(
							m_connectRequest->sEquipment[usEquipmentIndex].aucAddress,
							m_connectRequest->sEquipment[usEquipmentIndex].aucParameters,
							m_connectRequest->sEquipment[usEquipmentIndex].aucEquipmentCallAddress );
												
						// Start a connection
						equipmentIt->second->startAction( new DevIOIELISAHActionConnect( m_connectRequest, usEquipmentIndex ));			

						// Retirer l'équipement de la liste
						if( equipmentIt->second->mustBeDeleted() )
							equipments.erase( equipmentIt );

						break;
					}

					default:
					{
						DevIOScreenMsg( DEVIO_SCR_RED, "\n unsupported request" );
						m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
						break;
					}
				}

			break;
			}
		case DEVIO_DISCNX:
			{
				// Trouver l'équipement
				DevIOIELISAHEquipments::EquipmentIterator equipmentIt = equipments.find(
					m_connectRequest->sEquipment[usEquipmentIndex].aucAddress,
					m_connectRequest->sEquipment[usEquipmentIndex].aucParameters,
					m_connectRequest->sEquipment[usEquipmentIndex].aucEquipmentCallAddress );

				if( equipmentIt == equipments.end() )
				{
					DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment already disconnected" );
					m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				}
				else
				{
					//suppression de ttes les actions
					equipmentIt->second->destroyActions( true, DEVIO_EQUIPMENT_DISCONNECTION );

					// Commencer une action de déconnexion
					equipmentIt->second->startAction( new DevIOIELISAHActionDisconnect( m_connectRequest, usEquipmentIndex ));

					// Retirer l'équipement de la liste
					if( equipmentIt->second->mustBeDeleted() )
						equipments.erase( equipmentIt );

				}
				break;
			}
		default:
			{
				DevIOScreenMsg( DEVIO_SCR_RED, "\n unsupported request" );
				m_connectRequest->sEquipment[usEquipmentIndex].sStatus.usEquipment = DEVIO_NOT_SUPPORTED;
				break;
			}
		}
	}
}

//-----------------------------------------------------------------------------
// class DevIOIELISAHEventDataAccess
//-----------------------------------------------------------------------------
VOID DevIOIELISAHEventDataAccess::process( DevIOIELISAHEquipments & equipments)
{
	// Trouver l'équipement
	DevIOIELISAHEquipments::EquipmentIterator equipmentIt = findEquipment( equipments );

	if( equipmentIt == equipments.end() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment not connected" );
		clean();
		return;
	}

	// Start a data access
	startAction( *equipmentIt->second );

	// 	Remove the equipment list
	if ( equipmentIt->second->mustBeDeleted() ) equipments.erase( equipmentIt );
}

//-----------------------------------------------------------------------------
// class DevIOIELISAHEventHistorical
//-----------------------------------------------------------------------------
DevIOIELISAHEventHistorical::DevIOIELISAHEventHistorical(
	DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest
	)
	: m_historicalRequest( historicalRequest )
{
}

VOID DevIOIELISAHEventHistorical::clean()
{
	m_historicalRequest->usState = DEVIO_EQUIPMENT_DISCONNECTION;
	DevIOGetTime( &m_historicalRequest->sTime );
}

DevIOIELISAHEquipments::EquipmentIterator DevIOIELISAHEventHistorical::findEquipment(
	DevIOIELISAHEquipments & equipments )
{
	return equipments.find(
		m_historicalRequest->aucEquipmentAddress,
		m_historicalRequest->aucEquipmentParameters,
		m_historicalRequest->aucEquipmentCallAddress );
}

VOID DevIOIELISAHEventHistorical::startAction( DevIOIELISAHEquipment & equipment )
{
	// Commencer une action de lecture d'historique
	equipment.startAction( new DevIOIELISAHActionHistorical( m_historicalRequest ));
}

//-----------------------------------------------------------------------------
// class DevIOIELISAHEventHwnd
//-----------------------------------------------------------------------------
DevIOIELISAHEventHwnd::DevIOIELISAHEventHwnd(
	HWND hwnd,UINT message,WPARAM wParam,LPARAM lParam
	):m_hwnd(hwnd),m_message(message),m_wParam(wParam),m_lParam(lParam)
{
}

VOID DevIOIELISAHEventHwnd::process( DevIOIELISAHEquipments & equipments)
{
	// Trouver l'équipement
	DevIOIELISAHEquipments::EquipmentIterator eqIt = equipments.begin();
	while( eqIt != equipments.end() )
	{
		if( eqIt->second->getHwnd() == m_hwnd )
		{ 
			eqIt->second->processEvent( *this );
			break;
		}
		else
		{
			// Passer à l'équipement suivant
			++eqIt;
		}
	}

	// 	Remove the equipment list
	if ( eqIt->second->mustBeDeleted() ) 
		equipments.erase( eqIt );
}
