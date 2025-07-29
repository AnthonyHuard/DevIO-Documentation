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

#ifndef DevIOIEModbusActionWriteData_h
#define DevIOIEModbusActionWriteData_h

#include "DevIOIEModbusActionReadWriteData.h"
//#include "DevIOIEModbusPduValue.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action d'écriture de données
class DevIOIEModbusActionWriteData : public DevIOIEModbusActionReadWriteData
{
	public:
		virtual std::string getName() const { return "DevIOIEModbusActionWriteData"; }
		DevIOIEModbusActionWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		virtual VOID start(DevIOIEModbusEquipment & equipment);
		virtual VOID processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

	private:
		bool encodeDataPdu(
			const DevIOIEModbusEquipment & equipment,
			USHORT usDataIndex,
			DEVIOIEDLLSENDRECEIVE & sSend,
			UCHAR functionCode,
			USHORT startingAddress,
			USHORT quantity
			);

		enum
		{
			m_modbusFctWriteTable	= 0x42,
			m_modbusReqHeaderSize	= 4
		};
};

#endif // DevIOIEModbusActionWriteData_h
