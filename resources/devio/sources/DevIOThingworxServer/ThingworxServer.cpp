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

#include "ThingworxServer.h"

#include "EventEndCreateVars.h"
#include "EventWriteVar.h"

extern "C" {
#define HSYSSEM HANDLE
#include <devio_srv.h>
}

#include <boost/property_tree/xml_parser.hpp>
#include <boost/numeric/conversion/cast.hpp>

#include <iostream>
#include <direct.h>
#include <future>
#include <codecvt>
#include <locale>
#include <cctype>
#include <algorithm>

#include <cJSON.h>

#include <jsoncons\json.hpp>
#include <jsoncons_ext/jsonpath/jsonpath.hpp>

namespace DevIO { namespace Thingworx {

std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> strconverter;

ThingworxServer * ThingworxServer::pServer = 0;
DWORD ThingworxServer::m_allocBlocContext = TLS_OUT_OF_INDEXES;

ThingworxServer::ThingworxServer()
	: m_lastIndex(0)
	, m_logFile(0)
	, m_logFileCount(0)
	, m_stopThreads(false)
	, m_pushPeriod(45)
	, m_msgThreadCount(4)
	, m_msgThreadIterations(5)
	, m_msgThreadPeriod(15)
	, m_taskerThreadIterations(5)
	, m_taskerThreadPeriod(15)
	, m_hasPublishingManager(true)
	, m_server("DevIOServer")
	, m_logBufferSize(0x100000)
	, m_logBufferFlush(true)
	, m_serverWatchdogIndex(0)
	, m_updatesPerSecond(0)
	, m_volumeTotalIndex(0)
	, m_volumeTotal(0)
	, m_disableCertValidation(false)
	, m_enableTlsHostnameValidation(false)
	, m_encrypted(false)
{
	time(&m_logTime);
}

void ThingworxServer::log_function(enum LogLevel level, const char * timestamp, const char * message)
{
	ThingworxServer::global().logFunction(level, timestamp, message);
}

void ThingworxServer::logFunction(enum LogLevel level, const char * timestamp, const char * message)
{
	if (m_stopThreads)
		return;

	if (m_logFile == 0 || m_logMessageCount > 65536)
	{
		if (m_logFile != 0) fclose(m_logFile);
		std::ostringstream oss;
		oss << m_logDirectory << "\\DevIOThingworxServer_" << m_logTime << "_" << m_logFileCount << ".log";

		m_logFileCount += 1;
		m_logMessageCount = 0;
		m_logFile = fopen(oss.str().c_str(), "w");
#if _HAS_CXX20
		if (m_logBuffer.get() == 0)
			m_logBuffer = std::make_shared<char[]>(m_logBufferSize);
#else
		if (m_logBuffer.get() == 0)
			m_logBuffer = std::make_unique<char[]>(m_logBufferSize);
#endif
		setvbuf(m_logFile, m_logBuffer.get(), _IOFBF, m_logBufferSize);
	}
	if (m_logFile != 0)
	{
		fprintf(m_logFile, "[%-5s] %s: %s\n", levelString(level), timestamp, message);
		if (m_logBufferFlush)
			fflush(m_logFile);
		m_logMessageCount += 1;
	}
}

bool ThingworxServer::parseMetadata(const boost::property_tree::ptree& pt)
{
	for (boost::property_tree::ptree::value_type const& v : pt)
	{
	}

	return false;
}

bool ThingworxServer::parseJson(const boost::property_tree::ptree& pt)
{
	std::string path = pt.get("<xmlattr>.path", "");
	if (path == "")
		return false;
	m_jsonData.push_back(JsonData({ path, boost::regex(path) }));

	for (boost::property_tree::ptree::value_type const& v : pt)
	{
		if (v.first == "Data")
		{
			std::string name = v.second.get("<xmlattr>.name", "");
			if (name == "")
				return false;
			std::string transform = v.second.get("<xmlattr>.transform", "");
			if (transform.empty())
			{
				name = "(" + name + ")";
				transform = "$1";
			}

			m_jsonData.back().data.push_back(std::make_pair(boost::regex(name), transform));
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			twLog(TW_ERROR, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str());
			return false;
		}
	}
	return true;
}

bool ThingworxServer::parseDataShape(const boost::property_tree::ptree& pt)
{
	std::string name = pt.get("<xmlattr>.name", "");
	if (name == "")
		return false;

	for (boost::property_tree::ptree::value_type const& v : pt)
	{
		if (v.first == "Element")
		{
			std::string pattern = v.second.get("<xmlattr>.pattern", "");
			std::string format = v.second.get("<xmlattr>.format", "");

			if (pattern == "" || format == "")
				return false;

			m_dataShapes[name].elements.push_back(DataShapeElement(pattern, format));
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			twLog(TW_ERROR, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str());
			return false;
		}
	}
	return true;
}

bool ThingworxServer::parseConfigFile(const std::string& file)
{
	std::ifstream xmlFile(file);
	if (!xmlFile)
		return false;

	boost::property_tree::ptree pt;
	boost::property_tree::read_xml(xmlFile, pt);

	boost::regex numeric("[0-9]+");
	boost::regex signed_int("-?[0-9]+");
	boost::regex boolean("0|1|([tT][rR][uU][eE])|([fF][aA][lL][sS][eE])");
	std::string period = pt.get("DevIOThingworxServer.<xmlattr>.period", "45");
	if (period != "" && boost::regex_match(period, numeric))
		m_pushPeriod = atoi(period.c_str());
	else
	{
		twLog(TW_ERROR, "Failed to parse config file: invalid period value");
		return false;
	}

	m_server = pt.get("DevIOThingworxServer.<xmlattr>.server", "DevIOServer");
	m_thingPrefix = pt.get("DevIOThingworxServer.<xmlattr>.thingPrefix", "");

	std::string msgThreadCount = pt.get("DevIOThingworxServer.<xmlattr>.msgThreadCount", "4");
	if (msgThreadCount != "" && boost::regex_match(msgThreadCount, numeric))
		m_msgThreadCount = atoi(msgThreadCount.c_str());
	else
	{
		twLog(TW_ERROR, "Failed to parse config file: invalid msgThreadCount value");
		return false;
	}

	std::string msgThreadIterations = pt.get("DevIOThingworxServer.<xmlattr>.msgThreadIterations", "5");
	if (msgThreadIterations != "" && boost::regex_match(msgThreadIterations, numeric))
		m_msgThreadIterations = atoi(msgThreadIterations.c_str());
	else
	{
		twLog(TW_ERROR, "Failed to parse config file: invalid msgThreadIterations value");
		return false;
	}

	std::string msgThreadPeriod = pt.get("DevIOThingworxServer.<xmlattr>.msgThreadPeriod", "15");
	if (msgThreadPeriod != "" && boost::regex_match(msgThreadPeriod, numeric))
		m_msgThreadPeriod = atoi(msgThreadPeriod.c_str());
	else
	{
		twLog(TW_ERROR, "Failed to parse config file: invalid msgThreadPeriod value");
		return false;
	}

	std::string taskerThreadIterations = pt.get("DevIOThingworxServer.<xmlattr>.taskerThreadIterations", "5");
	if (taskerThreadIterations != "" && boost::regex_match(taskerThreadIterations, numeric))
		m_taskerThreadIterations = atoi(taskerThreadIterations.c_str());
	else
	{
		twLog(TW_ERROR, "Failed to parse config file: invalid taskerThreadIterations value");
		return false;
	}

	std::string taskerThreadPeriod = pt.get("DevIOThingworxServer.<xmlattr>.taskerThreadPeriod", "5");
	if (taskerThreadPeriod != "" && boost::regex_match(taskerThreadPeriod, numeric))
		m_taskerThreadPeriod = atoi(taskerThreadPeriod.c_str());
	else
	{
		twLog(TW_ERROR, "Failed to parse config file: invalid taskerThreadPeriod value");
		return false;
	}

	m_CACertificate = pt.get("DevIOThingworxServer.<xmlattr>.caCertificate", "");
	m_host = pt.get("DevIOThingworxServer.<xmlattr>.host", m_initStructure.achServerAddress);
	m_port = boost::numeric_cast<int>( pt.get("DevIOThingworxServer.<xmlattr>.port", m_initStructure.iServerIpPort));
	if (!parseBooleanProperty(pt, "encrypted", m_encrypted))
		return false;
	if (!parseBooleanProperty(pt, "disableCertValidation", m_disableCertValidation))
		return false;
	if (!parseBooleanProperty(pt, "enableTlsHostnameValidation", m_enableTlsHostnameValidation))
		return false;
	m_apikey = pt.get("DevIOThingworxServer.<xmlattr>.apikey", m_initStructure.achServerModule);
	m_gateway = pt.get("DevIOThingworxServer.<xmlattr>.gateway", "");


	auto v = pt.get("DevIOThingworxServer.<xmlattr>.socketSendTimeout", "");
	if (!v.empty() && boost::regex_match(v, numeric))
		m_socketSendTimeout.emplace(std::stoi(v));
	v = pt.get("DevIOThingworxServer.<xmlattr>.offlineStoreEnabled", "");
	if (!v.empty() && boost::regex_match(v, boolean) && (v=="0" || _stricmp(v.c_str(),"false") == 0))
		m_offlineStoreEnabled.emplace(false);
	else if (!v.empty() && boost::regex_match(v, boolean) && (v == "1" || _stricmp(v.c_str(), "true") == 0))
		m_offlineStoreEnabled.emplace(true);
	v = pt.get("DevIOThingworxServer.<xmlattr>.offlineQueueSize", "");
	if (!v.empty() && boost::regex_match(v, numeric))
		m_offlineQueueSize.emplace(std::stoi(v));
	v = pt.get("DevIOThingworxServer.<xmlattr>.connectTimeout", "");
	if (!v.empty() && boost::regex_match(v, numeric))
		m_connectTimeout.emplace(std::stoi(v));
	v = pt.get("DevIOThingworxServer.<xmlattr>.connectRetries", "");
	if (!v.empty() && boost::regex_match(v, signed_int))
		m_connectRetries.emplace(std::stoi(v));
	v = pt.get("DevIOThingworxServer.<xmlattr>.maxMsgSize", "");
	if (!v.empty() && boost::regex_match(v, numeric))
		m_maxMsgSize.emplace(std::stoi(v));

	for (boost::property_tree::ptree::value_type const& v : pt.get_child("DevIOThingworxServer"))
	{
		if (v.first == "Ignore")
		{
			std::string name = v.second.get("<xmlattr>.name", "");
			if (name != "")
			{
				std::string path = v.second.get("<xmlattr>.path", ".*");

				m_ignoreList.push_back(IgnoreDetails(name,path));
			}
		}
		else if (v.first == "DataShape")
		{
			parseDataShape(v.second);
		}
		else if (v.first == "InfoTable")
		{
			std::string name = v.second.get("<xmlattr>.name", "");
			std::string pattern = v.second.get("<xmlattr>.pattern", "");

			if (name == "" || pattern == "")
				return false;

			m_infoTables.insert(std::make_pair(name, InfoTable(pattern)));
		}
		else if (v.first == "Json")
		{
			parseJson(v.second);
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			twLog(TW_ERROR, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str());
			return false;
		}
	}

	return true;
}

bool ThingworxServer::parseBooleanProperty(boost::property_tree::ptree& pt, std::string const& propName, bool& prop)
{
	std::string value = pt.get("DevIOThingworxServer.<xmlattr>." + propName, prop ? "true" : "false");
	std::transform(value.begin(), value.end(), value.begin(), [](char c) { return (char)std::tolower(c); });
	if (value != "true" && value != "false" && value != "1" && value != "0")
	{
		twLog(TW_ERROR, "Failed to parse config file: invalid encrypted value");
		return false;
	}
	prop = (value != "false" && value != "0");
	return true;
}

int ThingworxServer::asyncResponseCallback(uint32_t id, enum msgCodeEnum code, char * reason, twInfoTable * content)
{
	TW_FREE(content);
	return 0;
}

DWORD ThingworxServer::pushAllProperties(LPVOID unused)
{
	while (!m_stopThreads)
	{
		bool hasMessages = true;
		if (m_hasPublishingManager)
		{
			hasMessages = executeDelayedWrites(true);
		}

		if (hasMessages)
		{
			DATETIME before = twGetSystemTime(TRUE);
			twList* pAsyncCbMessageIdList = NULL;
			twApi_PushSubscribedPropertiesAsync(0, TRUE, &ThingworxServer::asyncResponseCallback, &pAsyncCbMessageIdList);
			twList_Delete(pAsyncCbMessageIdList);
			DATETIME after = twGetSystemTime(TRUE);
			std::ostringstream oss;
			oss << "Push TW (no error) : " << before << " - " << after << " | " << (after - before);
			twLog(TW_TRACE, oss.str().c_str());
		}

		Sleep(m_pushPeriod);
	}
	return 0;
}

DWORD ThingworxServer::messageProcessing(LPVOID unused) volatile
{
	while (!m_stopThreads)
	{
		DATETIME wakeupTime = twGetSystemTime(TRUE);
		for (int i = 0; i < m_msgThreadIterations; ++i)
			twMessageHandler_msgHandlerTask(wakeupTime, NULL);
		Sleep(m_msgThreadPeriod);
	}
	return 0;
}

DWORD ThingworxServer::taskerProcessing(LPVOID unused) volatile
{
	while (!m_stopThreads)
	{
		DATETIME wakeupTime = twGetSystemTime(TRUE);
		for (int i = 0; i < m_taskerThreadIterations; ++i)
			twApi_TaskerFunction(wakeupTime, NULL);
		Sleep(m_taskerThreadPeriod);
	}
	return 0;
}

int ThingworxServer::initializeTWAsync(OPCINIT& sInit)
{
	static const char* apikey = m_apikey.c_str();
	int err = TW_UNKNOWN_ERROR;
	while (!m_stopThreads)
	{
		err = twApi_Initialize((PSZ)m_host.c_str(),
				m_port,
				TW_URI,
				[](char* appKeyBuffer, unsigned int maxLength) {
					strncpy(appKeyBuffer, apikey, maxLength);
				},
				m_gateway.empty() ? NULL : (char*)m_gateway.c_str(),
				MESSAGE_CHUNK_SIZE,
				MESSAGE_CHUNK_SIZE,
				TRUE);
		if (err == TW_OK)
			break;
		Sleep(1000);
	}

	if (err != TW_OK)
	{
		if (m_logFile != 0)
			fclose(m_logFile);
		return OPC_ERR_LOAD;
	}

	if (!m_CACertificate.empty())
		twApi_LoadCACert(m_CACertificate.c_str(), 0);

	twApi_SetSelfSignedOk();
	if (m_disableCertValidation)
		twApi_DisableCertValidation();

	if (!m_encrypted)
		twApi_DisableEncryption();

	std::shared_ptr<DevIO::kit::Thread> thread;
	for (int i = 0; i < m_msgThreadCount; ++i)
	{
		thread.reset(new DevIO::kit::Thread);
		thread->start(this, &ThingworxServer::messageProcessing);
		m_threadPool.push_back(thread);
		Sleep(5); // Pour essayer de les désynchroniser
	}

	thread.reset(new DevIO::kit::Thread);
	thread->start(this, &ThingworxServer::taskerProcessing);
	m_threadPool.push_back(thread);

	thread.reset(new DevIO::kit::Thread);
	thread->start(this, &ThingworxServer::pushAllProperties);
	m_threadPool.push_back(thread);

	eventManager.startEventProcessing();

	return 0;
}

int ThingworxServer::initServer(OPCINIT& sInit) {
	pServer = this;
	m_initStructure = sInit;
//Sleep(30000);

	m_pathBase = std::string(m_initStructure.achPathBase) + "\\";
	m_pathBin = std::string(m_initStructure.achPathBin) + "\\";
	m_logDirectory = m_pathBin + "..\\log";
	time(&m_logTime);

	m_pathConfigFile = m_pathBase + "DevIOThingworxServer.xml";
	struct stat fs;
	if (stat(m_pathConfigFile.c_str(), &fs) != 0)
		m_pathConfigFile = m_pathBin + "DevIOThingworxServer.xml";

	LogLevel level = TW_AUDIT;
	switch (m_logLevel = sInit.usLogging)
	{
		case 1: level = TW_ERROR; break;
		case 2: level = TW_WARN; break;
		case 3: level = TW_INFO; break;
		case 4: level = TW_DEBUG; break;
		case 5: level = TW_TRACE; break;
		case 6: level = TW_TRACE; twLogger_SetIsVerbose(1); break;
		default:
			break;
	}
	twLogger_SetFunction(&ThingworxServer::log_function);
	twLogger_SetLevel(level);
	m_encrypted = sInit.bHisto != FALSE ? true : false;

	twLog(TW_WARN, "Loading configuration from %s", m_pathConfigFile.c_str());

	if (!parseConfigFile(m_pathConfigFile))
		return OPC_ERR_LOAD;


	if (m_offlineStoreEnabled.is_initialized() && m_offlineStoreEnabled.get())
	{
		//if (m_offlineQueueSize.is_initialized())
		//	twcfg_pointer->offline_msg_queue_size = m_offlineQueueSize.get();
		m_persistence = sInit.achPathBase;
		m_persistence += "\\Thingworx";
		_mkdir(m_persistence.c_str());
		//twcfg_pointer->offline_msg_store_dir = duplicateString(m_persistence.c_str());




		twOfflineMsgStore_Initialize(TRUE, m_persistence.c_str(), m_offlineQueueSize.is_initialized() ? m_offlineQueueSize.get() : 10000, TRUE);
	}
	else if (m_offlineStoreEnabled.is_initialized() && !m_offlineStoreEnabled.get() && twcfg_pointer->offline_msg_store_dir != 0)
		twcfg_pointer->offline_msg_store_dir = NULL;
	if (m_socketSendTimeout.is_initialized())
		twcfg_pointer->socket_send_timeout = m_socketSendTimeout.get();
	if (m_maxMsgSize.is_initialized())
		twcfg_pointer->max_message_size = m_maxMsgSize.get();
	twcfg_pointer->socket_read_timeout = 0;
	twcfg_pointer->enable_tls_hostname_validation = m_enableTlsHostnameValidation;

	twLog(TW_INFO, "period : %d", m_pushPeriod);
	twLog(TW_INFO, "server : %s", m_server.c_str());
	twLog(TW_INFO, "msgThreadCount : %d", m_msgThreadCount);
	twLog(TW_INFO, "msgThreadIterations : %d", m_msgThreadIterations);
	twLog(TW_INFO, "msgThreadPeriod : %d", m_msgThreadPeriod);
	twLog(TW_INFO, "taskerThreadIterations : %d", m_taskerThreadIterations);
	twLog(TW_INFO, "taskerThreadPeriod : %d", m_taskerThreadPeriod);

	m_initFuture = std::async(&ThingworxServer::initializeTWAsync, this, sInit);

	return 0;
}

int ThingworxServer::connectTWAsync()
{
	int err;
	if ((err = m_initFuture.get()) != 0)
		return err;

	uint32_t timeout = m_connectTimeout.is_initialized() ? m_connectTimeout.get() : CONNECT_TIMEOUT;
	int16_t retries = m_connectRetries.is_initialized() ? m_connectRetries.get() : twcfg_pointer->connect_retries;

	err = TW_UNKNOWN_ERROR;
	while (!m_stopThreads && err != TW_OK)
		err = twApi_Connect(timeout, retries);

	return err;
}

int ThingworxServer::startServer()
{
	try {
		m_connectFuture = std::async(&ThingworxServer::connectTWAsync, this);
		if (m_connectFuture.wait_for(std::chrono::seconds(2)) != std::future_status::ready)
			return 0;

	return m_connectFuture.get() == TW_OK ? OPC_OK : OPC_ERR_LOAD; 
	}
	catch (std::exception&)
	{
		return OPC_ERR_LOAD;
	}
}


int ThingworxServer::stopServer()
{
	eventManager.stopEventProcessing();

	m_stopThreads = true;

	for (ThreadPool::iterator ii = m_threadPool.begin(); ii != m_threadPool.end(); ++ii)
		(*ii)->wait();

	if (m_connectFuture.valid())
		m_connectFuture.wait();

	if (m_logFile != 0)
	{
		fclose(m_logFile);
		m_logFile = 0;
	}

	return 0;
}

int ThingworxServer::removeVar(OPCINFOVAR& sInfoVar)
{

	return 0;
}

void ThingworxServer::delFunc(void* item)
{
	delete ((char*)item);
}

int ThingworxServer::createVar(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
{
	std::string thingName, propertyName, dataShape, fieldName, infoTable, blocjson, propjson;
	bool ignore = false;
	cleanPath(sInfoVar, thingName, propertyName, dataShape, fieldName, infoTable, ignore, blocjson, propjson);

	Thing::Ptr newThing;
	{
		ScopedLock sl(m_registerMutex);
		bool added = false;

		ThingMap::iterator ti = m_oldThings.find(thingName);
		if (ti != m_oldThings.end())
		{
			newThing = ti->second;
			m_oldThings.erase(ti);
			auto r = m_newThings.insert(std::make_pair(thingName, newThing));
			added = r.second;
		}
		else if ((ti = m_newThings.find(thingName)) != m_newThings.end())
		{
			newThing = ti->second;
		}
		else
		{
			newThing.reset(new Thing(thingName));
			auto r = m_newThings.insert(std::make_pair(thingName, newThing));
			added = r.second;
		}
		if (added)
		{
			std::string parameters = (PSZ)sInfoVar.aucEquipmentParameters;
			boost::smatch m;
			while (!parameters.empty() && boost::regex_search(parameters, m, boost::regex("(^| )-TW([^ ]+) ([^ ]+)")))
			{
				newThing->addMetadata(m.str(2), m.str(3));
				parameters = m.suffix();
			}
			newThing->addMetadata("Address", (PSZ)sInfoVar.aucAddress);
		}
	}

	ulIndInfoVar = allocIndex(sInfoVar, ulIndInfoVar);
	auto bi = m_jsonBlocs.end();
	if (!blocjson.empty() && (bi = m_jsonBlocs.find(thingName + ":" + blocjson)) == m_jsonBlocs.end())
	{
		auto prop = newThing->addProperty(blocjson, propjson, (PSZ)sInfoVar.aucAddress, sInfoVar.iType, sInfoVar.ulHandle);
		bi = m_jsonBlocs.insert({ thingName + ":" + blocjson, JsonBloc({ prop }) }).first;
	}

	newThing->addProperty(propertyName, sInfoVar, ulIndInfoVar, dataShape, infoTable, ignore, blocjson, propjson);
	if (infoTable != "")
		newThing->addInfoTable(propertyName, infoTable, dataShape, fieldName);

	if (bi != m_jsonBlocs.end())
		bi->second.fields[propertyName] = FieldData{ propjson, sInfoVar.ulHandle, ulIndInfoVar };

	if (propertyName == "_SERVER_WATCHDOG")
		m_serverWatchdogIndex = ulIndInfoVar;
	else if (propertyName == "Volumes__TOTAL")
		m_volumeTotalIndex = ulIndInfoVar;

	return 0;
}

int ThingworxServer::endCreateVars()
{
	eventManager.pushEvent(new EventEndCreateVars);
	return 0;
}

int ThingworxServer::writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice)
{
	Property::Ptr prop = getProperty(ulIndice);
	if (prop.get() == 0)
		return 1;
	prop->writeVar(prop, sInfoVar);
	m_updatesPerSecond += 1;

	if (ulIndice == m_serverWatchdogIndex)
	{
		twApi_SetSubscribedProperty((char*)m_server.c_str(), "DateTime", twPrimitive_CreateFromDatetime(twGetSystemTime(TRUE)), FALSE, FALSE);
		twApi_SetSubscribedProperty((char*)m_server.c_str(), "UpdatesPerSecond", twPrimitive_CreateFromNumber(m_updatesPerSecond), FALSE, FALSE);
		m_updatesPerSecond = 0;
	}
	else if (ulIndice == m_volumeTotalIndex)
	{
		m_volumeTotal = sInfoVar.Valeur.ul;
		twApi_SetSubscribedProperty((char*)m_server.c_str(), "TotalTagCount", twPrimitive_CreateFromInteger(m_volumeTotal), FALSE, FALSE);
	}

	return 0;
}

ThingworxServer::BlocContext* ThingworxServer::getBlocContext()
{
	// Initialisation des contextes par Thread (Thread Local Storage)
	BlocContext* blocContext = nullptr;

	if (m_allocBlocContext == TLS_OUT_OF_INDEXES)
		m_allocBlocContext = TlsAlloc();
	if (m_allocBlocContext != TLS_OUT_OF_INDEXES)
		blocContext = reinterpret_cast<BlocContext*>(TlsGetValue(m_allocBlocContext));
	if (blocContext == nullptr)
	{
		blocContext = new BlocContext();
		if (m_allocBlocContext != TLS_OUT_OF_INDEXES)
			TlsSetValue(m_allocBlocContext, blocContext);
	}
	return blocContext;
}

int ThingworxServer::writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	BlocContext* blocContext = getBlocContext();

