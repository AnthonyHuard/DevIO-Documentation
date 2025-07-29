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

#ifndef _mopcs_IoTHubServer_h_
#define _mopcs_IoTHubServer_h_

#pragma warning(disable:4267 4275 4091 4101)

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>

#include "EventManager.h"
#include "Equipment.h"
#include "TemplateElement.h"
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

// LUA
#include <lua.hpp>

#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <set>
#include <list>
#include <vector>
#include <memory>
#include <msclr/lock.h>
#include <sys/timeb.h>

#include <gcroot.h>
#include <msclr\marshal_cppstd.h>

// transport type
#define TRANSPORT_TYPE_AMQP "Amqp"
#define TRANSPORT_TYPE_AMQP_WS "Amqp_ws"
#define TRANSPORT_TYPE_AMQP_TCP "Amqp_tcp"
#define TRANSPORT_TYPE_MQTT "Mqtt"
#define TRANSPORT_TYPE_MQTT_WS "Mqtt_ws"
#define TRANSPORT_TYPE_MQTT_TCP "Mqtt_tcp"
#define TRANSPORT_TYPE_HTTP "Http1"

// store location
#define CURRENT_USER  "CurrentUser"
#define LOCAL_MACHINE "LocalMachine"

using namespace System;
using namespace System::Threading::Tasks;
using namespace Microsoft::Azure::Devices::Client;
using namespace Microsoft::Azure::Devices::Client::Transport;
using namespace System::Security::Cryptography;
using namespace System::Security::Cryptography::X509Certificates;

namespace DevIO { namespace IoTHubServer {

	ref class IoTHubCallback;
	class IoTHubServer
	{
		public:
			enum IOTHUBSERVER_TRACE_LEVELS
			{
				IOTHUBSERVER_TRACE_START_MESSAGES = 1,
				IOTHUBSERVER_TRACE_FULL_MESSAGES,
				IOTHUBSERVER_TRACE_LOCK_MESSAGES,
				IOTHUBSERVER_TRACE_INFO_MESSAGES,
				IOTHUBSERVER_TRACE_ALL,
			};

			typedef std::unordered_map<std::string, Equipment::Ptr> EquipmentMap;
			typedef std::map<ULONG, Data::Ptr> DataMap; // Doit être ordonné
			typedef std::unordered_map<std::string, ULONG> IndexMap;
			typedef std::list<Event::Ptr> EventQueue;
			typedef std::vector<boost::shared_ptr<DevIO::kit::Thread> > ThreadPool;
			typedef std::unordered_set<std::string> IgnoredSet;
			typedef Collections::Generic::Dictionary<String^, IoTHubCallback^> DeviceClientMap;
			typedef std::unordered_set<std::string> IgnoredEquipments;
			typedef std::map<std::string, FieldDesc> DataToFieldMap;
			typedef std::map<std::string, std::string> MessageProperties;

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

			struct RegisterDPS {
				RegisterDPS() {}
				RegisterDPS(const std::string& i, const std::string& u, const std::string& s) : idScope(i), serviceUri(u), enrollmentGroupSharedAccessKey(s) {}
				std::string idScope;
				std::string serviceUri;
				std::string enrollmentGroupSharedAccessKey;
			};

			struct iothubMessage {
				iothubMessage() {}
				iothubMessage(const std::string& m, const std::string& d, MessageProperties& s) : s_message(m), s_deviceId (d), s_messageProperties(s){}
				std::string s_message;
				std::string s_deviceId;
				MessageProperties s_messageProperties;
			};

			struct AsyncJob {
				AsyncJob() {}
				EventQueue delayedPublish;
				int status;
				OPCInfoListMap opcValueList;
				std::list<iothubMessage> messages;
			};
			typedef std::list<AsyncJob> AsyncJobList;

			struct LuaStateDeleter { void operator()(lua_State* L) { lua_close(L); } };
			struct ScriptMessage {
				std::string luaScript;
				std::unique_ptr<lua_State, LuaStateDeleter> luaState;
			};

