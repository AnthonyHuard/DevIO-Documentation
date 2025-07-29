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

#include "DevIOIEModbusActionQuit.h"
#include "DevIOIEModbusActionDisconnect.h"
#include "DevIOIEModbusEquipments.h"

//-----------------------------------------------------------------------------
// class DevIOIEModbusActionQuit
//-----------------------------------------------------------------------------
DevIOIEModbusActionQuit::DevIOIEModbusActionQuit()
	: m_active(FALSE)
{
}

BOOL DevIOIEModbusActionQuit::active()
{
	return m_active;
}

VOID DevIOIEModbusActionQuit::start(DevIOIEModbusEquipment & equipment)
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
	m_disconnectAction = PAction( new DevIOIEModbusActionDisconnect(0, 0) );
	m_disconnectAction->start(equipment);
	m_active = m_disconnectAction->active();
}

VOID DevIOIEModbusActionQuit::processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent)
{
	// Poursuivre l'action de déconnection
	m_disconnectAction->processEvent(equipment, pModbusEvent);
	m_active = m_disconnectAction->active();
}
