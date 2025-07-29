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

#ifndef DevIOIEModbusActionReadWriteData_h
#define DevIOIEModbusActionReadWriteData_h

#include "DevIOIEModbusAction.h"
#include "DevIOKitAutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture ou d'écriture de données
class DevIOIEModbusActionReadWriteData : public DevIOIEModbusAction
{
	public:
		virtual BOOL active();
		static bool decodeAddress( const UCHAR *address, bool read, UCHAR &functionCode, USHORT &startingAddress, USHORT &quantity );
		static bool decodeAddressSW( const UCHAR *blocAddress, const UCHAR *objectAddress, USHORT objectType, UCHAR &functionCode, USHORT &startingAddress, USHORT &quantity);
		static UCHAR functionCodeForType(USHORT objectType, USHORT quantity);
		static USHORT quantityFromType(USHORT objectType);

	protected:
		DevIOIEModbusActionReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		
		VOID setAllDataState(USHORT usState);

		DevIOAutoRequest<DEVIO_SRV_READWRITE> m_readWriteRequest;
		BOOL m_active;
		USHORT m_modbusFrameSize;

		enum
		{
			m_modbusReqStdDataAddressSize	= 4,
			m_modbusReqExtDataAddressSize	= 6,
			m_modbusDataMaxPDUSize			= 252
		};
};

#endif // DevIOIEModbusActionReadWriteData_h