			IoTHubServer();

			int initServer(OPCINIT& sInit);
			int startServer();
			int stopServer();
			int removeVar(OPCINFOVAR& sInfoVar);
			int createVar(OPCINFOVAR& sInfoVar, ULONG& pulIndInfoVar);
			int endCreateVars();
			int writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice);
			int writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName);
			int createFromSymmetricKey(const std::string& hostName, const std::string& device_id, const std::string& key);
			int createFromX509Certificate(const std::string& hostName, const std::string& device_id, DeviceAuthenticationWithX509Certificate^ auth);
			void startPushThread();
			X509Certificate2^ loadCertificate(const std::string& device_id);

			static IoTHubServer & global()
			{
				return *pServer;
			}
			std::string server() const { return m_server; }

			std::string getMessageProperty(const ModelConfig* model, const Equipment& eq, const std::string& key, OPCInfo& opcInfo);

			std::string traceMessage(const std::string& data);
			void logFunction(char* message);
			void logMessage(const std::string& message);
			void logMessage(enum IOTHUBSERVER_TRACE_LEVELS level, const std::string& message);
			void registerNewEquipments();
			void registerOldEquipment(const std::string& deviceId);
			void cleanPath(OPCINFOVAR& sInfoVar, std::string& equipmentName, std::string& dataName, std::string& cleanPath, bool& ignore);
			void registerData(Data::Ptr prop);
			void unRegisterData(Data::Ptr prop);
			void pushData(Data* prop, bool noEvents);
			void publish(AsyncJobList& asyncJobList);
			void sendEvent(String^ buffer, String^ deviceId, MessageProperties& messageProperties);
			void transportType(std::string protocol, Microsoft::Azure::Devices::Client::TransportType %Transport_Type);
			void storeLocation(std::string location, StoreLocation %storeLocation);
			void receivedMessage(std::string& data, std::string& deviceId);

			bool queueDelayedPublish(Event::Ptr evnt);
			bool connected();
			bool parseMessageTemplate(TemplateElement& messageTemplate, const std::string& model);
			bool parseMessageTemplate(TemplateElement& messageTemplate, json_spirit::mValue& model);
			bool serverStopped() const { return m_stopServer; }
			bool x509() const { return m_x509; }
			int maxValuesPerMessage() const { return m_maxValuesPerMessage; }

			std::string sharedAccessKey() const { return m_sharedAccessKey; }
			std::string sharedAccessName() const { return m_sharedAccessName; }
			bool bTrueFalse() { return m_bTrueFalse; }

			static DataToFieldMap::const_iterator parseStringInterpolation(std::string const& value, std::string& pattern, std::string& format, int& number);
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
			gcroot<DeviceClientMap^>% deviceClientMap() { return m_deviceClientMap; }
			gcroot<System::Threading::CancellationTokenSource^>% cancellationTokenSource() { return m_cancellationTokenSource; }
			std::string& protocol() { return m_protocol; }
			std::string& dpsProtocol() { return m_dpsProtocol; }
			json_spirit::mValue getValue(const ModelConfig* model, const Equipment& eq, int i, OPCInfo& opcInfo);
			json_spirit::mValue getValue(const ModelConfig* model, const Equipment& eq, int i, OPCInfo& opcInfo, boost::regex const& re, std::string const& format, int count);

			typedef std::vector<std::pair<std::string, json_spirit::mValue>> WriteValues;
			bool writeData(std::string const& equipmentName, std::string const& blocName, WriteValues& table, bool writeState, bool noUpdate);

			ModelConfig::Ptr selectModel(const std::string &name, const std::string &equipementName, const std::string &parameters) const;

			EventManager eventManager;
			Equipment::Ptr m_serverEquipment;

			static int luaPrint(lua_State* L);
			static unsigned __int64 filetimeToTimetMs(const FILETIME& ft);

			void connectedCounter(bool connected);

