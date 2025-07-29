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

#ifndef DevIOIEPeraxActionWriteData_h
#define DevIOIEPeraxActionWriteData_h

#include "DevIOIEPeraxActionReadWriteData.h"
//#include "DevIOIEPeraxDeviceInfo.h"
#include "DevIOIEPeraxActionConnect.h"
#include "DevIOKitAutoRequest.h"

//#include "DevIOIEPeraxPduValue.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action d'écriture de données
class DevIOIEPeraxActionWriteData : public DevIOIEPeraxActionReadWriteData
{
	public:
		DevIOIEPeraxActionWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		virtual VOID start(DevIOIEPeraxEquipment & equipment);
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);
		DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

	private:
		std::string traceName() const;
		USHORT encodeDataPdu(
			const DevIOIEPeraxEquipment & equipment,
			USHORT usDataIndex,
			DEVIOIEDLLSENDRECEIVE & sSend
			);

		enum
		{
			m_modbusFctWriteTable	= 0x42,
			m_modbusReqHeaderSize	= 4
		};
};

#endif // DevIOIEPeraxActionWriteData_h
