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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTActionConnect.h"
#include "DevIOIEVTEquipments.h"

namespace DevIO { namespace IEVT {

//-----------------------------------------------------------------------------
// DevIOIEVTActionConnect class
//-----------------------------------------------------------------------------
DevIOIEVTActionConnect::DevIOIEVTActionConnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
	USHORT usEquipmentIndex
	)
	: m_connectRequest( connectRequest )
	, m_usEquipmentIndex( usEquipmentIndex )
	, m_active( FALSE )
{
}

BOOL DevIOIEVTActionConnect::active()
{
	return m_active;	
}

VOID DevIOIEVTActionConnect::start (DevIOIEVTEquipment & equipment )
{
	// Check if the connection is already connected	
	if( equipment.connected() && !equipment.incomingConnection() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment already connected" );
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		m_active = FALSE;
		return;
	}
	
	if( equipment.stopping() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment interface stopping, connection refused" );
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		m_active = FALSE;
		return;
	}

	equipment.setTimeout( m_connectRequest->sEquipment[m_usEquipmentIndex].ulTimeOut );

	// If equipment has an inbound connection pending
	if( equipment.incomingConnection() && equipment.connected() )
	{
		// Tell that the equipment is connected
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		equipment.connected( TRUE );
		m_active = FALSE;
		return;
	}

	// Indiquer que l'équipement est connecté
	m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	equipment.connected( TRUE );	
	m_active = FALSE;

}

VOID DevIOIEVTActionConnect::processEvent( DevIOIEVTEquipment & equipment )
{	
	// Rien, pas d'action vers l'équipement
}

}}