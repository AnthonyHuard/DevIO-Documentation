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

#ifndef _mluas_LuaServer_h_
#define _mluas_LuaServer_h_

#pragma warning(disable:4091 4101 4251 4275 4503 4996)

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>

#include "EventManager.h"
#include "Equipment.h"
#include "Data.h"
#include "Lock.h"
#include "OPCInfo.h"
#include "ScriptConfig.h"

//DevIO KIT
#include <DevIOKitError.h>
#include <DevIOKitTrace.h>
#include <DevIOKitParameter.h>

//BOOST
#include <boost/property_tree/xml_parser.hpp>
#include <boost/property_tree/ptree.hpp>
#include <boost/regex.hpp>
#include <boost/shared_array.hpp>
#include <boost/foreach.hpp>

// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

// LUA
#include <lua.hpp>
#include <sol/sol.hpp>

#include <future>
#include <chrono>
#include <filesystem>

namespace DevIO { namespace LuaServer {

	class LuaServer
	{
		public:	
	
			typedef std::unordered_map<std::string, ULONG> IndexMap;
			typedef std::list<Event::Ptr> EventQueue;
			typedef std::vector<boost::shared_ptr<DevIO::kit::Thread> > ThreadPool;
			typedef std::unordered_map<std::string, Equipment::Ptr> EquipmentMap;
			typedef std::map<ULONG, Data::Ptr> DataMap;
			typedef std::vector<ScriptConfig::Ptr> ScriptConfigList;
			typedef std::vector<std::pair<std::string, json_spirit::mValue>> WriteValues;

			LuaServer();

			struct AsyncJob {
				AsyncJob() {}
				EventQueue delayedPublish;
				std::future<int> status;
				OPCInfoListMap opcValueList;
			};
			typedef std::list<AsyncJob> AsyncJobList;

			int initServer(OPCINIT& sInit);
			int startServer();
			int stopServer();
			int removeVar(OPCINFOVAR& sInfoVar);
			int createVar(OPCINFOVAR& sInfoVar, ULONG& pulIndInfoVar);
			int endCreateVars();
			int writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice);
			int writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName);

			bool writeData(std::string const& equipmentName, std::string const& blocName, WriteValues& table, bool writeState, bool noUpdate);
			bool executeDelayedScripts(AsyncJobList& asyncJobList, bool sync = false);
			void cleanPath(OPCINFOVAR& sInfoVar, std::string& equipmentName, std::string& dataName, std::string& blocName);
			void ignoreData(const std::string& parameters, std::string& equipmentName, const std::string& dataName, bool& ignore);
			void pushData(Data* data, bool noEvents);
			void enumerateEquipmentForRole(std::string const& groupOption, std::string const& groupValue, std::string const& roleOption, std::string const& roleValue, std::string& equipmentName);

			void registerNewEquipments();
			void registerData(Data::Ptr data);
			void queueDelayed(Event::Ptr evnt);
			void log_function(const std::string& message);
			
			static LuaServer & global() { return *pServer;}
			std::string server() const { return m_server; }

			static unsigned __int64 filetimeToTimetMs(const FILETIME& ft);

			Variables& variables() { return m_variables; }

			EventManager eventManager;
			Equipment::Ptr m_serverEquipment;
			Data::Ptr getData(ULONG index);
			DWORD pushAllDatas(LPVOID unused);
			DWORD checkConfigFileUpdate(LPVOID unused);
		

		private:
			void logFunction(const char * message);
			static void luaPrint(std::string const& str);
			void executeScripts(AsyncJobList& asyncJobList);
			void executeScript(ScriptConfig::Ptr scriptConfig, OPCInfoList opcInfo);
			void clearDataScripts();
			void enumerateScriptsOfData(std::vector<std::shared_ptr<ScriptConfig>>& dataScripts, const std::string& equipmentName, const std::string& dataName);
			void enumerateEquipmentForData(std::vector<std::string>& equipmenstName, const std::string& dataName);
			
			bool parseConfigFile(const std::string& file, bool fileUpdate = false);
			bool enumerateEquipmentForRole(DevIOParameters& luaParameters, std::string const& roleValue, std::string& groupValue, std::string& equipmentName);
			bool parseScript(const boost::property_tree::ptree& e);
			bool parseScriptUpdate(const boost::property_tree::ptree& e);

			int asyncPush(AsyncJobList::iterator ii);
			time_t fileWriteTime(HANDLE hConfigFile);
			
			ULONG allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar);
			static LuaServer * pServer;		///< Objet statique principal	
			
			ScriptConfigList& scripts() { return m_scripts; }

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

			// server
			bool m_stopThreads; 
			bool m_hasPublishingManager;
			int m_pushPeriod;
			std::string m_server;
			ThreadPool m_threadPool;

			//	OPC
			OPCINIT m_initStructure;
			std::future<int> m_initFuture;

			// data index
			IndexMap m_indexMap;
			Variables m_variables;

			Mutex m_varListMutex;
			DataMap m_infovarMap;
			Mutex m_delayedWriteMutex;
			EventQueue m_delayedPublish;
			Mutex m_registerMutex;
			EquipmentMap m_newEquipments;
			EquipmentMap m_oldEquipments;

			// file path
			std::string m_pathBin;
			std::string m_pathBase;
			std::string m_pathConfigFile;
			HANDLE m_hConfigFile;
			time_t m_lastWriteTime;

			ScriptConfigList m_scripts;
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

