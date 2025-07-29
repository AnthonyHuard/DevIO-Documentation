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

#include "DevIOIENapbusEquipments.h"
#include "DevIOIENapbusActionQuit.h"
#include "DevIOIENapbusActionDisconnect.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionQuit
//-----------------------------------------------------------------------------
DevIOIENapbusActionQuit::DevIOIENapbusActionQuit()
	: m_active(FALSE)
{
}

BOOL DevIOIENapbusActionQuit::active()
{
	return m_active;
}

VOID DevIOIENapbusActionQuit::clean()
{
}

VOID DevIOIENapbusActionQuit::start(DevIOIENapbusEquipment & equipment)
{
	if ( !equipment.connected() )
	{
		// Si l'équipement est déja déconnecté, on peut quitter tout de suite
		return;
	}

	// On doit déconnecter l'équipement avant de quitter
	// Démarrer l'action de déconnection
	m_disconnectAction = PAction( new DevIOIENapbusActionDisconnect(0) );
	m_disconnectAction->start(equipment);
	m_active = m_disconnectAction->active();
}

VOID DevIOIENapbusActionQuit::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de déconnection
	m_disconnectAction->processEvent(equipment, pModbusEvent);
	m_active = m_disconnectAction->active();
}
