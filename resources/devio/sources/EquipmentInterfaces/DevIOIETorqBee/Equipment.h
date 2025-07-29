//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _hs_technik_equipment_h_
#define _hs_technik_equipment_h_

#include "EquipmentId.h"
#include "ActionHSTechnik.h"

#include <DevIoKitTime.h>
#include <DevIoKitMemory.h>
#include <DevIoKitAutoRequest.h>

#include <string>
#include <map>
#include <queue>
#include <intsafe.h>

#define TELEGRAM_ID 0
#define VERSION 1
#define TOOL_NUMBER 2
#define TELEGRAM_NUMBER 3

#define RMSG_TYPE 4

#define DIAG_STRUCTURE 5

#define GRAPH_CURVE_NUMBER 6
#define GRAPH_CURVE_QYT_COLUMNS 10
#define GRAPH_CURVE_STEPS 11
#define GRAPH_CURVE_STEP_NUMBER 12
#define GRAPH_CURVE_ONE_STEP 25

#define RS_TOTAL_SCREWS 10
#define RS_FOLLOW_TG 11
#define RS_CONVERSION_FACTOR 13
#define RS_STEPS 14
#define RS_STEP_NUMBER 15


namespace DevIO { namespace HSTechnikIE
{
	class EventTimerEquipmentInactivity;
	class EventTimerEquipment;
	class EventChannel;

	class Equipment
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;
			typedef std::vector<std::string> TelegramIds;

			static const TelegramIds telegramResponseIds;

			typedef struct s_CurveData {
				union {
					uint16_t value;
					struct {
						uint8_t step : 4;
						uint8_t targetDirection : 1;
						uint8_t actualDirection : 1;
						uint8_t sensorType : 2;    // 0: Static, 1: Dynamic
					} bits;
				} status;
				int16_t dynamicTorque;
				uint16_t angle;
				int16_t staticTorque;
				int16_t current;
				int16_t voltage;
			}CURVE_DATA;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected);

			bool wrenchConnected() const;
			void setWrenchConnected(bool wrenchConnected);

			bool pendingWrenchConnected() const;
			void setPendingWrenchConnected(bool pendingWrenchConnected);

			void setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
			{
				m_retryMax = retry; m_timeOut = timeout;
			}

			INT	getTimeOut() const { return m_timeOut; }
			INT	getRetryMax() const { return m_retryMax; }

			void setInactivityTimeout(unsigned long timeout);

			void startTimer(unsigned long delay = 0);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;
			bool renamed() const { return m_renamed; }
			void renameTo( const EquipmentId& id );
			void renameOk();
			void unsollicitedDisconnect();

			void processEvent(const EventTimerEquipmentInactivity& event);
			void processEvent(const EventTimerEquipment & evnt);
			void processEvent(const EventChannel & evnt);

			void sendUnsollicitedData(const std::string& response);
			void sendUnsollicitedDataGraph(const std::string& curveData, std::vector<std::string> dataPoints);
			void sendResponse(const std::string& responseId, UINT telegramNumber, const std::string& response, const std::string totalScrews = "");

			std::string decode64(const std::string& base64);
			std::string upperCase(std::string crc);
			std::string crc16(unsigned char* stringpointer, unsigned int stringlength);
			std::string getCurveData(const std::string& dataPoints, USHORT numberOfSteps);
			std::string getCurveDataRJIO(const std::string& dataPoints, USHORT numberOfSteps);
			bool checkCRC16(const std::string& response, const std::string& crc);
			bool checkTelegramNumber(UINT telegramNumber, bool rmsg);
			ULONG getStringLength(size_t& dataNumber, size_t& additionalData, std::vector<std::string> dataPoints, ActionHSTechnik::RecordDesc recordDesc);

			bool setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

			const EquipmentId id;
			EquipmentId newId;

			void startInactivityTimer(unsigned long duration = 0);
			void stopInactivityTimer();

			_DEVIO_OBJECT_HANDLE handle() const { return m_handle; }
			void handle(_DEVIO_OBJECT_HANDLE h) { m_handle = h; }

			short version() const { return m_version; }
			UINT &sendTelegramNumber()
			{ 
				if (m_sendTelegramNumber >= UINT_MAX)
					m_sendTelegramNumber = 0;
				return m_sendTelegramNumber; 
			}
			UINT &recvTelegramNumber() { return m_recvTelegramNumber; }

			std::string lrZeropadd(const std::string& strValue, USHORT lng, bool RL);

		private:
			void startNextAction();
			void inactivityTimerTimeout(const DevIOTimerEvent& event);
			void timerTimeout(const DevIOTimerEvent & evnt);

			_DEVIO_OBJECT_HANDLE m_handle;
			bool m_connected;
			bool m_renamed;
			bool m_wrenchConnected;
			bool m_pendingWrenchConnected;
			DevIOTimer * m_timer;
			unsigned long m_inactivityTimeout;
			DevIOTimer * m_inactivityTimer;
			INT m_retryMax;
			INT m_timeOut;
			ActionQueue m_actions;

			short m_version;
			UINT m_sendTelegramNumber;
			UINT m_recvTelegramNumber;

			bool m_hasDuration;
			DevIODuration m_duration;

			template <class T>
			size_t taille(T const& l)
			{
				size_t s = 0;
				for (auto const& e : l)
				{
					s += e.size();
				}
				return s;
			}
	};
} }
#endif 
