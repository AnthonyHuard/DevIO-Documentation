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

#ifndef DevIOIENapbusActionWriteData_h
#define DevIOIENapbusActionWriteData_h

#include "DevIOIENapbusActionReadWriteData.h"
#include "DevIOIENapbusPduValue.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action d'écriture de données
class DevIOIENapbusActionWriteData : virtual public DevIOIENapbusActionReadWriteData
{
	public:
		DevIOIENapbusActionWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		virtual VOID start(DevIOIENapbusEquipment & equipment);
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		static USHORT maxFrameSize();
		static USHORT maxFrameSizeMargin(const DevIOIENapbusEquipment & equipment);
		static USHORT requestFrameFixedPartSize(const DevIOIENapbusEquipment & equipment);
		static USHORT requestFrameBlocPartSize(const DevIOIENapbusEquipment & equipment,
			DevIOIENapbusPduValue::PhysicalDataType physicalDataType,
			USHORT arraySizeMax = 0);

	private:
		USHORT encodeDataPdu(
			const DevIOIENapbusEquipment & equipment,
			USHORT usDataIndex,
			DevIOIENapbusSendReceive & sSend
			);

		virtual USHORT napbusFrameSize(const DevIOIENapbusEquipment & equipment) const;

		enum
		{
			m_modbusFctWriteTable	= 0x42,
			m_napbusReqHeaderSize	= 4
		};
};

#endif // DevIOIENapbusActionWriteData_h
