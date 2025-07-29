//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mevths_EventHubServer_h_
#define _mevths_EventHubServer_h_

#pragma warning(disable:4275 4091 4101)

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>

#include "EventHubCallback.h"
#include "EventManager.h"
#include "Equipment.h"
#include "Data.h"
#include "Lock.h"
#include "TemplateElement.h"
#include "ModelConfig.h"
#include "OPCInfo.h"

#include <DevIOKitError.h>
#include <DevIOKitTrace.h>

//BOOST
#include <boost/property_tree/ptree.hpp>
#include <boost/regex.hpp>
#include <boost/shared_array.hpp>

// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

// GCROOT
#include <gcroot.h>
#include <msclr\marshal_cppstd.h>

// LUA
#include <lua.hpp>
#include <lstate.h>

#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <set>
#include <list>
#include <vector>
#include <memory>
#include <msclr/lock.h>
#include <sys/timeb.h>

using namespace System;
using namespace System::Threading::Tasks;
using namespace System::Collections::Generic;
using namespace Microsoft::Azure::EventHubs;
using namespace Microsoft::Azure::EventHubs::Processor;

namespace DevIO { namespace EventHubServer {

	class EventHubServer
	{
	public:
		enum EVTHUBSERVER_TRACE_LEVELS
		{
			EVTHUBSERVER_TRACE_START_MESSAGES = 0,
			EVTHUBSERVER_TRACE_FULL_MESSAGES,
		};

		typedef std::unordered_map<std::string, Equipment::Ptr> EquipmentMap;
		typedef std::map<ULONG, Data::Ptr> DataMap; // Doit être ordonné
		typedef std::unordered_map<std::string, ULONG> IndexMap;
		typedef std::list<Event::Ptr> EventQueue;
		typedef std::vector<boost::shared_ptr<DevIO::kit::Thread> > ThreadPool;
		typedef std::unordered_set<std::string> IgnoredSet;
		typedef Collections::Generic::Dictionary<String^, EventHubClient^> EventHubClientMap;
		typedef std::unordered_set<std::string> IgnoredEquipments;

		struct IncomingValue {
			bool fromMessage;
			std::string path;
		};
		typedef std::map<std::string, IncomingValue> IncomingValueList;

		struct Ignore {
			Ignore() {}
			Ignore(const std::string& n, const std::string& p) : name(n), path(p) {}
			boost::regex name;
			boost::regex path;
		};
		typedef std::list<Ignore> IgnoredDataList;

		struct EventHubMessage {
			EventHubMessage() {}
			EventHubMessage(const std::string& m, const std::string& e) : s_message(m), s_eventHubName(e) {}
			std::string s_message;
			std::string s_eventHubName;
		};

		struct AsyncJob {
			AsyncJob() {}
			EventQueue delayedPublish;
			int status;
			OPCInfoListMap opcValueList;
			std::list<EventHubMessage> messages;
		};
		typedef std::list<AsyncJob> AsyncJobList;

		struct LuaStateDeleter { void operator()(lua_State* L) { lua_close(L); } };
		struct ScriptMessage {
			ScriptMessage() {}
			std::string luaScript;
			std::unique_ptr<lua_State, LuaStateDeleter> luaState;
		};

		EventHubServer();

		int initServer(OPCINIT& sInit);
		int startServer();
		int stopServer();
		int removeVar(OPCINFOVAR& sInfoVar);
		int createVar(OPCINFOVAR& sInfoVar, ULONG& pulIndInfoVar);
		int endCreateVars();
		int writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice);
		int writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName);

		static EventHubServer & global()
		{
			return *pServer;
		}
		std::string server() const { return m_server; }

		void logFunction(char* message);
		void logMessage(const std::string& message);
		void registerNewEquipments();
		void cleanPath(OPCINFOVAR& sInfoVar, std::string& equipmentName, std::string& dataName, std::string& cleanPath, bool& ignore);
		void registerData(Data::Ptr data);
		void unRegisterData(Data::Ptr data);
		void queueDelayedPublish(Event::Ptr evnt);
		void pushData(Data* prop, bool noEvents);
		void publish(AsyncJobList& asyncJobList);
		void removeDevice(const std::string& deviceId);

		void receivedMessage(std::string& data, std::string& deviceId);

