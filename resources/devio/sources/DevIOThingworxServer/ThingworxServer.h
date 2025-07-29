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

#ifndef _tw_ThingworxServer_h_
#define _tw_ThingworxServer_h_

#pragma warning(disable:4275)

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>

#include "EventManager.h"
#include "Property.h"
#include "Lock.h"
#include "Thing.h"

#include <DevIOKitError.h>
#include <DevIOKitTrace.h>

#include "twOSPort.h"
#include "twApi.h"
#include "twThreads.h"

#include <boost/property_tree/ptree.hpp>
#include <boost/regex.hpp>

#include <map>
#include <set>
#include <list>
#include <future>

extern "C" __declspec(dllimport) twConfig * twcfg_pointer;

namespace DevIO { namespace Thingworx {

class ThingworxServer {
public:
	struct DataShapeElement {
		DataShapeElement() {}
		DataShapeElement(const std::string &p, const std::string &f) : pattern(p), format(f), re(p) {}
		std::string pattern;
		std::string format;
		boost::regex re;
	};
	typedef std::list<DataShapeElement> DataShapeElements;
	struct DataShape {
		DataShapeElements elements;
	};
	struct InfoTable {
		InfoTable() {}
		explicit InfoTable(const std::string &p) : pattern(p), re(p) {}
		std::string pattern;
		boost::regex re;
	};
	typedef std::map<std::string, InfoTable> InfoTables;
	typedef std::map<ULONG, Property::Ptr> PropertyMap;
	typedef std::map<ULONG, Thing::Ptr> PropThingMap;
	typedef std::map<std::string, ULONG> IndexMap;
	typedef std::map<std::string, Thing::Ptr> ThingMap;
	typedef std::map<std::string, DataShape> DataShapes;
	typedef std::vector<std::shared_ptr<DevIO::kit::Thread> > ThreadPool;
	struct IgnoreDetails {
		IgnoreDetails() {}
		IgnoreDetails(const std::string& n, const std::string& p) : nameRe(n), pathRe(p) {}
		boost::regex nameRe;
		boost::regex pathRe;
	};
	typedef std::list<IgnoreDetails> IgnoreList;
	typedef std::list<Event::Ptr> EventQueue;

	ThingworxServer();

	int initServer(OPCINIT& sInit);
	int startServer();
	int stopServer();
	int removeVar(OPCINFOVAR& sInfoVar);
	int createVar(OPCINFOVAR& sInfoVar, ULONG& pulIndInfoVar);
	int endCreateVars();
	int writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice);
	int writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName);

	void registerNewThings();
	void registerProperty(Property::Ptr prop);
	void pushData(Property* prop);
	void pushData(std::string const& thingName, std::string const& blocName, std::string const& dataName = std::string(), jsoncons::json const& value = jsoncons::json());
	Property::Ptr getProperty(ULONG index);
	int getDataShapeElementIndex(const std::string& dataShape, const std::string& propertyName);

	static ThingworxServer & global()
	{ return *pServer; }

	EventManager eventManager;

	void cleanPath(std::string const& chemin, std::string const& nomVar, std::string& thingName, std::string& propertyName, std::string& dataShape, std::string& fieldName, std::string& infoTable, bool& ignore, std::string& blocjson, std::string& propjson);
	void cleanPath(OPCINFOVAR& sInfoVar, std::string& thingName, std::string& propertyName, std::string& dataShape, std::string& fieldName, std::string& infoTable, bool& ignore, std::string& blocjson, std::string& propjson) {
		cleanPath((PSZ)sInfoVar.aucChemin, (PSZ)sInfoVar.aucNomVar, thingName, propertyName, dataShape, fieldName, infoTable, ignore, blocjson, propjson);
	}

	static void bindEventHandler(char * entityName, char isBound, void * userdata);
	void bindEventHandler(char * entityName, char isBound);

	static void log_function(enum LogLevel level, const char * timestamp, const char * message);
	void logFunction(enum LogLevel level, const char * timestamp, const char * message);

	std::string server() const { return m_server; }
	std::string baseURL() const { char buffer[50];  return std::string("http://") + m_initStructure.achServerAddress + (m_initStructure.iServerIpPort == 80 ? std::string() : std::string(":") + _itoa(m_initStructure.iServerIpPort, buffer, 10)) + "/Thingworx"; }

	void queueDelayedWrite(Event::Ptr evnt);
	bool executeDelayedWrites(bool sync = false);
	bool hasPublishingManager() const { return m_hasPublishingManager; }

	static int asyncResponseCallback(uint32_t id, enum msgCodeEnum code, char * reason, twInfoTable * content);
	static void synchronizeCallback(char * entityName, twInfoTable* subscriptionInfo, void * userdata);
	void synchronizeCallback(char * entityName, twInfoTable* subscriptionInfo);