	if (blocContext == nullptr)
		return 1;

	if (end == TRUE && !blocContext->started)
		return 1;

	if (blocContext->started)
	{
		blocContext->started = false;
		decltype(m_jsonBlocs)::iterator bi;
		std::string blocName = blocContext->equipmentName + ":" + blocContext->blocName;
		if (!blocContext->queue.empty() && (bi = m_jsonBlocs.find(blocName)) != m_jsonBlocs.end())
		{
			auto prop = bi->second.blocProperty;
			if (prop.get() != nullptr)
			{
				jsoncons::json obj;
				for (auto evnt : blocContext->queue)
					evnt->process(obj);

				Event::Ptr jsonEvnt(new EventWriteVar(prop, obj));
				ScopedLock sl(m_delayedWriteMutex);
				m_delayedWrite.push_back(jsonEvnt);
			}
		}
		else if (!blocContext->queue.empty())
		{
			ScopedLock sl(m_delayedWriteMutex);
			m_delayedWrite.splice(m_delayedWrite.end(), blocContext->queue);
		}
	}

	if (end == FALSE)
	{
		blocContext->started = true;
		blocContext->equipmentName = pszEquipmentName != NULL ? pszEquipmentName : "";
		blocContext->blocName = pszBlocName != NULL ? pszBlocName : "";
		blocContext->queue.clear();
	}

