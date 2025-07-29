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

#ifndef DevIOIENapbusActionConnect_h
#define DevIOIENapbusActionConnect_h

#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusAction.h"

class DevIOIENapbusEquipments;

//-----------------------------------------------------------------------------
/// @brief Représente une action de connexion
class DevIOIENapbusActionConnect : public DevIOIENapbusAction
{
	public:
		DevIOIENapbusActionConnect(
			const DevIOIENapbusEquipments & equipments,
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest
			);
		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start(DevIOIENapbusEquipment & equipment);
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

	private:
		VOID processConnectionPendingReply(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);
		VOID processConnectedReply(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);
		BOOL sendFirstStageFrame(DevIOIENapbusEquipment & equipment);
		BOOL sendSecondStageFrame(DevIOIENapbusEquipment & equipment);
		VOID cryptUserAndPassword(DevIOIENapbusSendReceive & sSend);

		const DevIOIENapbusEquipments & m_equipments;
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
		BOOL m_active;
		BOOL m_modbusLayerConnected;
		CodC m_codC;
		std::string m_cryptoKey;

		enum
		{
			m_napbusPeNameSize = 16
		};
};

#endif // DevIOIENapbusActionConnect_h
