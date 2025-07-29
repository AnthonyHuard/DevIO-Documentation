//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _texie_Equipment_h_
#define _texie_Equipment_h_

#include "EquipmentId.h"
#include "Action.h"
#include "Station.h"
#include "DevIoKitTime.h"

#include <queue>
#include <map>

#define OFFSET_TIME 946677600UL

namespace DevIO { namespace TexIE
{

	class EventTimerEquipment;
	class EventModbus;

	class Equipment
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::queue<Action::Ptr> ActionQueue;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected, bool stop = true);

			bool disconnectionWaiting() const;
			void wantToStop();

			const std::string & equipmentParameters() const;
			bool setEquipmentParameters(PUCHAR pszEquipmentParameters);

			const std::string & equipmentCallAddress() const;
			bool setEquipmentCallAddress(PUCHAR pszCallAddress);

			void updateEquipmentAddress( const std::string &address );


			
			void setStatus( USHORT s );


			const Station &station() const { return m_station; }
			
			void setStation( const Station &t ){ m_station = t;}


			
			USHORT localStationNr() const { return m_localStationNr; }
			BYTE modbusAddress() const { return m_localStationNr & 0xFF; }
			bool ackAlarms() const { return m_ackAlarms && m_station_read;  }
			USHORT getSensorNumber(){ return m_sensorNumber;}
			void setAckAlarms( bool v ) { m_ackAlarms = v; }
			bool updateTime() const { return m_updateTime; }
			void setUpdateTime( bool v ) { m_updateTime = v; }
			bool fullHisto() const { return m_fullHisto; }
			void setFullHisto( bool v ) { m_fullHisto = v; }
			std::string authenticationPWD();
			bool needsAuthentication();

			USHORT writeAddress() const;
			

			void startTimer(unsigned long delay);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;

			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventModbus & event);

			bool incomingConnection() const { return m_incomingConnection; }
			void incomingConnection( bool );

			void setConnectSocket(ULONG s){m_connectSocket = s;}
			ULONG getConnectSocket(){return m_connectSocket;}

			
			void setGenericFlag( const std::string &n, bool f = true );
			bool getGenericFlag( const std::string &n );

			enum VariableKind {
				BOOL_INPUT,
				WORD_INPUT,
				DWORD_INPUT,
				BOOL_OUTPUT,
				WORD_OUTPUT,
				BOOL_ALARM,
				BOOL_ACK_DEST,
				BOOL_ACK_LOCAL,
				BOOL_ACK_REMOTE,
				BOOL_ACK_UNIT,
				BOOL_NO_ACK,
				BOOL_NEUTRAL,
				BOOL_INHIBIT,
				BOOL_INTERV,
				BOOL_VALID,
				INTERNAL_COMMAND,
				DIGITAL_INPUT, // LACBUS Begins
				DIGITAL_OUTPUT,
				ANALOG_INPUT,
				ANALOG_OUTPUT,
				DIGITAL_ALARM,
				LAST_VARIABLE_KIND
			};
			enum SummaryVariableKind {
				WORD_INPUT_AVERAGE,
				WORD_INPUT_MIN,
				WORD_INPUT_MAX,
				DWORD_INPUT_HOLD,
				DWORD_INPUT_ON_PEAK,
				DWORD_INPUT_OFF_PEAK,
				DWORD_INPUT_STANDARD,
				BOOL_INPUT_EVT_COUNT,
				BOOL_INPUT_DURATION,
				LAST_SUMMARY_VARIABLE_KIND
			};
			enum LockType {
				LOCK_AND_VALUE = 1,
				VALUE_NO_LOCK,
				UNLOCK_NO_VALUE,
				LAST_LOCK_TYPE
			};
			
			static bool decodeAddress( std::string address,  PUSHORT pusNum, PUSHORT pbit);
			USHORT GetBitMask( USHORT pbit);
			static DevIOTime getTexTime(ULONG texFormatTime);

			static SummaryVariableKind decodeSummaryAddress( std::string address, USHORT &n );
			static std::string formatLacbusAddress(USHORT address, bool analog, bool output);
			const EquipmentId id;

			
			USHORT getLocalStationNr(){ return(m_localStationNr);}
			void sendUnsolicitedRefresh();
			void sendUnsolicitedUpdate();
			void sendUnsolicitedResultCmdHistory(USHORT type);

			USHORT countRealTimeError;
			USHORT countWriteError;
			bool MakeWrite;
			

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void timerConnect(const DevIOTimerEvent & event);

			bool m_connected;
			bool m_incomingConnection;
			bool m_wantToStop;
			std::string m_equipmentParameters;
			std::string m_equipmentCallAddress;
			short m_centralStation;
			USHORT m_localStationNr;
			USHORT m_sensorNumber;
			bool m_updateTime;
			bool m_fullHisto;
			bool m_ackAlarms;
			bool m_station_read;

			DevIOTimer m_timer;
			DevIOTimer m_timerConnect;
			class MyBool {
			public:
				MyBool() { m_value = false; }
				operator bool() { return m_value; }
				MyBool &operator=( bool v ) { m_value = v; return *this; }
			private:
				bool m_value;
			};
			std::map<std::string,MyBool> m_genericFlags;

			USHORT m_status;
			
			Station m_station;
			ULONG m_connectSocket;

			ActionQueue m_actions;
	};

} }

#endif // _texie_Equipment_h_