	return 0;
}

void ThingworxServer::registerProperty(Property::Ptr prop)
{
	ScopedLock sl(m_varListMutex);

	m_infovarMap.insert(std::make_pair(prop->index(), prop));
}

void ThingworxServer::bindEventHandler(char * entityName, char isBound, void * userdata)
{
	static_cast<ThingworxServer*>(userdata)->bindEventHandler(entityName, isBound);
}

void ThingworxServer::bindEventHandler(char * entityName, char isBound)
{
	if (isBound)
	{
	}
	else
	{
	}
}

void ThingworxServer::synchronizeCallback(char * entityName, twInfoTable* subscriptionInfo, void * userdata)
{
	static_cast<ThingworxServer*>(userdata)->synchronizeCallback(entityName, subscriptionInfo);
}

void ThingworxServer::synchronizeCallback(char * entityName, twInfoTable* subscriptionInfo)
{
	std::map<std::string, Thing::PropertySet> propSet;

	twDataShape* ds = 0;
	if (subscriptionInfo != 0)
		ds = subscriptionInfo->ds;

	if (ds == 0)
		return;

	int propIdx = -1, typeIdx = -1, thresholdIdx = -1, aspectsIdx = -1;
	twDataShape_GetEntryIndex(ds, "edgeName", &propIdx);
	twDataShape_GetEntryIndex(ds, "pushType", &typeIdx);
	twDataShape_GetEntryIndex(ds, "pushThreshold", &thresholdIdx);
	twDataShape_GetEntryIndex(ds, "aspects", &aspectsIdx);

	twLog(TW_TRACE, "Subscription Info for %s :", entityName);
	for (int i = 0; i < subscriptionInfo->rows->count; ++i)
	{
		twInfoTableRow* row = twInfoTable_GetEntry(subscriptionInfo, i);
		if (row == 0)
			continue;

		std::string propName, pushType, aspects;
		double pushThreshold;

		auto p = twInfoTableRow_GetEntry(row, propIdx);
		if (p != 0)
			propName = std::string(p->val.bytes.data, p->val.bytes.len);
		p = twInfoTableRow_GetEntry(row, typeIdx);
		if (p != 0)
			pushType = std::string(p->val.bytes.data, p->val.bytes.len);
		p = twInfoTableRow_GetEntry(row, thresholdIdx);
		if (p != 0)
			pushThreshold = p->val.number;
		p = twInfoTableRow_GetEntry(row, aspectsIdx);
		if (p != 0)
			aspects = std::string(p->val.bytes.data, p->val.bytes.len);
		/*
		* industrialDataType
		* isReadOnly
		* tagAddress
		* scanRate
		* tagType
		* startType
		* source
		* dataShape
		*/
		bool alreadyInserted = false;
		if (!aspects.empty())
		{
#pragma warning(push)
#pragma warning(disable: 4244)
			try {
				auto json = jsoncons::json::parse(aspects.c_str());
				auto qresult = jsoncons::jsonpath::json_query(json, "$.tagAddress");
				if (qresult.type() == jsoncons::json_type::array_value
					&& !qresult.array_value().empty()
					&& qresult.array_value()[0].type() == jsoncons::json_type::string_value)
				{
					auto tagAddress = qresult.array_value()[0].as_string();
					boost::smatch m;
					if (boost::regex_match(tagAddress, m, boost::regex("([^:]+):([^:]+)")) && m_oldThings.find(m.str(1)) != m_oldThings.end())
					{
						propSet[m.str(1)].insert(m.str(2));
						alreadyInserted = true;
					}
				}
			}
			catch (const jsoncons::ser_error& e)
			{
			}
#pragma warning(pop)
		}

		if (!alreadyInserted)
			propSet[entityName].insert(propName);

		twLog(TW_TRACE, "   row %d : <%s> <%s> %g <%s>", i, propName.c_str(), pushType.c_str(), pushThreshold, aspects.c_str());
	}

	for (auto& pi : propSet)
	{
		auto ii = m_oldThings.find(pi.first);
		if (ii != m_oldThings.end())
			ii->second->synchronizeState(pi.second);
	}
}

twDataShape* ThingworxServer::browseInputsDataShape()
{
	twDataShape* ds = twDataShape_Create(twDataShapeEntry_Create("Path", "Path", TW_STRING));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("Filter", "Filter", TW_STRING));
	twDataShape_SetName(ds, "BrowseParameters");
	return ds;
}

