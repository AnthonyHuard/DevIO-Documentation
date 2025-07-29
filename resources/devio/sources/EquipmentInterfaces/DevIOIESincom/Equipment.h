//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sincom_Equipment_h_
#define _sincom_Equipment_h_

#include "EquipmentId.h"
#include "Action.h"
#include "RpcMachine.h"
#include <DevIoKitTime.h>
#include <DevIoKitMutex.h>
#include "Login.h"

#include <map>
#include <queue>
#include <set>
#include <boost/shared_array.hpp>

namespace DevIO { namespace Sincom
{

	class EventTimerEquipment;
	class EventRpc;
	class EventRpcComplete;
	class EventReadWriteData;
	class ActionConnect;
	class ActionDisconnect;
	class ActionRpc;

	class Equipment
	{
		public:
			typedef DevIOSharedPtr<Equipment> Ptr;
			typedef std::map<long, Action::Ptr> ActionMap;
			typedef std::queue<Action::Ptr> ActionQueue;

			Equipment(const EquipmentId & aId);
			~Equipment();

			bool connected() const;
			void setConnected(bool connected, bool stop = true);
			void connect(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);

			bool disconnectionWaiting() const;
			void wantToStop();
			int lastPeriodic() const { return m_lastPeriodic; }
			int resetLastPeriodic() { m_lastPeriodic = 0; }
			int incLastPeriodic() { ++m_lastPeriodic; }

			const std::string & equipmentParameters() const;
			bool setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT connectRequest);

			const std::string & equipmentCallAddress() const;
			bool setEquipmentCallAddress(PUCHAR pszCallAddress);

			bool requestPendingAlarms() const { return m_requestPendingAlarms; }

			void updateEquipmentAddress( const std::string &address );

			void setStatus( USHORT s );

			void startAction(Action * pAction);
			bool isUnneeded() const;

			void processEvent(const EventTimerEquipment & event);
			void processEvent(const EventRpc & event);
			void processEvent(const EventRpcComplete & event);
			void processEvent(const EventReadWriteData & event);
			void processUnsolicited(const EventRpc & event);
			void processUnsolicitedEndOfRead(const EventRpc & event);
			void processAlarmReport(const EventRpc & event);
			void processUnsolicitedMachineStatus(const EventRpc & event);

			void processFtpTransfer(CURLcode result);
			
			void recordAlarmNumbers(PDEVIO_SRV_WRITE request);

			bool incomingConnection() const { return m_incomingConnection; }
			void incomingConnection( bool );

			RpcMachine::Ptr getRpcMachine();
			bool bind();
			bool unbind();
			long nextOrderNumber();
			RPC_BINDING_HANDLE binding () const;
			const std::string& hostname() const { return m_hostname; }
			const std::string& machineHostname() const { return m_machineHostname; }
			const std::string& port() const { return m_port; }
			unsigned long timeout() const { return m_timeout; }

			const std::string& putDirectory() const { return m_putDirectory; }
			const std::string& getDirectory() const { return m_getDirectory; }
			const std::string& PrvKeyFile() const { return m_PrvKeyFile; }
			const std::string& PubKeyFile() const { return m_PubKeyFile; }
			

			bool ftpOk() const {return m_FtpOk;}
			
			const std::string& alarmsPath() const { return m_alarmsPath; }

			const LogInfo& logInfo() const { return m_loginfo; }
			DevIO::kit::Session& session() { return m_session; }

			const EquipmentId id;

			static void tokenize( std::vector<std::string> &output, std::string input, char delim );
			static std::string join( const std::vector<std::string>::const_iterator &begin, const std::vector<std::string>::const_iterator &end, std::string delim );
			static long parseInt(const std::string& value);
			static time_t parseDate(const std::string& value);
			static std::string formatDate(time_t t);

		private:
			typedef ActionMap::iterator ActionIterator;
			typedef std::pair<ActionIterator, bool> ActionInsertResult;

			void timerConnect(const DevIOTimerEvent & event);
			void doStartActionDisconnect();
			void startAllPendingActions();
			void startNextAction();

			bool m_FtpOk;
			std::string m_PubKeyFile;
			std::string m_PrvKeyFile;
		

			bool m_connected;
			bool m_incomingConnection;
			bool m_wantToStop;
			int m_lastPeriodic;
			std::string m_equipmentParameters;
			std::string m_equipmentCallAddress;
			DevIOTimer m_timerConnect;

			bool m_bound;
			RPC_BINDING_HANDLE m_binding;
			long m_nextOrderNumber;
			std::string m_hostname;
			std::string m_machineHostname;
			std::string m_port;
			SoftwareVersion m_version;
			unsigned long m_timeout;

			USHORT m_status;

			ActionQueue m_actions;
//			Action::Ptr m_actionConnect;
//			Action::Ptr m_actionDisconnect;

			typedef std::set<long> AlarmNumbers;
			AlarmNumbers m_alarmNumbers;
			bool m_requestPendingAlarms;

			std::string m_putDirectory;
			std::string m_getDirectory;
			std::string m_alarmsPath;

			struct Alarm {
				bool newAlarm;
				time_t timestamp;
				char status;
				std::string message;
			};
			typedef std::map<long, Alarm> AlarmMap;
			AlarmMap m_alarmMap;

			void processAlarmLine(boost::shared_array<char>& fileData, int i, int useableLineSize, AlarmMap& alarmMap);

			LogInfo m_loginfo;
			DevIO::kit::Session m_session;
	};

} }

#endif // _sincom_Equipment_h_
