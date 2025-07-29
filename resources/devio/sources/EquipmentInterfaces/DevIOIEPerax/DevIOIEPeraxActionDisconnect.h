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

#ifndef DevIOIEPeraxActionDisconnect_h
#define DevIOIEPeraxActionDisconnect_h

#include "DevIOIEPeraxAction.h"
#include "DevIOKitAutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de déconnexion
class DevIOIEPeraxActionDisconnect : public DevIOIEPeraxAction
{
	public:
		DevIOIEPeraxActionDisconnect(
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest,
			USHORT usEquipmentIndex
			);
		virtual BOOL active();
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
		std::string traceName() const;
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
		USHORT m_usEquipmentIndex;
		BOOL m_active;
		bool m_updatingTime;

		USHORT sendTerminationRequest(DevIOIEPeraxEquipment & equipment);

		enum CodC { Disconnected = 0 };
};

#endif // DevIOIEPeraxActionDisconnect_h