	static enum msgCodeEnum browseGroupsCallback(const char* entityName, const char* serviceName, twInfoTable* params, twInfoTable** content, void* userdata)
			{ return static_cast<ThingworxServer*>(userdata)->browseGroupsCallback(entityName, serviceName, params, content); }
	static enum msgCodeEnum getIndustrialThingsCallback(const char* entityName, const char* serviceName, twInfoTable* params, twInfoTable** content, void* userdata)
			{ return static_cast<ThingworxServer*>(userdata)->getIndustrialThingsCallback(entityName, serviceName, params, content); }
	static enum msgCodeEnum browseItemsCallback(const char* entityName, const char* serviceName, twInfoTable* params, twInfoTable** content, void* userdata)
			{ return static_cast<ThingworxServer*>(userdata)->browseItemsCallback(entityName, serviceName, params, content); }
	enum msgCodeEnum browseGroupsCallback(const char* entityName, const char* serviceName, twInfoTable* params, twInfoTable** content);
	enum msgCodeEnum getIndustrialThingsCallback(const char* entityName, const char* serviceName, twInfoTable* params, twInfoTable** content);
	enum msgCodeEnum browseItemsCallback(const char* entityName, const char* serviceName, twInfoTable* params, twInfoTable** content);
	enum msgCodeEnum getDiagnosticDigestCallback(twInfoTable* params, twInfoTable** content);

	std::string getServerName();
	static unsigned __int64 filetimeToTimetMs(const FILETIME& ft);

	void setLogLevel(int level);

protected:
	ULONG allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar);
	ULONG findIndex(OPCINFOVAR& sInfoVar);

	bool parseConfigFile(const std::string& file);
	bool parseBooleanProperty(boost::property_tree::ptree& pt, std::string const& propName, bool& prop);
	bool parseDataShape(const boost::property_tree::ptree& pt);
	bool parseJson(const boost::property_tree::ptree& pt);
	bool parseMetadata(const boost::property_tree::ptree& pt);

	DWORD messageProcessing(LPVOID unused) volatile;
	DWORD taskerProcessing(LPVOID unused) volatile;
	DWORD pushAllProperties(LPVOID unused);

	int initializeTWAsync(OPCINIT& sInit);
	int connectTWAsync();

private:
	static void delFunc(void* item);

	Mutex m_varListMutex;
	PropertyMap m_infovarMap;
	PropThingMap m_thingMap;
	IndexMap m_indexMap;
	ULONG m_lastIndex;
	OPCINIT m_initStructure;

	Mutex m_registerMutex;
	ThingMap m_newThings;
	ThingMap m_oldThings;

	Thing::Ptr m_serverThing;
	FILE* m_logFile;
	size_t m_logMessageCount;
	size_t m_logFileCount;
	std::string m_pathBin;
	std::string m_pathBase;
	std::string m_logDirectory;
	time_t m_logTime;
	std::string m_pathConfigFile;
	std::string m_persistence;
	DataShapes m_dataShapes;
	InfoTables m_infoTables;
	IgnoreList m_ignoreList;
	struct JsonData {
		std::string name;
		boost::regex bloc;
		std::list<std::pair<boost::regex,std::string>> data;
	};
	std::list<JsonData> m_jsonData;
	struct FieldData {
		std::string name;
		ULONG handle;
		ULONG index;
	};
	struct JsonBloc {
		Property::Ptr blocProperty;
		std::map<std::string, FieldData> fields;
	};
	std::map<std::string, JsonBloc> m_jsonBlocs;
	std::map<std::string, std::string> m_jsonDataByThing;

	std::map<boost::regex, std::pair<std::string, std::string>> m_metadataMap;


	// Paramètres de config
	int m_pushPeriod;
	int m_msgThreadCount;
	int m_msgThreadIterations;
	int m_msgThreadPeriod;
	int m_taskerThreadIterations;
	int m_taskerThreadPeriod;
	std::string m_server;
	std::string m_thingPrefix;
	bool m_hasPublishingManager;
	std::string m_serverName;
	ULONG m_serverWatchdogIndex;
	ULONG m_volumeTotalIndex;
	ULONG m_volumeTotal;
	ULONG m_updatesPerSecond;
	std::string m_CACertificate;
	bool m_disableCertValidation;
	bool m_enableTlsHostnameValidation;

	ThreadPool m_threadPool;

	bool m_stopThreads;

	Mutex m_delayedWriteMutex;
	EventQueue m_delayedWrite;

	std::shared_ptr<char[]> m_logBuffer;
	size_t m_logBufferSize;
	bool m_logBufferFlush;
	USHORT m_logLevel;

	std::string m_host;
	int m_port;
	bool m_encrypted;
	std::string m_apikey;
	std::string m_gateway;

	std::future<int> m_initFuture;
	std::future<int> m_connectFuture;

	boost::optional<uint32_t> m_socketSendTimeout;
	boost::optional<uint32_t> m_maxMsgSize;
	boost::optional<uint32_t> m_offlineQueueSize;
	boost::optional<uint32_t> m_connectTimeout;
	boost::optional<int16_t> m_connectRetries;
	boost::optional<bool> m_offlineStoreEnabled;

	static ThingworxServer * pServer;		///< Objet statique principal

	struct BlocContext {
		BlocContext() : started(false) {}

		bool started;
		std::string equipmentName;
		std::string blocName;
		EventQueue queue;
	};
	BlocContext* getBlocContext();
	static DWORD m_allocBlocContext;

	static void getBrowseParams(twInfoTable* params, std::string& path, std::string& filter);
	static twDataShape* browseInputsDataShape();
	static twDataShape* browseGroupsOutputsDataShape();
	static twDataShape* browseItemsOutputsDataShape();
};

} }

#endif // _tw_ThingworxServer_h_
