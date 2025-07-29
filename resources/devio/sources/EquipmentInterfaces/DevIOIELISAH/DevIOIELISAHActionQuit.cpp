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

#include "DevIOIELISAHActionQuit.h"
#include "DevIOIELISAHActionDisconnect.h"
#include "DevIOIELISAHEquipments.h"

/////
#include "DevIOIELISAHInterface.h"

//-----------------------------------------------------------------------------
// class DevIOIEPeraxActionQuit
//-----------------------------------------------------------------------------
DevIOIELISAHActionQuit::DevIOIELISAHActionQuit()
	: m_active(FALSE)
{
}

BOOL DevIOIELISAHActionQuit::active()
{
	return m_active;
}

VOID DevIOIELISAHActionQuit::start( DevIOIELISAHEquipment & equipment )
{
	// Refuser les nouvelles demandes de connection
	equipment.quit();

	if ( !equipment.connected() )
	{
		// Si l'équipement est déja déconnecté, on peut quitter tout de suite
		return;
	}

	// On doit déconnecter l'équipement avant de quitter
	// Démarrer l'action de déconnection
	m_disconnectAction = PAction( new DevIOIELISAHActionDisconnect( 0, 0 ));
	m_disconnectAction->start( equipment );
}

VOID DevIOIELISAHActionQuit::processEvent( DevIOIELISAHEquipment & equipment )
{
	// Poursuivre l'action de déconnection
	m_disconnectAction->processEvent( equipment );
	m_active = m_disconnectAction->active();
}

VOID DevIOIELISAHActionQuit::clean( DevIOIELISAHEquipment & equipment, USHORT )
{
}