twDataShape* ThingworxServer::browseGroupsOutputsDataShape()
{
	twDataShape* ds = twDataShape_Create(twDataShapeEntry_Create("FullPath", "FullPath", TW_STRING));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("HasAnySubGroups", "Whether the group has any subgroups at all", TW_BOOLEAN));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("HasNonSystemSubGroups", "Whether the group has any non-internal subgroups", TW_BOOLEAN));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("IsSystemGroup", "Whether the group is an internal group", TW_BOOLEAN));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("Name", "Name", TW_STRING));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("Parent", "Parent", TW_STRING));
	return ds;
}

twDataShape* ThingworxServer::browseItemsOutputsDataShape()
{
	twDataShape* ds = twDataShape_Create(twDataShapeEntry_Create("BaseType", "BaseType", TW_BASETYPENAME));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("DataShape", "DataShape", TW_DATASHAPENAME));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("Description", "Description", TW_STRING));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("Name", "Name", TW_STRING));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("ReadOnly", "ReadOnly", TW_BOOLEAN));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("Source", "Source", TW_STRING));
	twDataShape_AddEntry(ds, twDataShapeEntry_Create("SourceType", "SourceType", TW_STRING));

	return ds;
}

void ThingworxServer::getBrowseParams(twInfoTable* params, std::string& path, std::string& filter)
{
	twDataShape* ds = 0;
	if (params != 0)
		ds = params->ds;

	int pathIdx = -1, filterIdx = -1;
	if (ds != 0)
	{
		twDataShape_GetEntryIndex(ds, "path", &pathIdx);
		twDataShape_GetEntryIndex(ds, "filter", &filterIdx);
	}

	twInfoTableRow* row;
	if (params != 0 && (row = twInfoTable_GetEntry(params, 0)) != 0)
	{
		auto p = twInfoTableRow_GetEntry(row, filterIdx);
		if (p != 0)
			filter = std::string(p->val.bytes.data, p->val.bytes.len);
		p = twInfoTableRow_GetEntry(row, pathIdx);
		if (p != 0)
			path = std::string(p->val.bytes.data, p->val.bytes.len);
	}
}

