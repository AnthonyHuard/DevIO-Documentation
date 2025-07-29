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

#ifndef DevIOIEPeraxAction_h
#define DevIOIEPeraxAction_h

#include <windows.h>	      

extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIEDLLModbus.h"
}

#include "DevIOKitNonCopiable.h"

#include <string>

class DevIOIEPeraxEquipment;

//-----------------------------------------------------------------------------
/// @brief Représente une action abstraite
class DevIOIEPeraxAction : private DevIONonCopiable
{
	public:
		virtual ~DevIOIEPeraxAction();
		virtual BOOL active() = 0;
		virtual VOID start(DevIOIEPeraxEquipment & equipment) = 0;
		virtual VOID processEvent(DevIOIEPeraxEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent) = 0;
		VOID setRID( ULONG rid ) { m_RID = rid; }

		virtual bool incomingData( PDEVIO_SRV_READWRITE readWriteRequest ) { return false; }
		virtual VOID processConnectEvent( DevIOIEPeraxEquipment & equipment ) {}
		virtual VOID processTimerEvent( DevIOIEPeraxEquipment & equipment ) {}

		void traceStart(DevIOIEPeraxEquipment & equipment) const;
		void traceEnd(DevIOIEPeraxEquipment & equipment) const;

		VOID setReqHeader(
			const DevIOIEPeraxEquipment & equipment,
			DEVIOIEDLLSENDRECEIVE & sSend
			);

	protected:
		DevIOIEPeraxAction();

		VOID traceModbusError(PDEVIOIEDLLSENDRECEIVE pModbusEvent) const;

		enum ErrorCode
		{
			UndefinedFunction		= 01,
			IncorrectAddress		= 02,
			IncorrectData			= 03,
			FrameTooLong			= 10,
			AccessDenied			= 11,
			CompressionError		= 12,
			IncorrectPassword		= 13,
			ProgramPending			= 14,
			DownloadingError		= 15,
			InputOutputError		= 16,
			IncorrectDate			= 17,
			DataAlreadyExist		= 18,
			OtherDataLinked			= 19,
			StartTableDataMissing	= 20
		};

		static PCSTR modbusErrorText(BYTE errorCode);
		virtual std::string traceName() const = 0;
		VOID setRid( DEVIOIEDLLSENDRECEIVE & sSend );

		enum CodC { Disconnected = 0, ConnectionPending = 1, Connected = 2 };

		enum
		{
			m_modbusFctLogicalConnection	= 0x45,
			m_modbusFctSpecial				= 0x48,
			m_modbusFctExtendedFrame		= 0x49,

			m_modbusFrameSizeOptionCode		= 0x84,

			m_modbusReqExtFullLengthOffset	= 0,
			m_modbusReqExtHeaderSize		= 4,

			m_modbusUserPasswordSize		= 16
		};

		ULONG m_RID;
};

class DevIOIEPeraxScopedModbusLayerCleaner
{
	public:
		DevIOIEPeraxScopedModbusLayerCleaner(BOOL & actionIsActive, DevIOIEPeraxEquipment & equipment);
		~DevIOIEPeraxScopedModbusLayerCleaner();

	private:
		BOOL & m_actionIsActive;
		DevIOIEPeraxEquipment & m_equipment;
};

#endif // DevIOIEPeraxAction_h
