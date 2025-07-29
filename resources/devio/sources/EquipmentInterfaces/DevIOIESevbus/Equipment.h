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

#ifndef _SevbusIE_Equipment_h_
#define _SevbusIE_Equipment_h_

#include "EquipmentId.h"
#include "Action.h"
//#include "Version.h"
#include "ControlTable.h"
#include "DevIoKitTime.h"

#include <queue>
#include <map>

namespace DevIO { namespace SevbusIE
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
			bool noCommunication() const { return m_noCommunication; }
			void setConnected(bool connected, bool noComm = false, bool stop = true);

			bool disconnectionWaiting() const;
			void wantToStop();

			const std::string & equipmentParameters() const;
			bool setEquipmentParameters(PUCHAR pszEquipmentParameters);

			const std::string & equipmentCallAddress() const;
			bool setEquipmentCallAddress(PUCHAR pszCallAddress);
			void setEquipmentCallBack(BOOL aCallBack) { m_callBack = (aCallBack==FALSE)? false:true;}
			bool getEquipmentCallBack() {return m_callBack;}

			void updateEquipmentAddress( const std::string &address );

			bool UI_I_read() const { return m_UI_I_read; }
			void setUI_I_read( bool r ) { m_UI_I_read = r; }

			bool UI_I_done() const { return m_UI_I_done; }
			bool UI_H_done() const { return m_UI_H_done; }
			bool UI_B_done() const { return m_UI_B_done; }
			bool UI_P_done() const { return m_UI_P_done; }

			void setUI_I_done( bool d = true ) { m_UI_I_done = d; setUI_I_read(d);}
			void setUI_H_done( bool d = true ) { m_UI_H_done = d; }
			void setUI_B_done( bool d = true ) { m_UI_B_done = d; }
			void setUI_P_done( bool d = true ) { m_UI_P_done = d; }
			void resetUI_X_done() { m_UI_I_done = false; m_UI_H_done = false; m_UI_B_done = false; m_UI_P_done = true; }

			bool lastUIisOK() const { return m_status == DEVIO_OK; }
			void setStatus( USHORT s );

			void setIncorrectAddress(){ m_bIncorrectAddress=true;}
			bool isIncorrectAddress(){ return m_bIncorrectAddress;} 	

			short centralStation() const { return m_centralStation; }
			void setCentralStation( USHORT v ) { m_centralStation = v; }
			USHORT localStationNr() const { return m_localStationNr; }
			void setLocalStationNr(USHORT n) { m_localStationNr = n; }
			BYTE modbusAddress() const { return m_localStationNr & 0xFF; }
			bool ackAlarms() const { return m_ackAlarms && m_UI_I_read; }
			void setAckAlarms( bool v ) { m_ackAlarms = v; }
			bool updateTime() const { return m_updateTime; }
			void setUpdateTime( bool v ) { m_updateTime = v; }
			bool fullHisto() const { return m_fullHisto; }
			void setFullHisto( bool v ) { m_fullHisto = v; }
			bool nolock() const { return m_nolock; }

			USHORT writeAddress() const;
			const ControlTable &controlTable() const { return m_controlTable; }
			DevIOTime controlTableTime() const { return m_controlTableTime; }

			void startTimer(unsigned long delay);
			void stopTimer();

