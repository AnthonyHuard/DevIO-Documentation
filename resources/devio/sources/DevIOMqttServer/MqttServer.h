//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mopcs_MqttServer_h_
#define _mopcs_MqttServer_h_

#pragma warning(disable:4275 4091 4101)

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>

#include "MqttCallback.h"
#include "EventManager.h"
#include "Equipment.h"
#include "Data.h"
#include "Lock.h"
#include "OPCInfo.h"
#include "TemplateElement.h"
#include "ModelConfig.h"

#include <DevIOKitError.h>
#include <DevIOKitTrace.h>

//BOOST
#include <boost/property_tree/ptree.hpp>
#include <boost/regex.hpp>
#include <boost/shared_array.hpp>

//PAHO-MQTT
#include <mqtt/async_client.h>

// JSON
#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

// LUA
#include <lua.hpp>
#include <sol/sol.hpp>

#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <set>
#include <list>
#include <future>
#include <vector>
#include <memory>

#define URI_SSL "ssl://"
#define URI_TCP "tcp://"
#define URI_WS  "ws://"
#define URI_WSS "wss://"
#define MQTTSERVER_TRACE  8

namespace DevIO { namespace MqttServer {

	class MqttServer
	{
		public:
			struct ci_less
			{
				bool operator() (const std::string & s1, const std::string & s2) const {
					return _stricmp(s1.c_str(), s2.c_str()) < 0;
				}
			};
			typedef std::map<std::string, Equipment::Ptr, ci_less> EquipmentMap;
			typedef std::map<ULONG, Data::Ptr> DataMap; // Doit être ordonné
			typedef std::map<std::string, ULONG, ci_less> IndexMap;
			typedef std::list<Event::Ptr> EventQueue;
			typedef std::vector<boost::shared_ptr<DevIO::kit::Thread> > ThreadPool;
			typedef std::set<std::string, ci_less> IgnoredSet;
			typedef std::map<std::string, FieldDesc> DataToFieldMap;

			struct IncomingValue {
				bool fromMessage;
				std::string path;
			};
			typedef std::map<std::string, IncomingValue> IncomingValueList;

			struct Topic {
				typedef std::shared_ptr<Topic> Ptr;
				enum Type { Unknown, Commands, Discovery };
				Topic(const std::string& n = "") : name(n), type(Unknown) {}
				Topic(const std::string& n, Type t ,int q, bool upd) : name(n), type(t), qos(q), noUpdate(!upd) {}
				std::string name;
				Type type;
				int qos;
				IncomingValueList values;
				TemplateElement topicTemplate;
				sol::state lua;
				std::string luaScript;
				bool noUpdate;
			};
			typedef std::vector<Topic::Ptr> TopicsList;

			struct Ignore {
				Ignore() {}
				Ignore(const std::string& n, const std::string& p) : name(n), path(p) {}
				boost::regex name;
				boost::regex path;
			};
			typedef std::list<Ignore> IgnoredDataList;

			struct Message {
				Message() {}
				Message(const std::string& m, const std::string& t, int q) : s_message(m), topic(t), qos(q) {}

				std::string s_message;
				std::string topic;
				int qos;
			};

			struct AsyncJob {
				AsyncJob() {}
				EventQueue delayedPublish;
				std::future<int> status;
				OPCInfoListMap opcValueList;
				std::list<Message> messages;
			};
			typedef std::list<AsyncJob> AsyncJobList;

			MqttServer();

			int initServer(OPCINIT& sInit);
			int startServer();
			int stopServer();
			int removeVar(OPCINFOVAR& sInfoVar);
			int createVar(OPCINFOVAR& sInfoVar, ULONG& pulIndInfoVar);
			int endCreateVars();
			int writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice);
			int writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName);

			static MqttServer & global()
				{ return *pServer; }
			std::string server() const { return m_server; }

