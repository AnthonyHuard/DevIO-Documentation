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

#ifndef DevIOIEModbusActionQuit_h
#define DevIOIEModbusActionQuit_h

#include "DevIOIEModbusAction.h"
#include "DevIOKitAutoRequest.h"

#include <memory>

//-----------------------------------------------------------------------------
/// @brief Représente une action d'arret de l'interface équipement
class DevIOIEModbusActionQuit : public DevIOIEModbusAction
{
	public:
		DevIOIEModbusActionQuit();
		virtual BOOL active();
		virtual std::string getName() const { return "DevIOIEModbusActionQuit"; }
		virtual VOID start(DevIOIEModbusEquipment & equipment);
		virtual VOID processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
		BOOL m_active;
		
		typedef std::auto_ptr<DevIOIEModbusAction> PAction;
		PAction m_disconnectAction;
};

#endif // DevIOIEModbusActionQuit_h
