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

#ifndef DevIOIEModbusActionIncomingCall_h
#define DevIOIEModbusActionIncomingCall_h

#include "DevIOIEModbusAction.h"
#include "DevIOKitAutoRequest.h"

#include <set>
#include <string>

//-----------------------------------------------------------------------------
/// @brief Représente une action d'appel entrant
class DevIOIEModbusActionIncomingCall : public DevIOIEModbusAction
{
	public:
		DevIOIEModbusActionIncomingCall();
		virtual BOOL active();
		virtual std::string getName() const { return "DevIOIEModbusActionIncomingCall"; }
		virtual VOID start(DevIOIEModbusEquipment & equipment);
		virtual VOID processEvent(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

		bool incomingData( PDEVIO_SRV_READWRITE readWriteRequest, bool baseOne, ULONG socket );
		VOID processConnectEvent( DevIOIEModbusEquipment & equipment );
		VOID processConnectEvent( DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent );
		VOID processTimerEvent( DevIOIEModbusEquipment & equipment );

	private:
		enum SubAction
		{
			SubActionConnectFirstStage,
			SubActionConnectFirstStageAck,
			SubActionConnectSecondStage,
			SubActionRequestFromMasterAck,
			SubActionRequestFromMaster,
			SubActionSwitchToSlaveAck,
			SubActionNotSupportedRequestAck
		};

		VOID processRequestWriteOneBit(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);
		VOID processRequestWriteOneWord(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);
		VOID processRequestWriteMultipleBits(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);
		VOID processRequestWriteMultipleWords(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);
		VOID processRequestReadMultipleWords(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent, CHAR mnemo );
		VOID processRequestReadMultipleBits(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent, CHAR mnemo );
		VOID processUnsupportedRequest(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent, ErrorCode errorCode);

		BOOL assertAcknowledgment(DevIOIEModbusEquipment & equipment, PDEVIOIEDLLSENDRECEIVE pModbusEvent);

		VOID setReqHeader( DevIOIEModbusEquipment & equipment, DEVIOIEDLLSENDRECEIVE & sSend );

		static VOID sendUnsolicitedRead(DEVIO_SRV_READ & sSrvRead);
		static VOID sendUnsolicitedWrite(DEVIO_SRV_WRITE & sSrvWrite);

		BOOL		m_active;
		BYTE		m_byModbusAddress;
		BOOL		m_slaveConnected;
		USHORT		m_tickCount;

		enum
		{
			m_modbusFctReadRegisters		= 0x06
		};

		typedef std::set<std::string> AddressSet;
		typedef AddressSet::iterator AddressSetIterator;

		USHORT m_dataType;
		USHORT m_baseAddress;
		UCHAR m_functionCode;
		AddressSet m_addressSet;

		DEVIOIEDLLSENDRECEIVE m_request;
		DEVIOIEDLLSENDRECEIVE m_reply;
};

#endif // DevIOIEModbusActionIncomingCall_h
