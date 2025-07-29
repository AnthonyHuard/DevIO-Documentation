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

#include "DevIOIELISAHActionDisconnect.h"
#include "DevIOIELISAHEquipments.h"
#include "DevIOIELISAHInterface.h"


//-----------------------------------------------------------------------------
// DevIOIELISAHActionDisconnect class
//-----------------------------------------------------------------------------
DevIOIELISAHActionDisconnect::DevIOIELISAHActionDisconnect(
	DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
	USHORT usEquipmentIndex
	)
	: m_connectRequest( connectRequest )
	, m_usEquipmentIndex( usEquipmentIndex )
	, m_active( FALSE )
{
}

BOOL DevIOIELISAHActionDisconnect::active()
{
	return m_active;
}

VOID DevIOIELISAHActionDisconnect::start( DevIOIELISAHEquipment & equipment )
{
	// Verify that disconnect conditions are fullfilled
	if( !equipment.connected() )
	{
		DevIOScreenMsg( DEVIO_SCR_RED, "\n Equipment already disconnected" );
		if( m_connectRequest.valid() )
			m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return;
	}

	// Tell the equipment is disconnected
	if( m_connectRequest.valid() )	
		m_connectRequest->sEquipment[m_usEquipmentIndex].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

	if( equipment.getTimerAlloc() )
		DevIOTimerDesalloc( equipment.getTimerId() );

	//on sort du waitmessage
	PostMessage(equipment.getHwnd(),WM_QUIT,0,0);
	//fin du thread
	equipment.waitThread();
	//sup de la fenêtre
	DestroyWindow(equipment.getHwnd());

	equipment.connected( FALSE );
	m_active = FALSE;
}

VOID DevIOIELISAHActionDisconnect::processEvent(DevIOIELISAHEquipment & equipment )
{   
	// Rien, pas d'action vers l'équipement
}

VOID DevIOIELISAHActionDisconnect::clean( DevIOIELISAHEquipment & equipment, USHORT state)
{
}