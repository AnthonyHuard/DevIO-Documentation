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

#ifndef DevIOIENapbusActionReadData_h
#define DevIOIENapbusActionReadData_h

#include "DevIOIENapbusActionReadWriteData.h"
#include "DevIOIENapbusPduValue.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture de données
class DevIOIENapbusActionReadData : virtual public DevIOIENapbusActionReadWriteData
{
	public:
		DevIOIENapbusActionReadData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		virtual VOID start(DevIOIENapbusEquipment & equipment);
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		static USHORT maxFrameSize(const DevIOIENapbusEquipment & equipment);
		static USHORT maxFrameSizeMargin(const DevIOIENapbusEquipment & equipment);
		static USHORT requestFrameFixedPartSize(const DevIOIENapbusEquipment & equipment);
		static USHORT requestFrameBlocPartSize(const DevIOIENapbusEquipment & equipment);
		static USHORT answerFrameFixedPartSize(const DevIOIENapbusEquipment & equipment);
		static USHORT answerFrameBlocPartSize(const DevIOIENapbusEquipment & equipment,
			DevIOIENapbusPduValue::PhysicalDataType physicalDataType,
			USHORT arraySizeMax = 0);

	private:
		USHORT decodeDataPdu(
			DevIOIENapbusEquipment & equipment,
			USHORT usDataIndex,
			BYTE * pduFirst,
			BYTE * pduLast
			);

		virtual USHORT napbusFrameSize(const DevIOIENapbusEquipment & equipment) const;

		enum
		{
			m_modbusFctReadTableStd				= 0x41,
			m_modbusFctReadTableExt				= 0x08,
			m_napbusOptionNbBytes				= 4,
			m_napbusReqStdAllDataLengthOffset	= 3,
			m_napbusReqStdHeaderSize			= 4
		};
};

#endif // DevIOIENapbusActionReadData_h
