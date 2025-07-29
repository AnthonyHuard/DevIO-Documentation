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

#ifndef DevIOIEPeraxActionQuit_h
#define DevIOIEPeraxActionQuit_h

#include "DevIOIEPeraxAction.h"
#include "DevIOKitAutoRequest.h"

#include <memory>

//-----------------------------------------------------------------------------
/// @brief Représente une action d'arret de l'interface équipement
class DevIOIEPeraxActionQuit : public DevIOIEPeraxAction
{
	public:
		DevIOIEPeraxActionQuit();
		virtual BOOL active();
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
		std::string traceName() const;
		BOOL m_active;
		
		typedef std::auto_ptr<DevIOIEPeraxAction> PAction;
		PAction m_disconnectAction;
};

#endif // DevIOIEPeraxActionQuit_h
