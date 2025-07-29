//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mopcs_SiaServer_h_
#define _mopcs_SiaServer_h_

#pragma warning(disable:4275 4091 4101 4251)

#include <WinSock2.h>
#include "ws2tcpip.h"

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>

#if 0
#define FORMAT_ERROR_MESSAGE(a)		(a)
#define PRERROR						"%u"					
#else
#define FORMAT_ERROR_MESSAGE(a)		SiaServer::formatErrorMessage(a)
#define PRERROR						"%s"
#endif

#include "Action.h"
#include "Data.h"
#include "EventManager.h"
#include "Equipment.h"
#include "Lock.h"
#include "ModelConfig.h"
#include "OPCInfo.h"
#include "TemplateElement.h"

// KIT
#include <DevIO.h>
#include <DevIOKit.h>
#include <DevIOKitError.h>
#include <DevIOKitTrace.h>
#include <DevIoKitTime.h>
//BOOST
#include <boost/property_tree/ptree.hpp>
#include <boost/regex.hpp>
#include <boost/shared_array.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/crc.hpp>
#include <boost/asio/ip/address.hpp>

#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <set>
#include <list>
#include <future>
#include <vector>
#include <memory>
#include <iostream>
#include <direct.h>
#include <future>

namespace DevIO { namespace SiaServer {

	class EventSend;
	class EventTimer;
	class EventAcknowledgement;

	struct FrameInfo {
		FrameInfo() {}
		std::string receiver;
		std::string pref;
		std::string acct;
		std::string sequence;
	};

	class SiaServer
	{
		public:
			enum SIASERVER_TRACE_LEVELS
			{
				SIASERVER_TRACE_MESSAGES = 0
			};

			struct FieldDesc {
				FieldDesc() : id(0), type(0), isKey(false) {}
				FieldDesc(int i, USHORT t, bool k) : id(i), type(t), isKey(k) {}

				int id;
				USHORT type;
				bool isKey;
			};

			typedef std::unordered_map<std::string, Equipment::Ptr> EquipmentMap;
			typedef std::map<ULONG, Data::Ptr> DataMap; // Doit être ordonné
			typedef std::unordered_map<std::string, ULONG> IndexMap;
			typedef std::list<Event::Ptr> EventQueue;
			typedef std::vector<boost::shared_ptr<DevIO::kit::Thread> > ThreadPool;
			typedef std::unordered_set<std::string> IgnoredSet;
			typedef std::map<std::string, FieldDesc> DataToFieldMap;
			typedef std::vector<std::pair<std::string, std::string>> FrameElements;
			typedef std::map<DWORD, std::string> ErrorMessageCacheMap;
			typedef std::queue<Action::Ptr> ActionQueue;

			struct Ignore {
				Ignore() {}
				Ignore(const std::string& n, const std::string& p) : name(n), path(p) {}
				boost::regex name;
				boost::regex path;
			};
			typedef std::list<Ignore> IgnoredDataList;

			struct AsyncJob {
				AsyncJob() {}
				EventQueue delayedPublish;
				std::future<int> status;
				OPCInfoListMap opcValueList;
			};
			typedef std::list<AsyncJob> AsyncJobList;

			SiaServer();

			int initServer(OPCINIT& sInit);
			int startServer();
			int stopServer();
			int removeVar(OPCINFOVAR& sInfoVar);
			int createVar(OPCINFOVAR& sInfoVar, ULONG& pulIndInfoVar);
			int endCreateVars();
			int writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice);
			int writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName);

			static SiaServer & global(){ return *pServer; }
			std::string server() const { return m_server; }
			std::string backupAddress() const { return m_backupAddress; }
			int ackTimeout() { return m_ackTimeout; }
			int maxRetry() { return m_maxRetry; }
			int maxFrameForBackup() { return m_maxFrameForBackup; }
			int backupFrameCounter() { return m_backupFrameCounter; }
			void resetBackupFrameCounter() { ScopedLock sl(m_backupCounterMutex); m_backupFrameCounter = 0; }
			void incrementBackupFrameCounter()
			{
				ScopedLock sl(m_backupCounterMutex);
				++m_backupFrameCounter;
				if (m_backupFrameCounter >= m_maxFrameForBackup)
					m_backupFrameCounter = 0;
			}


			int getDataParameters(lua_State* L);

			void logFunction(char* message);
			void logMessage(const std::string& message);

