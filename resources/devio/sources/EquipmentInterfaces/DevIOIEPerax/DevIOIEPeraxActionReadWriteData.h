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

#ifndef DevIOIEPeraxActionReadWriteData_h
#define DevIOIEPeraxActionReadWriteData_h

#include "DevIOIEPeraxAction.h"
#include "DevIOKitAutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture ou d'écriture de données
class DevIOIEPeraxActionReadWriteData : public DevIOIEPeraxAction
{
	public:
		enum PeraxDataFormat
		{
			e_FORMAT_TOR,
			e_FORMAT_WORD,   // 16 bits
			e_FORMAT_DWORD,  // 32 bits
			e_FORMAT_REAL,   // IEEE 754
			e_FORMAT_TOR_ARRAY,
			e_FORMAT_WORD_ARRAY
		};

		virtual BOOL active();
		static bool decodeAddressPerax(UINT peraxDeviceType,const PUCHAR aucAddress, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format);
		static bool decodeAddressP400XI_P200XM(UINT peraxDeviceType, const PUCHAR aucAddress, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format);
		static bool decodeAddressP16XT(const PUCHAR aucAddress, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format);
		static bool decodeAddressP16XT_Bits(const PUCHAR aucAddress, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format);
		static bool decodeAddressP16XT_Words(const PUCHAR aucAddress, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format);
		static bool decodeAddressP16XT_Doubles(const PUCHAR aucAddress, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format);
		static bool decodeAddressP16XT_WordSetPoints(const PUCHAR aucAddress, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format);
		static bool decodeAddressP16XT_DoubleSetPoints(const PUCHAR aucAddress, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format);
		static bool decodeAddressP16XT_RealSetPoints(const PUCHAR aucAddress, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format);
		static bool decodeAddressP16XT_TelCycle(const PUCHAR address, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format); 
		static bool decodeAddressP16XT_FreeAddress(const PUCHAR address, bool read, UCHAR &functionCode, USHORT &startingAddress,  USHORT &quantity, enum PeraxDataFormat &format); 

	protected:
		DevIOIEPeraxActionReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest);
		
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

#endif // DevIOIEPeraxActionReadWriteData_h
