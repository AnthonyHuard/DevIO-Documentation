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

#ifndef DevIOIEPeraxActionConnect_h
#define DevIOIEPeraxActionConnect_h

#include "DevIOKitAutoRequest.h"
#include "DevIOIEPeraxIdentification.h"


//-----------------------------------------------------------------------------
/// @brief Représente une action de connexion
class DevIOIEPeraxActionConnect : public DevIOIEPeraxIdentification
{
	public:
		DevIOIEPeraxActionConnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
			USHORT usEquipmentIndex
			);
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
		VOID processConnectionPendingReply(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);
		VOID processConnectedReply(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);
		std::string traceName() const;

		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
		USHORT m_usEquipmentIndex;
		BOOL m_modbusLayerConnected;
		CodC m_codC;
		std::string m_cryptoKey;
		bool m_scadaCall;
};

#endif // DevIOIEPeraxActionConnect_h
