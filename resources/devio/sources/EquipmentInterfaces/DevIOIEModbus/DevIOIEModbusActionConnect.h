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

#ifndef DevIOIEModbusActionConnect_h
#define DevIOIEModbusActionConnect_h

#include "DevIOIEModbusAction.h"
#include "DevIOKitAutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de connexion
class DevIOIEModbusActionConnect : public DevIOIEModbusAction
{
	public:
		DevIOIEModbusActionConnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
			USHORT usEquipmentIndex
			);
		virtual BOOL active();
		virtual std::string getName() const { return "DevIOIEModbusActionConnect"; }
		virtual VOID start(DevIOIEModbusEquipment & equipment);
		virtual VOID processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
		USHORT m_usEquipmentIndex;
		BOOL m_active;
		BOOL m_modbusLayerConnected;
		std::string m_cryptoKey;
};

#endif // DevIOIEModbusActionConnect_h