			static void log_function(enum MQTTASYNC_TRACE_LEVELS level, char* message);
			void logFunction(enum MQTTASYNC_TRACE_LEVELS level, char* message);
			void logMessage(enum MQTTASYNC_TRACE_LEVELS level, const std::string& message);

			void registerNewEquipments();
			void cleanPath(OPCINFOVAR& sInfoVar, std::string& equipmentName, std::string& dataName, std::string& cleanPath, bool& ignore);
			void registerData(Data::Ptr prop);
			void unregisterData(Data::Ptr data);
			void queueDelayedPublish(Event::Ptr evnt);
			void pushData(Data* prop, bool noEvents);
			void publish(Message& message);
			void subscribe();
			void subscribe(const std::string& topic, int qos);
			void publish(AsyncJobList& asyncJobList);
			void arrivedMessage(std::string& data, const std::string& topic, int& msgid, int& qos);
			bool executeDelayedPublish(AsyncJobList& asyncJobList, bool sync = false);
			int initializeMQTTOpcAsync();
			int connectMQTTOpcAsync();
			void onMqttFailure(const mqtt::token& token);
			ULONG allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar);
			
			DWORD pushAllDatas(LPVOID unused);
			Data::Ptr getData(ULONG index);
			
			
			const std::string & brokerAddress() { return m_brokerAddress; }
			TopicsList& subTopics() { return m_subTopics; }
			TopicsList& callSubTopics() { return m_callSubTopics; }
			//ModelConfig& equipmentModel(const std::string& name) { return m_modelConfig[name]; }
			bool cleanSession() { return m_cleanSession; }
			void setValue(const std::string& eq, const std::string& n, json_spirit::mValue& v, int& ot, int& t, USHORT& s, FILETIME& ft, BOOL h);
			json_spirit::mValue getValue(const ModelConfig* model, const Equipment& eq, int i, OPCInfo& opcInfo);
			json_spirit::mValue getValue(const ModelConfig* model, const Equipment& eq, OPCInfo& opcInfo, TemplateElement const& element, bool name);
			json_spirit::mValue getValue(const ModelConfig* model, const Equipment& eq, int i, OPCInfo& opcInfo, boost::regex const& re, std::string const& format, int count);
			bool writeData(std::string const& equipmentName, sol::table& table, bool noUpdate);
			bool writeData(std::string const& equipmentName, std::string const& blocName, sol::table& table, bool writeState, bool noUpdate);
			sol::table enumerateEquipments(sol::this_state s);
			sol::table enumerateDataForEquipment(sol::this_state s, std::string const& equipment);

			static void luaPrint(std::string const& str);

			static DataToFieldMap::const_iterator parseStringInterpolation(std::string& value, std::string& pattern, std::string& format, int& number, std::string const& field = "");			bool parseMessageTemplate(TemplateElement& messageTemplate, const std::string& model);
			bool parseMessageTemplate(TemplateElement& messageTemplate, json_spirit::mValue& model);
			static bool parseMessageTemplate(TemplateElement& element, json_spirit::mValue& model, const std::string& name);
			static bool parseMessageTemplate(TemplateElement& element, json_spirit::mObject& model);
			static bool parseMessageTemplate(TemplateElement& element, json_spirit::mArray& model);

			ModelConfig::Ptr connectedModel() const { return m_connectedModel; }

			ModelConfig::Ptr selectModel(const std::string &name, const std::string &equipementName, const std::string &parameters) const;
			ModelConfig::Ptr selectModel(const std::string &name, const std::string &equipementName, const std::string &parameters, std::string& filterValue) const;

			EventManager eventManager;
			Equipment::Ptr m_serverEquipment;

			static std::string mValueToString(const json_spirit::mValue& v);
			static unsigned __int64 filetimeToTimetMs(const FILETIME& ft);

			__int64 messageId() { return InterlockedIncrement64(&m_messageId); }

		private:

			//parse function
			bool parseConfigFile(const std::string& file);
			bool parseModel(ModelConfig& model, const boost::property_tree::ptree& m, bool one = false);
			bool parseSubscribedTopics(TopicsList& subTopics, const boost::property_tree::ptree& e);
			bool parseIgnoredRW(IgnoredSet& ignored, const boost::property_tree::ptree& e);
			bool parseIgnoredData(const boost::property_tree::ptree& e);
			bool setPubMessageFormat(ModelConfig& model, const std::string& subMessageFormat);

			std::string prepareDate(const ModelConfig* model, const Equipment& eq, OPCInfo& opcInfo);
			void replaceAll(std::string& str, const std::string& from, const std::string& to);
			void replace(const ModelConfig* model, std::string& strToReplace, const Equipment& eq, OPCInfo& opcInfo);
			typedef std::map<std::string, std::vector<json_spirit::mValue>> TopicValueMap;
			static bool parseTopic(const TemplateElement& tmpl, json_spirit::mValue& val, TopicValueMap& values);
			static bool parseTopic(const TemplateElement& tmpl, json_spirit::mObject& obj, TopicValueMap& values);
			static bool parseTopic(const TemplateElement& tmpl, json_spirit::mArray& arr, TopicValueMap& values);
			void decodeReceivedMessage(json_spirit::mObject& dataObj, std::string& equipmentName, std::string& blocName, bool& write, json_spirit::mArray& dataArray);
			void decodeReceivedMessage(const IncomingValueList& values, const std::string& topic, json_spirit::mObject& dataObj, std::string& equipmentName, std::string& blocName, bool& write, json_spirit::mArray& dataArray);
			void processReceivedMessage(sol::state& lua, const std::string& script, const std::string& topic, json_spirit::mObject& dataObj);
			void sendACK(const std::string& msg, int& msgid, int& qos);
			std::string getServerName();
			std::string getServerVersion();
			const Topic::Ptr getTopic(const std::string& topic);
			bool getRequestParam(json_spirit::mObject& dataObj, std::string& equipmentName, std::string& replyTopic, bool& read, std::string& blocName, std::string& dataName);
			int asyncPush(AsyncJobList::iterator ii);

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
			std::string m_endpoint;

			// data index
			IndexMap m_indexMap;
			//ULONG m_lastIndex;

			//	OPC
			OPCINIT m_initStructure;
			std::future<int> m_initFuture;
			
			//MQTT 
			mqtt::async_client *m_mqttClient;
			mqtt::connect_options_ptr m_connOptsPtr;
			MqttCallback::Ptr m_cb;
			subscribe_listener::Ptr m_cbSubListener;

			// MQTT client param
			std::string m_user;
			std::string m_pwd;
			std::string m_certStore;
			std::string m_CACertificate;
			std::string m_ClientCertificate;
			std::string m_ClientPrivateKey;
			std::string m_ClientPrivateKeyPassword;
			std::string m_server;
			std::string m_brokerAddress;
			int m_minInterval;
			int m_maxInterval;
			int m_keepaliveInterval;
			bool m_cleanSession;
			bool m_ack;
			
			int m_connectTimeout;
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
			static MqttServer * pServer;		///< Objet statique principal		
			std::map<std::string, std::list<ModelConfig::Ptr>> m_modelConfigList;
			IgnoredDataList m_ignoredDataList;
			TopicsList m_subTopics;
			TopicsList m_callSubTopics;
			//OPCInfoMap m_opcValueMap;

			//AsyncJobList m_asyncJobList;

			std::string m_luaConnectScript;
			std::unique_ptr<sol::state> m_luaState;
			std::map <std::string, std::string> m_luaConnectScriptParameters;

			std::string m_lastWillTopic;
			int m_lastWillQos;
			std::string m_lastWillMessage;

			ModelConfig::Ptr m_connectedModel;
			ModelConfig::Ptr m_closingModel;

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

			__int64 m_messageId;
	};
}}
#endif
