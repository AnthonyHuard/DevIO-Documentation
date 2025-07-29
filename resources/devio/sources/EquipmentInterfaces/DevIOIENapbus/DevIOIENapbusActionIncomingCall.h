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

#ifndef DevIOIENapbusActionIncomingCall_h
#define DevIOIENapbusActionIncomingCall_h

#include "DevIoKitAutoRequest.h"
#include "DevIOIENapbusAction.h"
#include "DevIOIENapbusHorodate.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action d'appel entrant
class DevIOIENapbusActionIncomingCall : public DevIOIENapbusAction
{
	public:
		DevIOIENapbusActionIncomingCall();
		virtual ~DevIOIENapbusActionIncomingCall();
		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start(DevIOIENapbusEquipment & equipment);
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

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

		VOID processConnectFirstStage(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);
		VOID processConnectFirstStageAck(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);
		VOID processConnectSecondStage(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID processRequestFromMasterAck(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);
		VOID processRequestFromMaster(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID processSendAlarm(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);
		VOID processConfirmAlarm(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);
		VOID processDisconnect(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);
		VOID processSwitchToSlave(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID processSwitchToSlaveAck(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID processNotSupportedRequest(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent, ErrorCode errorCode);
		VOID processNotSupportedRequestAck(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		BOOL assertAcknowledgment(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID setReqHeader(
			const DevIOIENapbusEquipment & equipment,
			DevIOIENapbusSendReceive & sSend
			) const;

		BOOL		m_active;
		SubAction	m_subAction;
		BYTE		m_byModbusAddress;
		std::string	m_napbusPmName;
		BOOL		m_slaveConnected;
		HANDLE		m_historicalHandle;

		enum
		{
			m_modbusFctSendAlarm			= 0x0A,
			m_modbusFctConfirmAlarm			= 0x0B,
			m_modbusFctSwitchToSlave		= 0x0F,

			m_napbusPmNameOptionCode		= 0x81,
		};

		class Alarm
		{
			public:
				enum
				{
					AlarmBlocSize
						= 2										// NumAlarm
						+ DevIOIENapbusHorodate::HorodateSize	// Date
						+ 1										// Nature
						+ 1										// Niveau
						+ 1										// Type
						+ 2										// Référence
						+ 1										// NumVoie
						+ 6										// Valeur
						+ 7,									// Réservé
				};

				bool operator<(const Alarm & rhs) const;

				USHORT decode(BYTE * pduFirst, BYTE * pduLast);
				void sendHistoricalRecord(const HANDLE & m_historicalHandle) const;

			private:
				std::string unsolicitedAddress(bool convertAlarm) const;

				USHORT m_num;
				DevIOIENapbusHorodate m_horodate;
				BYTE m_nature;
				BYTE m_type;
				BYTE m_voie;
		};
};

#endif // DevIOIENapbusActionIncomingCall_h