		bool executeDelayedPublish(AsyncJobList& asyncJobList, bool sync = false);
		bool parseMessageTemplate(TemplateElement& messageTemplate, const std::string& model);
		bool parseMessageTemplate(TemplateElement& messageTemplate, json_spirit::mValue& model);
		static bool parseMessageTemplate(TemplateElement& element, json_spirit::mValue& model, const std::string& name);
		static bool parseMessageTemplate(TemplateElement& element, json_spirit::mObject& model);
		static bool parseMessageTemplate(TemplateElement& element, json_spirit::mArray& model);
		static std::string mValueToString(const json_spirit::mValue& v);

		void processReceivedMessage(lua_State* L, const std::string& script, json_spirit::mObject& dataObj);
		ULONG allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar);
		DWORD pushAllDatas(LPVOID unused);
		
		Data::Ptr getData(ULONG index);

		ScriptMessage& scriptMessage() { return m_scriptMessage; }
		IgnoredEquipments& ignoredEquipments() { return m_ignoredEquipments; }
		gcroot<EventHubClientMap^>% eventHubClient() { return m_eventHubClientMap; }
		json_spirit::mValue getValue(const ModelConfig* model, const Equipment& eq, int i, OPCInfo& opcInfo);

		std::string eventHubName() { return m_eventHubName; }

		typedef std::vector<std::pair<std::string, json_spirit::mValue>> WriteValues;
		bool writeData(std::string const& equipmentName, std::string const& blocName, WriteValues& table, bool writeState, bool noUpdate);

		ModelConfig::Ptr selectModel(const std::string &name, const std::string &equipementName, const std::string &parameters) const;
		StorageConfig::Ptr selectStorage(const std::string &equipementName) const;

		EventManager eventManager;
		Equipment::Ptr m_serverEquipment;

		static int luaPrint(lua_State* L);
		static unsigned __int64 filetimeToTimetMs(const FILETIME& ft);

	private:

		//parse function
		bool parseConfigFile(const std::string& file);
		bool parseModel(ModelConfig& model, const boost::property_tree::ptree& m, bool one = false);
		bool parseEventHubToDevice(ScriptMessage& scriptMessage, const boost::property_tree::ptree& e);
		bool parseIgnoredData(const boost::property_tree::ptree& e);
		bool parseEventHubStorage(StorageConfig &storage, const boost::property_tree::ptree& e);
		bool parseIgnoredEquipment(const boost::property_tree::ptree& e);
		bool setdteMessageFormat(ModelConfig& model, const std::string& dtcMessageFormat);

		std::string prepareDate(const ModelConfig* model, const Equipment& eq, OPCInfo& opcInfo);
		std::string getServerName();
		std::string getServerVersion();
		void replaceAll(std::string& str, const std::string& from, const std::string& to);
		void replace(const ModelConfig* model, std::string& strToReplace, const Equipment& eq, OPCInfo& opcInfo);
		Task<int>^ asyncPush(AsyncJobList::iterator ii);

		int createFromConnectionString(const std::string& eventHubName);
		void createEventProcessorHost(StorageConfig::Ptr storageConfig, Equipment& equipment);
		void closeEventHubClients();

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

		// data index
		IndexMap m_indexMap;

		//	OPC
		OPCINIT m_initStructure;
		int m_initFuture;

		// xml file data
		std::string m_server;
		std::string m_eventHubsNamespace;
		std::string m_eventHubName;
		std::string m_eventHubConnectionString;
		std::string m_storageConnectionString;
		std::string m_storageContainerName;
		int m_maxValuesPerMessage;

		Mutex m_varListMutex;
		DataMap m_infovarMap;
		Mutex m_delayedWriteMutex;
		EventQueue m_delayedPublish;
		Mutex m_registerMutex;
		EquipmentMap m_newEquipments;
		EquipmentMap m_oldEquipments;

		ThreadPool m_threadPool;
		bool m_stopThreads;
		bool m_hasPublishingManager;
		int m_pushPeriod;
		static EventHubServer * pServer;		///< Objet statique principal		
		std::map<std::string, std::list<ModelConfig::Ptr>> m_modelConfigList;
		std::map<std::string, StorageConfig::Ptr> m_storageConfigList;
		IgnoredDataList m_ignoredDataList;
		IgnoredEquipments m_ignoredEquipments;

		ScriptMessage m_scriptMessage;
		gcroot<EventHubClientMap^> m_eventHubClientMap;

		std::string m_serverName;
		std::string m_serverVersion;

		struct BlocContext {
			BlocContext() : started(false) {}

			bool started;
			std::string equipmentName;
			std::string blocName;
			EventQueue queue;
		};
		BlocContext* getBlocContext();
		static DWORD m_allocBlocContext;
	};

}}
#endif