			std::string siaReplace(const std::string& frame);
			void cleanPath(OPCINFOVAR& sInfoVar, std::string& equipmentName, std::string& dataName, std::string& cleanPath, bool& ignore);
			void registerData(Data::Ptr prop);
			void queueDelayed(Event::Ptr evnt);
			void pushData(Data* prop, bool noEvents);
			void sendFrame(const std::string& frame);
			void sendFrameToBackup(const std::string& frame);
			void send(AsyncJobList& asyncJobList);
			void send(const std::string& data, FrameInfo& frameInfo);
			bool executeDelayed(AsyncJobList& asyncJobList, bool sync = false);
			unsigned short crc16(const std::string& data);
			ULONG allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar);	
			DWORD sendSiaFrames(LPVOID unused);
			DWORD receiveSiaFrames(LPVOID unused);
			Data::Ptr getData(ULONG index);
			
			ModelConfig::Ptr connectedModel() const { return m_connectedModel; }
			EventManager eventManager;
			Equipment::Ptr m_serverEquipment;
			static unsigned __int64 filetimeToTimetMs(const FILETIME& ft);
			static ErrorMessageCacheMap errorMessageCache;
			static DevIOMutex errorMessageCacheMutex;

			void startAction(Action * pAction);
			void processEvent(const EventTimer & event);
			void processEvent(const EventAcknowledgement & evnt);
			void timerTimeout(const DevIOTimerEvent & event);
			void startNextAction();

			void startTimer(unsigned long delay = 0);
			void restartTimer();
			void stopTimer();

			ModelConfig::Ptr selectModel(const std::string &name, const std::string &equipementName) const;
		private:
			std::string prepareDate(const ModelConfig* model, const Equipment& eq, OPCInfo& opcInfo);
			std::string prepareNowSia();
			std::string prepareTimestampSia(OPCInfo& opcInfo);
			std::string getServerName();
			std::string getServerVersion();
			std::string getValue(const ModelConfig* model, const Equipment& eq, int position, OPCInfo& opcInfo);
			std::string getValue(const ModelConfig* model, const Equipment& eq, int position, OPCInfo& opcInfo, boost::regex const& re, std::string const& format, int count);
			std::string formatErrorMessage(DWORD error);
			std::string alarmMessage(sol::table& parameters, FrameInfo& frameInfo);
			std::string pollingMessage(sol::table& parameters, FrameInfo& frameInfo);
			void replaceAll(std::string& str, const std::string& from, const std::string& to);
			void replace(const ModelConfig* model, std::string& strToReplace, const Equipment& eq, OPCInfo& opcInfo);
			void executeScript(ModelConfig::Ptr modelConfig, OPCInfoList opcInfo);
			static void luaPrint(std::string const& str);
			int asyncPush(AsyncJobList::iterator ii);
			bool parseConfigFile(const std::string& file);
			bool parseModel(ModelConfig& model, const boost::property_tree::ptree& m, bool one = false);
			bool parseIgnoredRW(IgnoredSet& ignored, const boost::property_tree::ptree& e);
			bool parseIgnoredData(const boost::property_tree::ptree& e);
			bool getAdrrInfo(sockaddr_in& sockAddr, const std::string& serverAddress);
			bool getPrincipalAdrr();
			bool getBackupAdrr();
			bool bindOnPort();
			
			// file path
			std::string m_pathBin;
			std::string m_pathBase;
			std::string m_pathConfigFile;
			// logs
			time_t m_logTime;
			FILE* m_logFile;
			size_t m_logMessageCount;
			size_t m_logFileCount;
			size_t m_logBufferSize;
			bool m_logBufferFlush;
			boost::shared_array<char> m_logBuffer;
			std::string m_logDirectory;
			int m_logLevel;
			SRWLOCK m_srwLock;
			// data index
			IndexMap m_indexMap;
			//	OPC
			OPCINIT m_initStructure;
			std::future<int> m_initFuture;
			// SIA param
			std::string m_server;
			std::string m_encryptionKey;
			std::string m_serverName;
			std::string m_serverVersion;
			std::string m_backupAddress;
			std::string m_address;
			int m_listenPort;
			int m_maxFrameForBackup;
			int m_backupFrameCounter;
			int m_ackTimeout;
			int m_maxRetry;
			unsigned short m_sequence;
			unsigned short m_port;
			sockaddr_in m_backup;
			sockaddr_in m_principal;
			sockaddr_in m_listener;

			int m_maxValuesPerMessage;			
			DataMap m_infovarMap;		
			EventQueue m_delayedPublish;
			EquipmentMap m_oldEquipments;
			Mutex m_registerMutex;
			Mutex m_varListMutex;
			Mutex m_delayedWriteMutex;
			Mutex m_sequenceMutex;
			Mutex m_backupCounterMutex;
					
			int m_pushPeriod;
			bool m_stopThreads;
			bool m_stopServer;
			bool m_hasPublishingManager;	
			static SiaServer * pServer;		///< Objet statique principal		
			std::map<std::string, std::list<ModelConfig::Ptr>> m_modelConfigList;
			IgnoredDataList m_ignoredDataList;	
			ModelConfig::Ptr m_connectedModel;
			ModelConfig::Ptr m_closingModel;
			ThreadPool m_threadPool;

			struct BlocContext {
				BlocContext() : started(false) {}

				bool started;
				std::string equipmentName;
				std::string blocName;
				EventQueue queue;
			};
			BlocContext* getBlocContext();
			static DWORD m_allocBlocContext;

			SOCKET m_siaSocket;

			DevIOTimer * m_timer;
			ActionQueue m_actions;
	};
}}
#endif