enum msgCodeEnum ThingworxServer::browseGroupsCallback(const char* entityName, const char* serviceName, twInfoTable* params, twInfoTable** content)
{
	std::string filter, path;
	getBrowseParams(params, path, filter);

	boost::regex fre;
	try {
		fre = filter;
	}
	catch (boost::bad_expression&)
	{
		fre = boost::regex();
	}

	*content = twInfoTable_Create(browseGroupsOutputsDataShape());
	if (!path.empty())
		return TWX_SUCCESS;

	for (auto thing : m_oldThings)
	{
		if (!fre.empty() && !boost::regex_search(thing.first, fre))
			continue;

		twInfoTableRow* row = twInfoTableRow_Create(twPrimitive_CreateFromString(thing.first.c_str(), TRUE));
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromBoolean(FALSE));
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromBoolean(FALSE));
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromBoolean(FALSE));
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString(thing.first.c_str(), TRUE));
		twInfoTableRow_AddEntry(row, twPrimitive_CreateFromString("", TRUE));

		twInfoTable_AddRow(*content, row);
	}

	return TWX_SUCCESS;
}

enum msgCodeEnum ThingworxServer::browseItemsCallback(const char* entityName, const char* serviceName, twInfoTable* params, twInfoTable** content)
{
	std::string filter, path;
	getBrowseParams(params, path, filter);

	*content = twInfoTable_Create(browseItemsOutputsDataShape());
	auto ti = m_oldThings.find(path);
	if (ti == m_oldThings.end())
		return TWX_SUCCESS;

	ti->second->browse(*content, filter);

	return TWX_SUCCESS;
}

std::string ThingworxServer::getServerName()
{
	if (m_serverName.empty())
	{
		std::string serverName;
		ULONG ulLength = MAX_COMPUTERNAME_LENGTH + 1;
		auto buffer = std::make_unique<wchar_t[]>(ulLength);
		if (GetComputerName(buffer.get(), &ulLength) != 0)
		{
			std::wstring ws(buffer.get());
			serverName = strconverter.to_bytes(ws);
		}

		m_serverName = serverName;
	}
	return m_serverName;
}

enum msgCodeEnum ThingworxServer::getDiagnosticDigestCallback(twInfoTable* params, twInfoTable** content)
{
	twDataShape* ds = 0;
	if (params != 0)
		ds = params->ds;

	int pathIdx = -1;
	if (ds != 0)
		twDataShape_GetEntryIndex(ds, "fullyQualifiedTagAddress", &pathIdx);

