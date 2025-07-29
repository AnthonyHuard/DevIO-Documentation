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

#ifndef DevIOIEModbusAction_h
#define DevIOIEModbusAction_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIEDLLModbus.h"
}

#include <curl/curl.h>
#include <string>

#include "DevIOKitNonCopiable.h"

class DevIOIEModbusEquipment;

//-----------------------------------------------------------------------------
/// @brief Représente une action abstraite
class DevIOIEModbusAction : private DevIONonCopiable
{
	public:
		virtual ~DevIOIEModbusAction();
		virtual BOOL active() = 0;
		virtual std::string getName() const = 0;
		virtual VOID start(DevIOIEModbusEquipment & equipment) = 0;
		virtual VOID processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent) = 0;
		VOID setRID( ULONG rid ) { m_RID = rid; }

		virtual bool incomingData( PDEVIO_SRV_READWRITE readWriteRequest, bool baseOne, ULONG socket ) { return false; }
		virtual VOID processConnectEvent( DevIOIEModbusEquipment & equipment ) {}
		virtual VOID processTimerEvent( DevIOIEModbusEquipment & equipment ) {}
		virtual VOID processFtpTransfer( DevIOIEModbusEquipment & equipment, CURLcode result ) {}

	protected:
		DevIOIEModbusAction();

		VOID traceModbusError(PDEVIOIEDLLSENDRECEIVE pModbusEvent) const;

		enum ErrorCode
		{
			UndefinedFunction		= 01,
			IncorrectAddress		= 02,
			IncorrectData			= 03
		};

		static PCSTR modbusErrorText(BYTE errorCode);

		VOID setReqHeader(
			const DevIOIEModbusEquipment & equipment,
			DEVIOIEDLLSENDRECEIVE & sSend
			);
		VOID setRid( DEVIOIEDLLSENDRECEIVE & sSend );

		ULONG m_RID;
};

class DevIOIEModbusScopedModbusLayerCleaner
{
	public:
		DevIOIEModbusScopedModbusLayerCleaner(BOOL & actionIsActive, DevIOIEModbusEquipment & equipment);
		~DevIOIEModbusScopedModbusLayerCleaner();

	private:
		BOOL & m_actionIsActive;
		DevIOIEModbusEquipment & m_equipment;
};

#endif // DevIOIEModbusAction_h
