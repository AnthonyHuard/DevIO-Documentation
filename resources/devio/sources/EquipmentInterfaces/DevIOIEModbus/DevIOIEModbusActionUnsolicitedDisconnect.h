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

#ifndef DevIOIEModbusActionUnsolicitedDisconnect_h
#define DevIOIEModbusActionUnsolicitedDisconnect_h

#include "DevIOIEModbusAction.h"
#include "DevIOKitAutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de déconnexion
class DevIOIEModbusActionUnsolicitedDisconnect : public DevIOIEModbusAction
{
	public:
		DevIOIEModbusActionUnsolicitedDisconnect();
		virtual BOOL active();
		virtual std::string getName() const { return "DevIOIEModbusActionUnsolicitedDisconnect"; }
		virtual VOID start(DevIOIEModbusEquipment & equipment);
		virtual VOID processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
};

#endif // DevIOIEModbusActionUnsolicitedDisconnect_h