			void removeDevice(const std::string& deviceId, bool registerEquipment = false);
			ULONG maxRetry() { return m_maxRetry; }

			__int64 messageId() { return InterlockedIncrement64(&m_messageId); }

		private:

			//parse function
			bool parseConfigFile(const std::string& file);
			bool parseModel(ModelConfig& model, const boost::property_tree::ptree& m, bool one = false);
			bool parseCloudToDevice(ScriptMessage& scriptMessage, const boost::property_tree::ptree& e);
			bool parseIgnoredData(const boost::property_tree::ptree& e);
			bool parseIgnoredEquipment(const boost::property_tree::ptree& e);
			bool setdtcMessageFormat(ModelConfig& model, const std::string& dtcMessageFormat);
			bool connected(String^ deviceId);

			std::string prepareDate(const ModelConfig* model, const Equipment& eq, OPCInfo& opcInfo);
			void replaceAll(std::string& str, const std::string& from, const std::string& to);
			void replace(const ModelConfig* model, std::string& strToReplace, const Equipment& eq, OPCInfo& opcInfo);
			void closeDevices();
			
			void createDevice(const std::string& deviceId);
			void parseMessageProperty(ModelConfig& model, const boost::property_tree::ptree& n);
			typedef std::map<std::string, std::vector<json_spirit::mValue>> TopicValueMap;
			std::string getServerName();
			std::string getServerVersion();
			Task<int>^ asyncPush(AsyncJobList::iterator ii);

			bool scriptOverride();

			// file path
			std::string m_pathBin;
			std::string m_pathBase;
			std::string m_pathConfigFile;
			std::string m_pathCACertFile;
			std::string m_pathClientCertFile;
			std::string m_pathClientPrivateKeyFile;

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
			int m_initFuture;

			// xml file data
			std::string m_server;
			std::string m_hostName;
			std::string m_sharedAccessKey;
			std::string m_sharedAccessName;
			std::string m_deviceId;
			std::string m_protocol;
			std::string m_dpsProtocol;
			std::string m_storeLocation;
			int m_maxValuesPerMessage;
			bool m_registerDevices;
			bool m_registerServer;
			bool m_x509;
			bool m_bTrueFalse;

			Mutex m_varListMutex;
			DataMap m_infovarMap;
			Mutex m_registerMutex;
			EquipmentMap m_newEquipments;
			EquipmentMap m_oldEquipments;
			bool m_oldEquipmentModified;

			ThreadPool m_threadPool;
			bool m_stopServer;
			bool m_serverStopped;
			bool m_hasPublishingManager;
			bool m_noRetry;
			bool m_autoReset;
			bool m_subscribeToReceive;
			int m_pushPeriod;
			unsigned int m_retryTimeout;
			ULONG m_maxRetry;
			double m_reconnectPeriod;
			static IoTHubServer * pServer;		///< Objet statique principal
			std::map<std::string, std::list<ModelConfig::Ptr>> m_modelConfigList;
			IgnoredDataList m_ignoredDataList;
			IgnoredEquipments m_ignoredEquipments;
			RegisterDPS m_registerDPS;
			
			std::string m_luaConnectScript;
			std::unique_ptr<lua_State, LuaStateDeleter> m_luaState;
			std::map <std::string, std::string> m_luaConnectScriptParameters;

			ScriptMessage m_scriptMessage;
			gcroot<DeviceClientMap^> m_deviceClientMap;	

			std::string m_serverName;
			std::string m_serverVersion;

			struct BlocContext {
				BlocContext() : started(false), mid(0) {}

				bool started;
				std::string equipmentName;
				std::string blocName;
				EventQueue queue;
				__int64 mid;
			};
			BlocContext* getBlocContext();
			static DWORD m_allocBlocContext;

			Mutex m_connectedCounterMutex;
			ULONG m_connectedCounter;
			gcroot<System::Threading::CancellationTokenSource^> m_cancellationTokenSource;

			__int64 m_messageId;
	};
}}
#endif