	std::string fullyQualifiedTagAddress;
	twInfoTableRow* row;
	if (params != 0 && (row = twInfoTable_GetEntry(params, 0)) != 0)
	{
		auto p = twInfoTableRow_GetEntry(row, pathIdx);
		if (p != 0)
			fullyQualifiedTagAddress = std::string(p->val.bytes.data, p->val.bytes.len);
	}

	if (fullyQualifiedTagAddress.empty())
		return TWX_NOT_FOUND;

	std::string chemin, nomVar;
	auto p = fullyQualifiedTagAddress.rfind(':');
	if (p == std::string::npos)
		nomVar = fullyQualifiedTagAddress;
	else
	{
		chemin = fullyQualifiedTagAddress.substr(0, p);
		nomVar = fullyQualifiedTagAddress.substr(p + 1);
	}

	std::string thingName, propertyName, dataShape, fieldName, infoTable, blocjson, propjson;
	bool ignore = false;
	OPCINFOVAR sInfoVar = {};
	cleanPath(chemin, nomVar, thingName, propertyName, dataShape, fieldName, infoTable, ignore, blocjson, propjson);

	auto ti = m_oldThings.find(thingName);
	if (ti == m_oldThings.end())
		return TWX_NOT_FOUND;

	return ti->second->getPropertyDiagnostics(propertyName, content);
}

static LogLevel fromInteger(int lvl)
{
	switch (lvl)
	{
	case 1: return TW_ERROR;
	case 2: return TW_WARN; 
	case 3: return TW_INFO; 
	case 4: return TW_DEBUG;
	case 5: return TW_TRACE;
	case 6: return TW_TRACE;
	default:
		return TW_AUDIT;
	}
}




void ThingworxServer::setLogLevel(int lvl)
{
	std::ostringstream oss;
	oss << "Changing log level from " << m_logLevel << " to " << lvl;
	twLog(fromInteger(min(m_logLevel,lvl)), oss.str().c_str());

	m_logLevel = boost::numeric_cast<USHORT>(lvl);

	LogLevel level = TW_AUDIT;
	switch (m_logLevel)
	{
	case 1: level = TW_ERROR; twLogger_SetIsVerbose(0); break;
	case 2: level = TW_WARN;  twLogger_SetIsVerbose(0); break;
	case 3: level = TW_INFO;  twLogger_SetIsVerbose(0); break;
	case 4: level = TW_DEBUG; twLogger_SetIsVerbose(0); break;
	case 5: level = TW_TRACE; twLogger_SetIsVerbose(0); break;
	case 6: level = TW_TRACE; twLogger_SetIsVerbose(1); break;
	default:
		break;
	}
	twLogger_SetLevel(level);

	twApi_SetSubscribedPropertyVTQ((char*)m_server.c_str(), "LogLevel", twPrimitive_CreateFromInteger(m_logLevel), twGetSystemTime(TRUE), "GOOD", FALSE, FALSE);
}

