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

#ifndef DevIOIEPeraxActionIncomingCall_h
#define DevIOIEPeraxActionIncomingCall_h

#include "DevIOIEPeraxIdentification.h"
#include "DevIOKitAutoRequest.h"

#include <set>
#include <string>

//-----------------------------------------------------------------------------
/// @brief Représente une action d'appel entrant
class DevIOIEPeraxActionIncomingCall : public DevIOIEPeraxIdentification
{
	public:
		DevIOIEPeraxActionIncomingCall();
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
		std::string traceName() const;
};

#endif // DevIOIEPeraxActionIncomingCall_h
