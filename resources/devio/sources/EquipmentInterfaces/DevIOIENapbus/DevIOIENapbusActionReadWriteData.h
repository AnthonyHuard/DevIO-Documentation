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

#ifndef DevIOIENapbusActionReadWriteData_h
#define DevIOIENapbusActionReadWriteData_h

#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusAction.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture ou d'écriture de données
class DevIOIENapbusActionReadWriteData : public DevIOIENapbusAction
{
	public:
		virtual BOOL active();
		virtual VOID clean();

	protected:
		DevIOIENapbusActionReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);

		BOOL setReqTableNumber(
			const DevIOIENapbusEquipment & equipment,
			DevIOIENapbusSendReceive & sSend
			);
		
		BOOL setReqDataAddress(
			const DevIOIENapbusEquipment & equipment,
			USHORT usDataIndex,
			DevIOIENapbusSendReceive & sSend,
			BOOL extendedFrame = FALSE
			);
		
		VOID setAllDataState(USHORT usState);

		virtual USHORT napbusFrameSize(const DevIOIENapbusEquipment & equipment) const = 0;

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		BOOL m_active;

		BOOL m_skipAlarmAcknowledgeOnError;

		enum
		{
			m_napbusReqStdDataAddressSize	= 4,
			m_napbusReqExtDataAddressSize	= 6
		};
};

#endif // DevIOIENapbusActionReadWriteData_h