void ThingworxServer::registerNewThings()
{
	{
		ScopedLock sl(m_registerMutex);
		if (m_serverThing.get() == 0)
		{
			ThingMap::iterator ii = m_newThings.find(m_server);
			if (ii != m_newThings.end())
			{
				m_serverThing = ii->second;
				m_oldThings.insert(*ii);
				m_newThings.erase(ii);

				m_serverThing->registerProperties(m_serverThing);
				twApi_RegisterBindEventCallback(0, &ThingworxServer::bindEventHandler, this);
				twApi_RegisterSynchronizeStateEventCallback(0, &ThingworxServer::synchronizeCallback, this);

				auto handler = [](const char*, const char*, twInfoTable**, char, void*) {
					return TWX_BAD_REQUEST;
				};
				auto logLevelHandler = [](const char*, const char* name, twInfoTable** it, char isWrite, void*) {
					if (!isWrite)
						return TWX_SUCCESS;
					twPrimitive* primitive = nullptr;
					if (TW_OK == twInfoTable_GetPrimitive(*it, name, 0, &primitive) && primitive->typeFamily == TW_INTEGER)
					{
						ThingworxServer::global().setLogLevel(primitive->val.integer);
						return TWX_SUCCESS;
					}
					return TWX_BAD_REQUEST;
				};
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "ProductName", TW_STRING, "Product name", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "ProductVersion", TW_STRING, "Product version", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "ProjectTitle", TW_STRING, "Project title", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "ProjectName", TW_STRING, "Project name", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "FullProjectName", TW_STRING, "Full project name", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "Hostname", TW_STRING, "Hostname", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "IndustrialThingCount", TW_INTEGER, "Industrial thing count", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "PropertyCount", TW_INTEGER, "Property count", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "TotalTagCount", TW_INTEGER, "Total tag count", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "UpdatesPerSecond", TW_NUMBER, "Updates per second", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "DateTime", TW_DATETIME, "DateTime", "ALWAYS", 0, handler, 0);
				twApi_RegisterProperty(TW_THING, m_server.c_str(), "LogLevel", TW_INTEGER, "LogLevel", "ALWAYS", 0, logLevelHandler, 0);

				twApi_BindThing((PSZ)m_server.c_str());

				twApi_SetSubscribedProperty((char*)m_server.c_str(), "ProductName", twPrimitive_CreateFromString("DevIO", TRUE), FALSE, FALSE);
				_DEVIO_VERSION devioVersion;
				DevIOGetVersion(&devioVersion);
				auto f = boost::format("%d.%d-%s") % devioVersion.usVersion% devioVersion.usRevision% devioVersion.achPackNumber;
				twApi_SetSubscribedProperty((char*)m_server.c_str(), "ProductVersion", twPrimitive_CreateFromString(f.str().c_str(), TRUE), FALSE, FALSE);
				std::string project = m_initStructure.achPathBase;
				boost::smatch m;
				boost::regex_match(project, m, boost::regex(".*\\\\([^\\\\]*)_[Dd][Bb]_[Bb][Ii][Nn]"));
				twApi_SetSubscribedProperty((char*)m_server.c_str(), "ProjectTitle", twPrimitive_CreateFromString(m.str(1).c_str(), TRUE), FALSE, FALSE);
				twApi_SetSubscribedProperty((char*)m_server.c_str(), "ProjectName", twPrimitive_CreateFromString(m.str(1).c_str(), TRUE), FALSE, FALSE);
				twApi_SetSubscribedProperty((char*)m_server.c_str(), "FullProjectName", twPrimitive_CreateFromString(project.c_str(), TRUE), FALSE, FALSE);
				twApi_SetSubscribedProperty((char*)m_server.c_str(), "Hostname", twPrimitive_CreateFromString(getServerName().c_str(), TRUE), FALSE, FALSE);
				twApi_SetSubscribedProperty((char*)m_server.c_str(), "DateTime", twPrimitive_CreateFromDatetime(twGetSystemTime(TRUE)), FALSE, FALSE);
				twApi_SetSubscribedProperty((char*)m_server.c_str(), "TotalTagCount", twPrimitive_CreateFromInteger(m_volumeTotal), FALSE, FALSE);
				twApi_SetSubscribedProperty((char*)m_server.c_str(), "LogLevel", twPrimitive_CreateFromInteger(m_logLevel), FALSE, FALSE);
				twApi_SetSubscribedPropertyVTQ((char*)m_server.c_str(), "LogLevel", twPrimitive_CreateFromInteger(m_logLevel), twGetSystemTime(TRUE), "GOOD", FALSE, FALSE);

				twApi_RegisterService(TW_THING, m_server.c_str(), "BrowseGroups", "Browse groups", browseInputsDataShape(), TW_INFOTABLE, 0, &ThingworxServer::browseGroupsCallback, this);
				twApi_RegisterService(TW_THING, m_server.c_str(), "BrowseItems", "Browse items", browseInputsDataShape(), TW_INFOTABLE, 0, &ThingworxServer::browseItemsCallback, this);
				twApi_RegisterService(TW_THING, m_server.c_str(), "AddIndustrialThing", "Add industrial thing",
					twDataShape_Create(twDataShapeEntry_Create("thingName", "thing name", TW_STRING)),
					TW_NOTHING, 0, [](const char*, const char*, twInfoTable* params, twInfoTable**, void*) {
						cJSON* pJSON = twInfoTable_ToJson(params);
						char* jsonStr = cJSON_PrintUnformatted(pJSON);
						twLog(TW_TRACE, "   AddIndustrialThing service <%s>", jsonStr);
						cJSON_Delete(pJSON);
						TW_FREE(jsonStr);
						twInfoTableRow* row = twInfoTable_GetEntry(params, 0);
						if (row != 0)
						{
							twPrimitive* p = twInfoTableRow_GetEntry(row, 0);
							if (p != 0 && p->typeFamily == TW_STRING)
								twApi_BindThing((PSZ)std::string(p->val.bytes.data, p->val.bytes.len).c_str());
						}
						return TWX_SUCCESS;
					}, this);
				twApi_RegisterService(TW_THING, m_server.c_str(), "RemoveIndustrialThing", "Remove industrial thing",
					twDataShape_Create(twDataShapeEntry_Create("thingName", "thing name", TW_STRING)),
					TW_NOTHING, 0, [](const char*, const char*, twInfoTable* params, twInfoTable**, void*) {
						cJSON* pJSON = twInfoTable_ToJson(params);
						char* jsonStr = cJSON_PrintUnformatted(pJSON);
						twLog(TW_TRACE, "   RemoveIndustrialThing service <%s>", jsonStr);
						cJSON_Delete(pJSON);
						TW_FREE(jsonStr);
						twInfoTableRow* row = twInfoTable_GetEntry(params, 0);
						if (row != 0)
						{
							twPrimitive* p = twInfoTableRow_GetEntry(row, 0);
							if (p != 0 && p->typeFamily == TW_STRING)
								twApi_UnbindThing((PSZ)std::string(p->val.bytes.data, p->val.bytes.len).c_str());
						}
						return TWX_SUCCESS;
					}, this);
				twApi_RegisterService(TW_THING, m_server.c_str(), "GetDiagnosticDigest", "GetDiagnosticDigest",
					twDataShape_Create(twDataShapeEntry_Create("fullyQualifiedTagAddress", "fullyQualifiedTagAddress", TW_THINGNAME)),
					TW_INFOTABLE, 0, [](const char*, const char*, twInfoTable* params, twInfoTable** content, void* userdata) {
						return static_cast<ThingworxServer*>(userdata)->getDiagnosticDigestCallback(params, content);
					}, this);
			}
		}

		bool newThing = false;
		ThingMap::iterator ti;
		while ((ti = m_newThings.begin()) != m_newThings.end())
		{
			ti->second->registerProperties(ti->second);

			twApi_RegisterProperty(TW_THING, (PSZ)ti->first.c_str(), "IndustrialThing", TW_THINGNAME, "Thing name", "ALWAYS", 0, [](const char*, const char*, twInfoTable**, char, void*) {
				return TWX_BAD_REQUEST;
				}, 0);
			twApi_BindThing((PSZ)(m_thingPrefix + ti->first).c_str());
			twApi_SetSubscribedProperty((PSZ)(m_thingPrefix + ti->first).c_str(), "IndustrialThing", twPrimitive_CreateFromVariable(m_server.c_str(), TW_THINGNAME, TRUE, 0), FALSE, TRUE);

			//twApi_RegisterService(TW_THING, ti->first.c_str(), "GetPropertyDiagnostics", "Get property diagnostics",
			//	twDataShape_Create(twDataShapeEntry_Create("propertyName", "property name", TW_STRING)),
			//	TW_INFOTABLE, 0, [](const char*, const char*, twInfoTable* params, twInfoTable** content, void* userdata) {
			//	return static_cast<Thing*>(userdata)->getPropertyDiagnostics(params, content);
			//}, ti->second.get());

			newThing = true;
			m_oldThings.insert(*ti);
			m_newThings.erase(ti);
		}

		twApi_SetSubscribedProperty((char*)m_server.c_str(), "IndustrialThingCount", twPrimitive_CreateFromInteger(m_oldThings.size() + m_newThings.size()), FALSE, FALSE);
		size_t propCount = 0;
		for (auto ti : m_oldThings)
			propCount += ti.second->getPropertyCount();
		twApi_SetSubscribedProperty((char*)m_server.c_str(), "PropertyCount", twPrimitive_CreateFromInteger(propCount), FALSE, FALSE);
	}

	executeDelayedWrites();
}

void ThingworxServer::pushData(Property* prop)
{
	m_initStructure.pFctEcrOPC(prop, FALSE);
}

void ThingworxServer::pushData(std::string const& thingName, std::string const& blocName, std::string const& dataName, jsoncons::json const& value)
{
	auto ti = m_oldThings.find(thingName);
	if (ti == m_oldThings.end())
		return;
	auto bi = m_jsonBlocs.find(thingName + ":" + blocName);
	if (bi == m_jsonBlocs.end())
		return;

	std::shared_ptr<BYTE[]> memory;
	OPCINFOVAR sInfoVar = { 0 };
	if (dataName.empty())
	{
		std::string dataName = blocName + "__State";
		auto fi = bi->second.fields.find(dataName);
		if (fi == bi->second.fields.end())
			return;

		sInfoVar.ulHandle = fi->second.handle;
		jsoncons::json v = 1;
		ti->second->getPropertyValue(dataName, sInfoVar.Valeur, memory, v);
	}
	else
	{
		auto fi = std::find_if(bi->second.fields.begin(), bi->second.fields.end(), [dataName](decltype(bi->second.fields)::value_type const& d) -> bool { return d.second.name == dataName; });
		if (fi == bi->second.fields.end())
			return;

		sInfoVar.ulHandle = fi->second.handle;
		ti->second->getPropertyValue(fi->first, sInfoVar.Valeur, memory, value);
	}
	m_initStructure.pFctEcrOPC(&sInfoVar, FALSE);
}

Property::Ptr ThingworxServer::getProperty(ULONG index)
{
	Property::Ptr result;
	PropertyMap::iterator pi = m_infovarMap.find(index);
	if (pi != m_infovarMap.end())
		result = pi->second;
	return result;
}