			void startAction(Action * pAction);
			bool isUnneeded() const;

			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventModbus & event);

			bool incomingConnection() const { return m_incomingConnection; }
			void incomingConnection( bool );

			void sendUnsolicitedControlTable();
			void setControlTable( const ControlTable &t );

			void setGenericFlag( const std::string &n, bool f = true );
			bool getGenericFlag( const std::string &n );

			USHORT sevbusParameters() const
				{ return m_sevbusParameters; }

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
				SEVBUS_PARAMS_1,
				SEVBUS_PARAMS_2,
				SEVBUS_VOL_HOURLY_CURRENT,
				SEVBUS_VOL_HOURLY_PREV,
				SEVBUS_VOL_DAILY_CURRENT,
				SEVBUS_VOL_DAILY_PREV,
				SEVBUS_VOL_MONTHLY_CURRENT,
				SEVBUS_VOL_MONTHLY_PREV,
				SEVBUS_LOW_THRESHOLD,
				SEVBUS_HIGH_THRESHOLD,
				SEVBUS_DELTA_MEMO,
				SEVBUS_PRE_LOW_THRESHOLD,
				SEVBUS_PRE_HIGH_THRESHOLD,
				SEVBUS_GRADIENT,
				LAST_VARIABLE_KIND
			};
			enum SummaryVariableKind {
				WORD_INPUT_AVERAGE = 100,
				WORD_INPUT_MIN,
				WORD_INPUT_MAX,
				WORD_INPUT_AVERAGE_HOURLY,
				WORD_INPUT_MIN_HOURLY,
				WORD_INPUT_MAX_HOURLY,
				DWORD_INPUT_HOLD,
				DWORD_INPUT_INDEX,
				DWORD_INPUT_ON_PEAK,
				DWORD_INPUT_OFF_PEAK,
				DWORD_INPUT_STANDARD,
				DWORD_INPUT_ON_PEAK_HOURLY,
				DWORD_INPUT_OFF_PEAK_HOURLY,
				DWORD_INPUT_STANDARD_HOURLY,
				BOOL_INPUT_EVT_COUNT,
				BOOL_INPUT_DURATION,
				FLOAT_ECVAP_HOURLY,
				FLOAT_ECVAT_HOURLY,
				FLOAT_ECVMV_HOURLY,
				FLOAT_ECVBV_HOURLY,
				FLOAT_ECVMA_HOURLY,
				FLOAT_ECVBA_HOURLY,
				DOUBLE_ECVMI_HOURLY,
				DOUBLE_ECVBI_HOURLY,
				DOUBLE_ECVMJ_HOURLY,
				DOUBLE_ECVBJ_HOURLY,
				WORD_ECVTA_HOURLY,

				FLOAT_ECVAP_DAILY,
				FLOAT_ECVAT_DAILY,
				FLOAT_ECVMV_DAILY,
				FLOAT_ECVBV_DAILY,
				FLOAT_ECVMA_DAILY,
				FLOAT_ECVBA_DAILY,
				DOUBLE_ECVMI_DAILY,
				DOUBLE_ECVBI_DAILY,
				DOUBLE_ECVMJ_DAILY,
				DOUBLE_ECVBJ_DAILY,
				WORD_ECVTA_DAILY,

				FLOAT_ECVAP_MONTHLY,
				FLOAT_ECVAT_MONTHLY,
				FLOAT_ECVMV_MONTHLY,
				FLOAT_ECVBV_MONTHLY,
				FLOAT_ECVMA_MONTHLY,
				FLOAT_ECVBA_MONTHLY,
				DOUBLE_ECVMI_MONTHLY,
				DOUBLE_ECVBI_MONTHLY,
				DOUBLE_ECVMJ_MONTHLY,
				DOUBLE_ECVBJ_MONTHLY,
				WORD_ECVTA_MONTHLY,
				LAST_SUMMARY_VARIABLE_KIND
			};
			enum LockType {
				LOCK_AND_VALUE = 1,
				VALUE_NO_LOCK,
				UNLOCK_NO_VALUE,
				LAST_LOCK_TYPE
			};

			static VariableKind decodeAddress( std::string address, USHORT &n );
			static int decodeHistoAddress( std::string address, USHORT &n, std::string &block );
			static SummaryVariableKind decodeSummaryAddress( std::string address, USHORT &n );
			static std::string formatLacbusAddress(USHORT address, bool analog, bool output);
			static std::string formatSummaryAddress(SummaryVariableKind k, USHORT n);
			const EquipmentId id;
			EquipmentId newId;

			USHORT identCode1() const { return m_identCode1; }
			USHORT identCode2() const { return m_identCode2; }
			
			bool renamed() const { return m_renamed; }
			void renameTo( const EquipmentId& id );
			void renameOk();

			ULONG socket() const { return m_socket; }
			void socket(ULONG s) { m_socket = s; }

			ULONG sevbusWait() const { return m_sevbusWait; }

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void timerConnect(const DevIOTimerEvent & event);

			bool m_connected;
			bool m_noCommunication;
			bool m_renamed;
			bool m_incomingConnection;
			bool m_callBack;
			bool m_wantToStop;
			std::string m_equipmentParameters;
			std::string m_equipmentCallAddress;
			short m_centralStation;
			USHORT m_localStationNr;
			bool m_updateTime;
			bool m_fullHisto;
			bool m_ackAlarms;
			bool m_nolock;
			USHORT m_identCode1;
			USHORT m_identCode2;
			ControlTable m_controlTable;
			DevIOTime m_controlTableTime;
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

			bool m_UI_I_read; // A été lu au moins une fois dans la connexion

			bool m_UI_I_done; // A été lu depuis la dernière lecture de TC
			bool m_UI_H_done; // idem
			bool m_UI_B_done; // idem
			bool m_UI_P_done; // idem

			USHORT m_sevbusParameters;
			ULONG m_sevbusWait;

			USHORT m_status;
			bool m_bIncorrectAddress;

			ULONG m_socket;

			ActionQueue m_actions;
	};

} }

#endif // _SevbusIE_Equipment_h_
