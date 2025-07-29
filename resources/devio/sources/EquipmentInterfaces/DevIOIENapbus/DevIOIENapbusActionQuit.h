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

#ifndef DevIOIENapbusActionQuit_h
#define DevIOIENapbusActionQuit_h

#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusAction.h"

#include <memory>

//-----------------------------------------------------------------------------
/// @brief Représente une action d'arret de l'interface équipement
class DevIOIENapbusActionQuit : public DevIOIENapbusAction
{
	public:
		DevIOIENapbusActionQuit();
		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start(DevIOIENapbusEquipment & equipment);
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

	private:
		BOOL m_active;
		
		typedef std::auto_ptr<DevIOIENapbusAction> PAction;
		PAction m_disconnectAction;
};

#endif // DevIOIENapbusActionQuit_h