int ThingworxServer::getDataShapeElementIndex(const std::string& dataShape, const std::string& propertyName)
{
	if (m_dataShapes.count(dataShape) == 1)
	{
		int index = 0;
		DataShape& d = m_dataShapes[dataShape];
		for (DataShapeElements::iterator ii = d.elements.begin(); ii != d.elements.end(); ++ii)
		{
			boost::cmatch mr;
			if (boost::regex_match(propertyName.c_str(), mr, ii->re))
				return index;
			index += 1;
		}
	}
	return -1;
}

ULONG ThingworxServer::allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
{
	std::string pathName = sInfoVar.aucChemin;
	pathName += ":";
	pathName += sInfoVar.aucNomVar;

	ScopedLock sl(m_varListMutex);

	ULONG index;
	IndexMap::iterator ii = m_indexMap.find(pathName);
	if (ulIndInfoVar != 0)
	{
		index = ulIndInfoVar;
		m_indexMap[pathName] = index;
	}
	else if (ii == m_indexMap.end())
	{
		if (m_infovarMap.empty())
			index = 1;
		else
			index = m_infovarMap.rbegin()->first + 1;
		m_indexMap[pathName] = index;
	}
	else
		index = ii->second;

	return index;
}

ULONG ThingworxServer::findIndex(OPCINFOVAR& sInfoVar)
{
	std::string pathName = sInfoVar.aucChemin;
	pathName += ":";
	pathName += sInfoVar.aucNomVar;

	ScopedLock sl(m_varListMutex);

	ULONG index = 0;
	IndexMap::iterator ii = m_indexMap.find(pathName);
	if (ii != m_indexMap.end())
		index = ii->second;

	return index;
}

void ThingworxServer::cleanPath(std::string const& chemin, std::string const& nomVar, std::string& thingName, std::string& propertyName,
								std::string& dataShape, std::string& fieldName, std::string& infoTable, bool& ignore,
								std::string& blocjson, std::string& propjson)
{
	std::string pathName = chemin;
	std::string path = pathName;
	pathName += ":";
	pathName += nomVar;

	ignore = false;
	for (IgnoreList::iterator ii = m_ignoreList.begin(); ii != m_ignoreList.end(); ++ii)
	{
		if (boost::regex_match(nomVar, ii->nameRe) && boost::regex_match(chemin, ii->pathRe))
		{
			ignore = true;
			break;
		}
	}

	for (InfoTables::iterator ii = m_infoTables.begin(); ii != m_infoTables.end(); ++ii)
	{
		boost::smatch mr;
		if (boost::regex_match(nomVar, mr, ii->second.re))
		{
			infoTable = ii->first;
			break;
		}
	}
	if (infoTable != "")
	{
		for (DataShapes::iterator di = m_dataShapes.begin(); di != m_dataShapes.end() && dataShape == ""; ++di)
		{
			for (DataShapeElements::iterator dei = di->second.elements.begin(); dei != di->second.elements.end(); ++dei)
			{
				boost::smatch mr;
				if (boost::regex_match(nomVar, mr, dei->re))
				{
					dataShape = di->first;
					fieldName = mr.format(dei->format);
					break;
				}
			}
		}
	}
	bool isBloc = path.find(":" G_OPC_Blocks ":") != std::string::npos;
	if (path.find(G_OPC_Channels ":") == 0)
	{
		path.replace(0, sizeof(G_OPC_Channels) - 1, G_OPC_SERVER);
		pathName.replace(0, sizeof(G_OPC_Channels) - 1, G_OPC_SERVER);
	}
	else if (path.find(G_OPC_IE ":") == 0)
	{
		path.replace(0, sizeof(G_OPC_IE) - 1, G_OPC_SERVER);
		pathName.replace(0, sizeof(G_OPC_IE) - 1, G_OPC_SERVER);
	}
	std::string::size_type pos;
#define CLEAN_PATH(s) \
	while ((pos = pathName.find(std::string(":")+s)) != std::string::npos) \
		pathName.erase(pos, strlen(s)+1)

	CLEAN_PATH(G_OPC_Blocks);
	CLEAN_PATH(G_OPC_Data);
	CLEAN_PATH(G_OPC_Input);
	CLEAN_PATH(G_OPC_Output);
	CLEAN_PATH(G_OPC_IO);
	CLEAN_PATH(G_OPC_Logs);
	CLEAN_PATH(G_OPC_Files);

	pos = 0;
	std::string::size_type first = std::string::npos;
	while ((pos = pathName.find(':', pos)) != std::string::npos)
	{
		if (first == std::string::npos)
			first = pos;
		pathName[pos] = '_';
	}

	if (first != std::string::npos)
	{
		thingName = pathName.substr(0, first);
		if (thingName == G_OPC_SERVER)
			thingName = m_server;
		propertyName = pathName.substr(first + 1);
	}

	if (!thingName.empty() && !propertyName.empty())
	{
		for (auto& b : m_jsonData)
		{
			if (boost::regex_match(path, b.bloc))
			{
				blocjson = path.substr(first + strlen(G_OPC_Blocks) + 2);
				m_jsonDataByThing[thingName + "/" + b.name] = blocjson;
				break;
			}
			else
			{
				bool exit = false;
				for (auto& d : b.data)
				{
					boost::smatch m;
					if (boost::regex_match(propertyName, m, d.first))
					{
						propjson = propertyName;
						if (!d.second.empty())
							propjson = m.format(d.second);
						blocjson = m_jsonDataByThing[thingName + "/" + b.name];
						exit = true;
						break;
					}
				}
				if (exit)
					break;
			}
		}
	}
}

void ThingworxServer::queueDelayedWrite(Event::Ptr evnt)
{
	BlocContext* blocContext = getBlocContext();
	if (blocContext == nullptr || !blocContext->started)
	{
		ScopedLock sl(m_delayedWriteMutex);
		m_delayedWrite.push_back(evnt);
	}
	else
		blocContext->queue.push_back(evnt);
}

bool ThingworxServer::executeDelayedWrites(bool sync)
{
	bool ret = false;
	EventQueue delayedWrite;
	{
		ScopedLock sl(m_delayedWriteMutex);
		std::swap(m_delayedWrite, delayedWrite);
	}
	ret = !delayedWrite.empty();
	while (!delayedWrite.empty())
	{
		Event::Ptr evnt = delayedWrite.front();
		if (sync)
			evnt->process();
		else
			ThingworxServer::global().eventManager.pushEvent(evnt);
		delayedWrite.pop_front();
	}
	return ret;
}

unsigned __int64 ThingworxServer::filetimeToTimetMs(const FILETIME& ft)
{
	ULARGE_INTEGER ull = { ft.dwLowDateTime, ft.dwHighDateTime };

	return ull.QuadPart / 10000ULL - 11644473600000ULL;
}

DWORD EventManager::eventProcessing(LPVOID unused) volatile
{
	do {
		// Dépiler l'évenement
		Event::Ptr pEvent = pullEvent();

		// Traiter l'évenement
		try
		{
			pEvent->process();
		}
		catch (ServNT::Error & e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s") % e;
			pEvent->clean();
		}
	} while (!m_stopping);

	return 0;
}

} }
