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

#ifndef DevIOIENapbusAction_h
#define DevIOIENapbusAction_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIENapbusSendReceive.h"
}

#include "DevIoKitNonCopiable.h"

class DevIOIENapbusEquipment;

//-----------------------------------------------------------------------------
/// @brief Représente une action abstraite
class DevIOIENapbusAction : private DevIONonCopiable
{
	public:
		virtual ~DevIOIENapbusAction();
		virtual BOOL active() = 0;
		virtual VOID clean() = 0;
		virtual VOID start(DevIOIENapbusEquipment & equipment) = 0;
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent) = 0;

	protected:
		DevIOIENapbusAction();

		VOID traceModbusError(PDevIOIENapbusSendReceive pModbusEvent) const;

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

		static VOID setReqHeader(
			const DevIOIENapbusEquipment & equipment,
			DevIOIENapbusSendReceive & sSend
			);

		enum CodC { Disconnected = 0, ConnectionPending = 1, Connected = 2 };

		enum
		{
			m_modbusFctLogicalConnection	= 0x45,
			m_modbusFctSpecial				= 0x48,
			m_modbusFctExtendedFrame		= 0x49,

			m_napbusFrameSizeOptionCode		= 0x84,

			m_napbusLongNameOptionType		= 3,

			m_napbusReqExtFullLengthOffset	= 0,
			m_napbusReqExtHeaderSize		= 4,

			m_napbusUserPasswordSize		= 16
		};

		static const char * m_UnsolicitedAlarmHistoAddress;
};

class DevIOIENapbusScopedModbusLayerCleaner
{
	public:
		DevIOIENapbusScopedModbusLayerCleaner(BOOL & actionIsActive, DevIOIENapbusEquipment & equipment);
		~DevIOIENapbusScopedModbusLayerCleaner();

	private:
		BOOL & m_actionIsActive;
		DevIOIENapbusEquipment & m_equipment;
};

#endif // DevIOIENapbusAction_h
