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

#ifndef _lacbusie_Equipment_h_
#define _lacbusie_Equipment_h_

#include "EquipmentId.h"
#include "Action.h"
//#include "Version.h"
#include "ControlTable.h"
#include "DevIoKitTime.h"

#include <queue>
#include <map>

namespace DevIO { namespace LacbusIE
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
			bool setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);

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
			bool UI_K_done() const { return m_UI_K_done; }

			void setUI_I_done( bool d = true ) { m_UI_I_done = d; setUI_I_read(d);}
			void setUI_H_done( bool d = true ) { m_UI_H_done = d; }
			void setUI_B_done( bool d = true ) { m_UI_B_done = d; }
			void setUI_P_done( bool d = true ) { m_UI_P_done = d; }
			void setUI_K_done( bool d = true ) { m_UI_K_done = d; }
			void resetUI_X_done() { m_UI_I_done = false; m_UI_H_done = false; m_UI_B_done = false; m_UI_P_done = true; }

			bool lastUIisOK() const { return m_status == DEVIO_OK; }
			void setStatus( USHORT s );

			void setIncorrectAddress(){ m_bIncorrectAddress=true;}
			bool isIncorrectAddress(){ return m_bIncorrectAddress;} 	

			short centralStation() const { return m_centralStation; }
			void setCentralStation( USHORT v ) { m_centralStation = v; }
			USHORT localStationNr() const { return m_localStationNr; }
			void localStationNr(USHORT n) { m_localStationNr = n; }
			BYTE modbusAddress() const { return m_localStationNr & 0xFF; }
			bool isLacbus() const { return m_lacbus && !m_sofbus; }
			bool isSofbus() const { return m_sofbus; }
			void setLacbus( bool l ) { m_lacbus = l; }
			bool ackAlarms() const { return m_ackAlarms && m_UI_I_read; }
			void setAckAlarms( bool v ) { m_ackAlarms = v; }
			bool updateTime() const { return m_updateTime; }
			void setUpdateTime( bool v ) { m_updateTime = v; }
			bool fullHisto() const { return m_fullHisto; }
			void setFullHisto( bool v ) { m_fullHisto = v; }
			bool isS500() const { return m_S500; }
			bool isLS() const { return m_LS; }
			bool discoverTC() const { return m_discoverTC; }
			bool nolock() const { return m_nolock; }

			std::string authenticationPWD();
			bool needsAuthentication();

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

			bool canSignalDisconnection() const { return m_canSignalDisconnection; }
			void stopSignalingDisconnection() { m_canSignalDisconnection = false; }

			void sendUnsolicitedControlTable();
			void setControlTable( const ControlTable &t );

			void setGenericFlag( const std::string &n, bool f = true );
			bool getGenericFlag( const std::string &n );

			bool addressVerified() const { return m_addressVerified; }
			void addressVerified(bool v) { m_addressVerified = v; }
			bool verifySerialNumber(PBYTE d, size_t l) const;
			bool verifySerialNumber(unsigned __int64 sn) const;
			static std::string formatSerialNumber(PBYTE d, size_t l, bool old);
			static std::string formatSerialNumber(unsigned __int64 sn, bool old);
			std::string formatEquipmentAddress() const;
			unsigned __int64 serialNumber() const { return m_serialNumber; }
			void serialNumber(unsigned __int64 sn) { m_serialNumber = sn; }
			void serialNumber(PBYTE d, size_t l);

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

			static VariableKind decodeAddress( std::string address, USHORT &n );
			static VariableKind decodeHistoAddress( std::string address, USHORT &n, std::string &block );
			static SummaryVariableKind decodeSummaryAddress( std::string address, USHORT &n );
			static std::string formatLacbusAddress(USHORT address, bool analog, bool output);
			const EquipmentId id;
			EquipmentId newId;

			USHORT identCode1() const { return m_identCode1; }
			void identCode1(USHORT i) { m_identCode1 = i; }
			USHORT identCode2() const { return m_identCode2; }
			void identCode2(USHORT i) { m_identCode2 = i; }

			bool renamed() const { return m_renamed; }
			void renameTo(const EquipmentId& id);
			void renameOk();

			ULONG socket() const { return m_socket; }
			void socket(ULONG s) { m_socket = s; }

			void keepAlive(bool start);
			void resetKeepAlive() { m_keepAliveCounter = 0; }
			USHORT incrementKeepAlive() { return m_keepAliveCounter += 1; }
			USHORT keepAliveCounter() const { return m_keepAliveCounter; }

		private:
			void startNextAction();
			void timerTimeout(const DevIOTimerEvent & event);
			void timerConnect(const DevIOTimerEvent & event);
			static std::string formatSerialNumberOldFormat(unsigned __int64 sn);
			static std::string formatSerialNumberNewFormat(unsigned __int64 sn);


			bool m_connected;
			bool m_renamed;
			bool m_incomingConnection;
			bool m_callBack;
			bool m_wantToStop;
			bool m_canSignalDisconnection;
			std::string m_equipmentParameters;
			std::string m_equipmentCallAddress;
			short m_centralStation;
			USHORT m_localStationNr;
			bool m_lacbus;
			bool m_sofbus;
			bool m_updateTime;
			bool m_fullHisto;
			bool m_ackAlarms;
			bool m_discoverTC;
			bool m_S500;
			bool m_LS;
			bool m_nolock;
			USHORT m_identCode1;
			USHORT m_identCode2;
			ControlTable m_controlTable;
			DevIOTime m_controlTableTime;
			DevIOTimer m_timer;
			DevIOTimer m_timerConnect;
			std::string m_authenticationPWD;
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
			bool m_UI_K_done; // idem

			USHORT m_keepAliveCounter;
			USHORT m_status;
			bool m_bIncorrectAddress;
			bool m_addressVerified;
			bool m_serialNumberOldFormat;
			unsigned __int64 m_serialNumber;

			ULONG m_socket;

			ActionQueue m_actions;
	};

} }

#endif // _lacbusie_Equipment_h_
