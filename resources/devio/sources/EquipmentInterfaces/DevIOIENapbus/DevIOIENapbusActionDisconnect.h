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

#ifndef DevIOIENapbusActionDisconnect_h
#define DevIOIENapbusActionDisconnect_h

#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusAction.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de déconnexion
class DevIOIENapbusActionDisconnect : public DevIOIENapbusAction
{
	public:
		DevIOIENapbusActionDisconnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
			);
		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start(DevIOIENapbusEquipment & equipment);
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
		USHORT m_usEquipmentIndex;
		BOOL m_active;

		enum CodC { Disconnected = 0 };

		enum
		{
			m_modbusFctLogicalDisconnection = 0x45
		};
};

#endif // DevIOIENapbusActionDisconnect_h
