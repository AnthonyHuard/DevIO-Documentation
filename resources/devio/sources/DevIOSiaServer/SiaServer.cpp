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

#pragma warning(disable: 4005 4251 4503 4800)

#include "SiaServer.h"
#include "EventSend.h"
#include "EventEndCreateVars.h"
#include "EventWriteVar.h"
#include "EventAcknowledgement.h"
#include "EventTimer.h"

extern "C" {
#define HSYSSEM HANDLE
#include <devio_srv.h>
}

extern "C" __declspec(dllimport) USHORT DevIOGetVersion(_PDEVIO_VERSION pDevIOVersion);

#include <codecvt>
#include <locale>

namespace DevIO { namespace SiaServer {

std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> strconverter;

SiaServer * SiaServer::pServer = 0;
SiaServer::ErrorMessageCacheMap SiaServer::errorMessageCache;
DevIOMutex SiaServer::errorMessageCacheMutex;

typedef void (SiaServer::*StartNextAction)();
template<class Event>
void processEventForSiaSocket(const Event & event, SiaServer & siaServer, SiaServer::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Socket.
	if (m_actions.empty())
	{
		// Reception d'un évenement inattendu
		SiaServer::global().logMessage("processEventForSiaSocket : unexpected event for Socket");
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction(event);
		if (result == Action::StillActive)
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}
	}
	catch (const ServNT::Error &e)
	{
		SiaServer::global().logMessage("processEventForSiaSocket : error while processing event for Socket");

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}
	catch (const std::exception &e)
	{
		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(siaServer.*startNextAction)();
}

const SiaServer::DataToFieldMap dataToFieldMap = {
		{ "Year" ,{ 1, DEVIO_DATA_INT, false } },
		{ "Month",{ 2, DEVIO_DATA_INT, false } },
		{ "Day",{ 3, DEVIO_DATA_INT, false } },
		{ "Hours",{ 4, DEVIO_DATA_INT, false } },
		{ "Minutes",{ 5, DEVIO_DATA_INT, false } },
		{ "Seconds",{ 6, DEVIO_DATA_INT, false } },
		{ "Millisecs",{ 7, DEVIO_DATA_INT, false } },
		{ "Timestamp",{ 8, DEVIO_DATA_INT, true } },
		{ "Date",{ 9, DEVIO_DATA_STRING, true } },
		{ "EquipmentName",{ 10, DEVIO_DATA_STRING, true } },
		{ "ServerName",{ 11, DEVIO_DATA_STRING, true } },
		{ "Now",{ 12, DEVIO_DATA_INT, false } },
		{ "NowSIA",{ 13, DEVIO_DATA_STRING, false } },
		{ "EquipmentAddress",{ 14, DEVIO_DATA_STRING, true } },
		{ "EquipmentParameters",{ 15, DEVIO_DATA_STRING, true } },
		{ "ServerVersion",{ 16, DEVIO_DATA_STRING, true } },
		{ "ObjectTypeName",{ 17, DEVIO_DATA_STRING, true } },
		{ "TimestampSIA",{ 18, DEVIO_DATA_STRING, true } },
};
typedef std::map<int, std::string> FieldToDataMap;
const FieldToDataMap fieldToDataMap = {
	{ 1, "Year" },
	{ 2, "Month" },
	{ 3, "Day" },
	{ 4, "Hours" },
	{ 5, "Minutes" },
	{ 6, "Seconds" },
	{ 7, "Millisecs" },
	{ 8, "Timestamp" },
	{ 9, "Date" },
	{ 10, "EquipmentName" },
	{ 11, "ServerName" },
	{ 12, "Now" },
	{ 13, "NowSIA" },
	{ 14, "EquipmentAddress" },
	{ 15, "EquipmentParameters" },
	{ 16, "ServerVersion" },
	{ 17, "ObjectTypeName" },
	{ 18, "TimestampSIA" },
};

const std::map<USHORT, std::string> devioTypes = {
	{ OPCDEVIO_DATA_BOOL, "bool" },
	{ OPCDEVIO_DATA_BYTE, "byte" },
	{ OPCDEVIO_DATA_CHAR, "char" },
	{ OPCDEVIO_DATA_USHORT, "ushort" },
	{ OPCDEVIO_DATA_SHORT, "short" },
	{ OPCDEVIO_DATA_INT, "int" },
	{ OPCDEVIO_DATA_UINT, "uint" },
	{ OPCDEVIO_DATA_ULONG, "ulong" },
	{ OPCDEVIO_DATA_LONG, "long" },
	{ OPCDEVIO_DATA_FLOAT, "float" },
	{ OPCDEVIO_DATA_DOUBLE, "double" },
	{ OPCDEVIO_DATA_STRING, "string" },
	{ OPCDEVIO_DATA_DAY_TIME, "day_time" },
	{ OPCDEVIO_DATA_ARRAY, "array" },
	//{ DEVIO_SERVER, "server" },
	//{ DEVIO_CHANNEL_INTERFACE, "channel interface" },
	//{ DEVIO_CHANNEL_PARAMETERS, "channel parameter" },
	//{ DEVIO_BOARD, "board" },
	//{ DEVIO_CHANNEL, "channel" },
	//{ DEVIO_EQUIPMENT_INTERFACE, "equipment interface" },
	//{ DEVIO_EQUIPMENT, "equipment" },
	//{ DEVIO_BLOC, "bloc" },
	//{ DEVIO_DATA_BOOL, "bool" },
	//{ DEVIO_DATA_BYTE, "byte" },
	//{ DEVIO_DATA_UCHAR, "uchar" },
	//{ DEVIO_DATA_CHAR, "char" },
	//{ DEVIO_DATA_USHORT, "ushort" },
	//{ DEVIO_DATA_SHORT, "short" },
	//{ DEVIO_DATA_UINT, "uInt" },
	//{ DEVIO_DATA_INT, "int" },
	//{ DEVIO_DATA_ULONG, "ulong" },
	//{ DEVIO_DATA_LONG, "long" },
	//{ DEVIO_DATA_FLOAT, "float" },
	//{ DEVIO_DATA_DOUBLE, "double" },
	//{ DEVIO_DATA_DAY_TIME, "day time" },
	//{ DEVIO_DATA_ARRAY, "array" },
	//{ DEVIO_DATA_STRING, "string" },
	//{ DEVIO_DATA_STRUCTURE, "structure" },
	//{ DEVIO_DATA_HISTORICAL, "historical" },
	//{ DEVIO_DATA_HISTORICALS_RECORDS, "historical record" },
	//{ DEVIO_DATA_FILE, "file" },
	//{ DEVIO_DATA_PHYSICAL, "physical" },
	//{ DEVIO_DATA_LOGICAL, "logical" },
	//{ DEVIO_DATA_ALARM, "alarm" },
	//{ DEVIO_DATA_COUNTER, "counter" },
	//{ DEVIO_DATA_CHRONOMETER, "chronometer" },
	//{ DEVIO_OBJECTS_ANALOG, "Class,  Analog" },
	//{ DEVIO_OBJECTS_LOGICAL, "Class,  Logical" },
	//{ DEVIO_OBJECTS_ARRAY, "Class,  Array" },
	//{ DEVIO_OBJECTS_INTEGER, "Class,  Integer" },
	//{ DEVIO_OBJECTS_REAL, "Class,  Real" },
	//{ DEVIO_TASK, "task" },
	//{ DEVIO_GROUP, "group" },
	//{ DEVIO_GROUP_CONTEXT, "context group" },
	//{ DEVIO_DATA_BOOL_2_DOUBLE, "bool->double" },
	//{ DEVIO_DATA_BYTE_2_DOUBLE, "byte->double" },
	//{ DEVIO_DATA_UCHAR_2_DOUBLE, "uchar->double" },
	//{ DEVIO_DATA_CHAR_2_DOUBLE, "char->double" },
	//{ DEVIO_DATA_USHORT_2_DOUBLE, "ushort->double" },
	//{ DEVIO_DATA_SHORT_2_DOUBLE, "short->double" },
	//{ DEVIO_DATA_UINT_2_DOUBLE, "uInt->double" },
	//{ DEVIO_DATA_INT_2_DOUBLE, "int->double" },
	//{ DEVIO_DATA_ULONG_2_DOUBLE, "uLong->double" },
	//{ DEVIO_DATA_LONG_2_DOUBLE, "long->double" },
	//{ DEVIO_DATA_FLOAT_2_DOUBLE, "float->double" },
	//{ DEVIO_DATA_DOUBLE_2_DOUBLE, "double->double" },
};

const std::set<std::string> modelNames = {"data"};

DWORD SiaServer::m_allocBlocContext = TLS_OUT_OF_INDEXES;

SiaServer::SiaServer()
	: m_stopThreads(false)
	, m_stopServer(false)
	, m_logFile(0)
	, m_logFileCount(0)
	, m_logBufferSize(0x100000)
	, m_logBufferFlush(false)
	, m_hasPublishingManager(true)
	, m_pushPeriod(45)
	, m_server("DevIOSiaServer")
	, m_encryptionKey("")
	, m_logLevel(0)
	, m_maxValuesPerMessage(2000)
	, m_sequence(0)
	, m_maxRetry(1)
	, m_ackTimeout(10)
	, m_maxFrameForBackup(5)
	, m_backupFrameCounter(0)
{
	time(&m_logTime);
	InitializeSRWLock(&m_srwLock);
}

struct DevIOInterface {
	DevIOInterface() = default;
	static int getDataParameters(lua_State* L) {
		return SiaServer::global().getDataParameters(L);
	}
};

int SiaServer::getDataParameters(lua_State* L)
{
	int argIndex = 1;
	std::string equipmentName;
	if (lua_isstring(L, argIndex))
		equipmentName = lua_tostring(L, argIndex);
	argIndex += 1;

	if (equipmentName.empty())
	{
		SiaServer::global().logMessage("getDataParameters : equipment name not found");
		return 0;
	}

	std::string dataName;
	if (lua_isstring(L, argIndex))
		dataName = lua_tostring(L, argIndex);
	argIndex += 1;

	if (dataName.empty())
	{
		SiaServer::global().logMessage("getDataParameters : data name not found");
		return 0;
	}

	_DEVIO_PASSPORT sdataPassport;
	CHAR pszName[DEVIO_LEN_OBJECT_LONG_NAME + 1];
	sprintf(pszName, "%s%c%s", equipmentName.c_str(), DEVIO_LONG_NAME_SEPARATION_CHAR, dataName.c_str());
	if (DevIOGetPassport(pszName, DEVIO_NO_HANDLE, &sdataPassport) == DEVIO_NOT_FOUND)
		return 1;

	std::string dataParameters = (PCSTR)sdataPassport.sMem.psData->sHeaderIO.aucParameters;
	lua_pushstring(L, dataParameters.c_str());
	return 1;
}

std::string SiaServer::getValue(const ModelConfig* model, const Equipment& eq, int position, OPCInfo& opcInfo)
{
	return getValue(model, eq, position, opcInfo, boost::regex(), std::string(), 0);
}

std::string SiaServer::getValue(const ModelConfig* model, const Equipment& eq, int position, OPCInfo& opcInfo, boost::regex const& re, std::string const& format, int count)
{
	std::ostringstream val;
	switch (position)
	{
	case 1: //Year
		val << opcInfo.getYear();
		break;
	case 2: // Month
		val << opcInfo.getMonth();
		break;
	case 3: // Day
		val << opcInfo.getDay();
		break;
	case 4: // Hours
		val << opcInfo.getHours();
		break;
	case 5: // Minutes
		val << opcInfo.getMinutes();
		break;
	case 6: // Seconds
		val << opcInfo.getSeconds();
		break;
	case 7: // Millisecs
		val << opcInfo.getMilliseconds();
		break;
	case 8: // Timestamp
		val << opcInfo.getTimestamp();
		break;
	case 9: //Date
		val << prepareDate(model, eq, opcInfo);
		break;
	case 10: // EquipmentName
		val << eq.name();
		break;
	case 11: // ServerName
		val << getServerName();
		break;
	case 12: // Now
	{
		FILETIME systime;
		::GetSystemTimeAsFileTime(&systime);
		val << filetimeToTimetMs(systime);
		break;
	}
	case 13: // NowSIA
	{
		val << prepareNowSia();
		break;
	}
	case 14: // EquipmentAddress
		val << eq.address();
		break;
	case 15: // EquipmentParameters
		val << eq.parameters();
		break;
	case 16: // ServerVersion
		val << getServerVersion();
		break;
	case 17: // ObjectTypeName
	{
		auto ti = devioTypes.find(opcInfo.objectType);
		val << (ti == devioTypes.end()) ? "unknown" : ti->second;
		break;
	}
	case 18: // TimestampSIA
	{
		val << prepareTimestampSia(opcInfo);
		break;
	}
	default:
		break;
	}

	return val.str();
}

void SiaServer::logMessage(const std::string& message)
{
	SYSTEMTIME systime;
	::GetLocalTime(&systime);

	std::ostringstream msg;
	const auto w2 = std::setw(2);
	msg << std::setw(4) << std::setfill('0') << systime.wYear
		<< w2 << std::setfill('0') << systime.wMonth
		<< w2 << std::setfill('0') << systime.wDay << " "
		<< w2 << std::setfill('0') << systime.wHour
		<< w2 << std::setfill('0') << systime.wMinute
		<< w2 << std::setfill('0') << systime.wSecond << "."
		<< w2 << std::setfill('0') << systime.wMilliseconds << " "
		<< message;

	logFunction((char*)msg.str().c_str());
}

void SiaServer::logFunction(char* message)
{
	if (m_stopServer)
		return;

	if (m_logFile == 0 || m_logMessageCount > 65536)
	{
		// Implement a exclusive Lock (Write Lock)
		AcquireSRWLockExclusive(&m_srwLock);

		if (m_logFile == 0 || m_logMessageCount > 65536)
		{
			if (m_logFile != 0) fclose(m_logFile);
			std::ostringstream oss;
			oss << m_logDirectory << "\\DevIOSiaServer_" << m_logTime << "_" << m_logFileCount << ".log";

			m_logFileCount += 1;
			m_logMessageCount = 0;
			if (m_logFile != 0) fclose(m_logFile);

			m_logFile = fopen(oss.str().c_str(), "w");
			if (m_logBuffer.get() == 0)
				m_logBuffer.reset(new char[m_logBufferSize]);
			setvbuf(m_logFile, m_logBuffer.get(), _IOFBF, m_logBufferSize);
		}

		// Unlock the resources
		ReleaseSRWLockExclusive(&m_srwLock);
	}

	if (m_logFile != 0)
	{
		// Implement a shared Lock (Read Lock)
		AcquireSRWLockShared(&m_srwLock);

		fprintf(m_logFile, "%s\n", message); 
		if (m_logBufferFlush)
			fflush(m_logFile);
		m_logMessageCount += 1;

		// Unlock the resources
		ReleaseSRWLockShared(&m_srwLock);
	}
}

std::string SiaServer::formatErrorMessage(DWORD error)
{
	DevIOScopedLock sl(errorMessageCacheMutex);

	ErrorMessageCacheMap::iterator ii = errorMessageCache.find(error);
	if (ii != errorMessageCache.end())
		return ii->second;

	std::ostringstream oss;
	LPSTR lpBuffer = 0;
	if (FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_MAX_WIDTH_MASK,
		0, error, 0, (LPSTR)&lpBuffer, 0, 0) != 0 && lpBuffer != 0)
	{
		oss << std::dec << error << " (" << lpBuffer << ")";
		errorMessageCache[error] = oss.str();
		LocalFree(lpBuffer);
		return errorMessageCache[error];
	}
	if (lpBuffer != 0)
		LocalFree(lpBuffer);

	oss << std::dec << error;
	errorMessageCache[error] = oss.str();
	return oss.str();
}

bool SiaServer::parseConfigFile(const std::string& file)
{
	std::ifstream xmlFile(file);
	if (!xmlFile)
		return false;

	boost::property_tree::ptree pt;
	boost::property_tree::read_xml(xmlFile, pt);

	boost::regex numeric("[0-9]+");
	std::string period = pt.get("DevIOSiaServer.<xmlattr>.period", "45");
	if (period != "" && boost::regex_match(period, numeric))
		m_pushPeriod = atoi(period.c_str());
	else
	{
		logMessage("Failed to parse config file: invalid period value");
		return false;
	}

	std::string logBufferFlush = pt.get("DevIOSiaServer.<xmlattr>.logFlush", "false");
	if (_stricmp(logBufferFlush.c_str(), "true") == 0)
		m_logBufferFlush = true;

	m_server = pt.get("DevIOSiaServer.<xmlattr>.server", "DevIOSiaServer");
	m_backupAddress = pt.get("DevIOSiaServer.<xmlattr>.backupAddress", "");
	m_address = pt.get("DevIOSiaServer.<xmlattr>.address", "");
	if (m_address.empty()) return false;

	std::string port = pt.get("DevIOSiaServer.<xmlattr>.port", "");
	if (port.empty()) return false;
	if (boost::regex_match(port, numeric))
		m_port = atoi(port.c_str());
	
	std::string listenPort = pt.get("DevIOSiaServer.<xmlattr>.listenPort", "");
	if (listenPort != "" && boost::regex_match(listenPort, numeric))
		m_listenPort = atoi(listenPort.c_str());

	std::string msgSize = pt.get("DevIOSiaServer.<xmlattr>.maxValuesPerMessage", "2000");
	if (msgSize != "" && boost::regex_match(msgSize, numeric))
		m_maxValuesPerMessage = atoi(msgSize.c_str());
	else
		return false;

	std::string maxFrameForBackup = pt.get("DevIOSiaServer.<xmlattr>.maxFrameForBackup", "5");
	if (maxFrameForBackup != "" && boost::regex_match(maxFrameForBackup, numeric))
		m_maxFrameForBackup = atoi(maxFrameForBackup.c_str());

	// encryptionKey : clé de cryptage, si aucune clé n'est spécifiée, la frame envoyée est non cryptée(si présent, est 128, 192 ou 256 bits FIPS 197 (AES))
	m_encryptionKey = pt.get("DevIOSiaServer.<xmlattr>.encryptionKey", "");

	std::string ackTimeout = pt.get("DevIOSiaServer.<xmlattr>.ackTimeout", "10");
	if (ackTimeout != "" && boost::regex_match(ackTimeout, numeric))
		m_ackTimeout = atoi(ackTimeout.c_str());

	std::string maxRetry = pt.get("DevIOSiaServer.<xmlattr>.maxRetry", "1");
	if (maxRetry != "" && boost::regex_match(maxRetry, numeric))
		m_maxRetry = atoi(maxRetry.c_str());

	try
	{
		for (boost::property_tree::ptree::value_type const& m: pt.get_child("DevIOSiaServer"))
		{
			if (m.first == "Model")
			{
				ModelConfig::Ptr config = std::make_shared<ModelConfig>();
				if (!parseModel(*config, m.second))
					return false;
				m_modelConfigList[config->name].push_back(config);
			}
			else if (m.first == "Ignore")
			{
				if (!parseIgnoredData(m.second))
					return false;
			}
		}
	}
	catch (std::exception const& exc)
	{
		logFunction((char*)exc.what());
		return false;
	}

	return true;
}

void SiaServer::luaPrint(std::string const& str)
{
	SiaServer::global().logMessage((boost::format("LUA print : %1%") % str).str());
}

bool SiaServer::parseModel(ModelConfig &model, const boost::property_tree::ptree& m, bool one)
{
	try
	{
		std::string name = m.get("<xmlattr>.name", "");
		if (name.empty() || modelNames.find(name) == modelNames.end())
		{
			logMessage((boost::format("parseModel : model name <%s> not found or invalid") % name).str());
			return false;
		}
		model.name = name;
		model.option = m.get("<xmlattr>.option", "");

		for (boost::property_tree::ptree::value_type const& e: m)
		{
			if (e.first == "Date") //Date format
			{
				std::string date = e.second.get("<xmlattr>.format", "");
				model.dateFormat = date;
			}
			else if (e.first == "Script")
			{
				sol::state& lua = model.lua;
				lua.open_libraries(sol::lib::base, sol::lib::table, sol::lib::math, sol::lib::bit32, sol::lib::io, sol::lib::os, sol::lib::string, sol::lib::utf8, sol::lib::package);

				auto globals = lua.create_table();
				lua["globals"] = globals;
				lua["print"] = &SiaServer::luaPrint;
				lua["out"] = &SiaServer::luaPrint;
				lua.new_usertype<DevIOInterface>("DevIO",
					"getDataParameters", &DevIOInterface::getDataParameters);
				// load script without execute
				model.luaScript = lua.load(e.second.data());
				if (!model.luaScript.valid())
				{
					sol::error err = model.luaScript;
					logMessage((boost::format("parseModel : LUA script error -> %1%") % err.what()).str());
					return false;
				}
			}
			else if (e.first == "Ignore")
			{
				std::string eqName = e.second.get("<xmlattr>.equipmentName", "");
				if (!eqName.empty())
					model.equipments.insert(eqName);
			}
		}
	}
	catch (std::exception const& exc)
	{
		logFunction((char*)exc.what());
		return false;
	}

	return true;
}

ModelConfig::Ptr SiaServer::selectModel(const std::string &name, const std::string &equipementName) const
{
	auto ii = m_modelConfigList.find(name);
	if (ii == m_modelConfigList.end())
		return ModelConfig::Ptr();
	for (ModelConfig::Ptr m : ii->second)
		return m;

	return ModelConfig::Ptr();
}

bool SiaServer::parseIgnoredRW(IgnoredSet& ignored, const boost::property_tree::ptree& e)
{
	try
	{
		std::string ignoredName = e.get("<xmlattr>.name", "");
		if(ignoredName != "")
			ignored.insert(ignoredName);
	}
	catch (std::exception const& exc)
	{
		logFunction((char*)exc.what());
		return false;
	}

	return true;

}

bool SiaServer::parseIgnoredData(const boost::property_tree::ptree& e)
{
	try
	{
		std::string ignorename = e.get("<xmlattr>.name", "");
		if (ignorename != "")
		{
			std::string path = e.get("<xmlattr>.path", ".*");
			m_ignoredDataList.push_back(Ignore(ignorename, path));
		}
	}
	catch (std::exception const& exc)
	{
		logFunction((char*)exc.what());
		return false;
	}

	return true;
}

int SiaServer::initServer(OPCINIT& sInit)
{
	//Sleep(30000);
	pServer = this;
	m_initStructure = sInit;
	// ne plus utiliser sInit à partir de ce point

	m_pathBase = std::string(m_initStructure.achPathBase) + "\\";
	m_pathBin = std::string(m_initStructure.achPathBin) + "\\";
	m_logDirectory = m_pathBin + "..\\log";
	time(&m_logTime);

	m_pathConfigFile = m_pathBase + "DevIOSiaServer.xml";
	struct stat fs;
	if (stat(m_pathConfigFile.c_str(), &fs) != 0)
		m_pathConfigFile = m_pathBin + "DevIOSiaServer.xml";

	logMessage((boost::format("initServer: %1%") % m_server).str());
	logMessage((boost::format("initServer: config file %1%") % m_pathConfigFile).str());
	if (!parseConfigFile(m_pathConfigFile))
		return OPC_ERR_LOAD;
	
	SIASERVER_TRACE_LEVELS level = SIASERVER_TRACE_MESSAGES;
	switch (m_initStructure.usLogging)
	{
		case 0: level = SIASERVER_TRACE_MESSAGES; break;
		default:
			break;
	}
	m_logLevel = level;

	logMessage((boost::format("initServer: maxRetry %1%") % m_maxRetry).str());
	logMessage((boost::format("initServer: ackTimeout %1%") % m_ackTimeout).str());
	logMessage((boost::format("initServer: address %1%") % m_address).str());
	if (!m_backupAddress.empty()) logMessage((boost::format("initServer: backup address %1%") % m_backupAddress).str());

	WSADATA wsaData;
	WORD wVersionRequested = MAKEWORD(2, 2);
	int nbBytes = WSAStartup(wVersionRequested, &wsaData);
	if (nbBytes != 0)
	{
		logMessage((boost::format("initServer: WSAStartup %d") % nbBytes).str());
		return OPC_ERR_LOAD;
	}

	m_siaSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (m_siaSocket == INVALID_SOCKET)
	{
		logMessage((boost::format("initServer: socket( AF_INET, SOCK_DGRAM, IPPROTO_UDP ) failed")).str());
		return OPC_ERR_LOAD;
	}

	if (!getPrincipalAdrr() || !getBackupAdrr())
		return OPC_ERR_LOAD;

	if (!bindOnPort())
		return OPC_ERR_LOAD;
	
	boost::shared_ptr<DevIO::kit::Thread> thread(new DevIO::kit::Thread);
	thread->start(this, &SiaServer::sendSiaFrames);
	m_threadPool.push_back(thread);

	thread.reset(new DevIO::kit::Thread);
	thread->start(this, &SiaServer::receiveSiaFrames);
	m_threadPool.push_back(thread);

	eventManager.startEventProcessing();
	return OPC_OK;
}

bool SiaServer::getPrincipalAdrr()
{
	m_principal = { 0 };
	m_principal.sin_family = AF_INET;
	m_principal.sin_port = htons(m_port);
	return getAdrrInfo(m_principal, m_address);
}

bool SiaServer::getBackupAdrr()
{
	if (m_backupAddress.empty()) return true;
	m_backup = { 0 };
	m_backup.sin_family = AF_INET;
	m_backup.sin_port = htons(m_port);
	return getAdrrInfo(m_backup, m_backupAddress);
}

bool SiaServer::getAdrrInfo(sockaddr_in& sockAddr, const std::string& serverAddress)
{
	boost::asio::ip::address addr;
	boost::system::error_code error;
	addr.from_string(serverAddress, error);
	if (error)
	{
		struct addrinfo hints;
		memset(&hints, 0, sizeof hints);
		hints.ai_family = AF_INET;
		hints.ai_socktype = SOCK_DGRAM;
		hints.ai_flags = IPPROTO_UDP;

		struct addrinfo *servinfo;
		if (getaddrinfo((PCSTR)serverAddress.c_str(), 0, &hints, &servinfo) != 0)
		{
			int error = WSAGetLastError();
			logMessage((boost::format("initServer: getaddrinfo failed %d, " PRERROR "")
				% error
				% FORMAT_ERROR_MESSAGE(error)).str());
			return false;
		}

		while (servinfo)
		{
			if (servinfo->ai_addr->sa_family == AF_INET)
				sockAddr.sin_addr = reinterpret_cast<const sockaddr_in &>(*servinfo->ai_addr).sin_addr;
			servinfo = servinfo->ai_next;
		}
	}
	else
		inet_pton(AF_INET, (PCSTR)serverAddress.c_str(), &(sockAddr.sin_addr));

	return true;
}

bool SiaServer::bindOnPort()
{
	int listenPort = (m_listenPort != 0) ? m_listenPort : m_port;
	m_listener = { 0 };
	m_listener.sin_family = AF_INET;
	m_listener.sin_addr.s_addr = htonl(INADDR_ANY);
	m_listener.sin_port = htons((unsigned short)listenPort);

	if (bind(m_siaSocket, reinterpret_cast<sockaddr *>(&m_listener), sizeof(m_listener)) == SOCKET_ERROR)
	{
		int error = WSAGetLastError();
		logMessage((boost::format("initServer: bind failed %d, " PRERROR "")
			% error
			% FORMAT_ERROR_MESSAGE(error)).str());
		return false;
	}
	
	logMessage((boost::format("initServer: listening on port %1%") % listenPort).str());
	return true;
}

int SiaServer::startServer()
{
	return OPC_OK;
}

DWORD SiaServer::sendSiaFrames(LPVOID unused)
{
	bool stopThread = false;
	while (!stopThread)
	{
		AsyncJobList asyncJobList;
		bool c = true;
		if (c)
		{
			bool hasMessages = true;
			if (m_hasPublishingManager)
			{
				hasMessages = executeDelayed(asyncJobList, true);
			}

			if (hasMessages)
			{
				//send frame 
				send(asyncJobList);
			}

			stopThread = m_stopThreads && !hasMessages;
		}
		else if (m_stopThreads && !c)
			stopThread = true;

		Sleep(m_pushPeriod);
	}

	return OPC_OK;
}

DWORD SiaServer::receiveSiaFrames(LPVOID unused)
{
	// Message d'acquittement ACK - OK
	// Message d'acquittement - Pas supporté / pas connu
	// Message d'acquittement - PAS OK
	// Commande - Les commandes simples sont envoyées par le récepteur au transmetteur à la place d'un message d'acquittement provoqué par un polling ou un message d'alarme.
	while (!m_stopThreads)
	{
		const unsigned int MAX_BUF_LENGTH = 4096;
		char buffer[MAX_BUF_LENGTH];
		sockaddr_in from = { 0 };
		int fromLen = sizeof(from);
		int bytesReceived = recvfrom(m_siaSocket, &buffer[0], MAX_BUF_LENGTH, 0 , reinterpret_cast<struct sockaddr *>(&from), &fromLen);
		if (bytesReceived  <= 0)
		{
			int error = WSAGetLastError();
			logMessage((boost::format("receiveSiaFrames: recvfrom failed %d, " PRERROR "")
				% error
				% FORMAT_ERROR_MESSAGE(error)).str());
			continue;
		}

		std::string frame;
		frame.assign(buffer, bytesReceived);
		if ((from.sin_addr.s_addr == m_principal.sin_addr.s_addr) && (from.sin_port == m_principal.sin_port) && m_backupFrameCounter == 0)
			eventManager.pushEvent(new EventAcknowledgement(frame, from, false));
		else if (!m_backupAddress.empty() && (from.sin_addr.s_addr == m_backup.sin_addr.s_addr) && (from.sin_port == m_backup.sin_port) && m_backupFrameCounter > 0)
			eventManager.pushEvent(new EventAcknowledgement(frame, from, true));
		else
		{
			char address[INET_ADDRSTRLEN];
			inet_ntop(AF_INET, &(from.sin_addr), address, INET_ADDRSTRLEN);
			logMessage((boost::format("receiveSiaFrames: receive frame from [%1%:%2%] %3% rejected")
				% address
				% ntohs(from.sin_port)
				% siaReplace(frame)).str());
		}	
	}
	return OPC_OK;
}

void SiaServer::executeScript(ModelConfig::Ptr modelConfig, OPCInfoList opcInfo)
{
	try
	{
		sol::state& lua = modelConfig->lua;
		for (auto it = opcInfo.begin(); it != opcInfo.end(); ++it)
		{
			std::string equipmentName = it->first->name();
			EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
			if (equi == m_oldEquipments.end())
			{
				logMessage((boost::format("executeScript: equipment name %1% not found") 
					% equipmentName.c_str()).str());
				continue;
			}

			Equipment::Ptr equipment = equi->second;
			auto input = lua.create_table(0, 8);
			input["equipmentParameters"] = equipment->equipmentParameters();
			input["equipmentName"] = equipment->name();
			input["equipmentAddress"] = equipment->address();
			input["dataName"] = it->second.name;
			input["dataAddress"] = it->second.address;
			input["dataValue"] = it->second.sValue;
			input["dataState"] = it->second.state;
			input["timestamp"] = prepareTimestampSia(it->second); // l'heure de survenance

			auto ti = devioTypes.find(it->second.objectType);
			input["dataType"] = (ti == devioTypes.end()) ? "unknown" : ti->second;
			lua["input"] = input;

			auto result = modelConfig->luaScript(); // execute script
			if (result.valid()) // Call succeeded
			{	
				sol::optional<sol::table> siaParams = result;
				if (siaParams)
				{
					sol::table& parameters = *siaParams;
					std::string siaToken;
					sol::optional<std::string> token = parameters["token"];
					if (token)  siaToken = *token;

					std::string frame = "";
					FrameInfo frameInfo;
					if (siaToken == "NULL")
						frame = pollingMessage(parameters, frameInfo);
					else
						frame = alarmMessage(parameters, frameInfo);
	
					send(frame, frameInfo);
				}
			}
			else
			{
				sol::error err = result;
				logMessage((boost::format("executeScript : LUA runtime error for %1% -> %2%")
					% it->second.name.c_str()
					% err.what()).str());
			}
		}
	}
	catch (sol::error& e)
	{
		logMessage((boost::format("executeScript: %1%") % e.what()).str());
	}
	catch (std::exception const& e)
	{
		logMessage((boost::format("executeScript: %1%") % e.what()).str());
	}
	catch (...) {}
}

std::string SiaServer::alarmMessage(sol::table& parameters, FrameInfo& frameInfo)
{
	std::stringstream alarm;
	// "id": Code identifiant le format d’entrée
	// un paquet SIA DCS non crypté utiliserait le jeton "SIA-DCS" et un paquet SIA DCS chiffré utiliserait le jeton "*SIA-DCS".
	alarm << '"';
	if (!m_encryptionKey.empty()) alarm << '*';
	sol::optional<std::string> token = parameters["token"];
	alarm << *token;
	alarm << '"';
	// seq: Numéro de séquence (numéro de séquence appliqué par PE)
	// si message NAK, PE répétera l'événement rapport(sans incrémenter le numéro de séquence).
	// sorsque le numéro de séquence est 9999, le numéro de séquence suivant est 0001.
	{
		ScopedLock sl(m_sequenceMutex);
		if (m_sequence >= 9999)
			m_sequence = 0;
		++m_sequence;
		std::stringstream seq;
		seq << std::setw(4) << std::setfill('0') << std::uppercase << m_sequence;

		alarm << seq.str();
		frameInfo.sequence = seq.str();
	}
	// Rrcvr: Identifiant du récepteur
	// Lorsque le PE n'a pas besoin de transmettre de numéro de récepteur, rien ne sera transmis pour cet élément.
	sol::optional<std::string> rcvr = parameters["rcvr"];
	if (rcvr)
	{
		alarm << 'R' << *rcvr;
		frameInfo.receiver = *rcvr;
	}
	// pref: Préfixe
	// « L0 », lorsque le PE n'a pas besoin de transmettre de préfixe de compte.
	sol::optional<std::string> pref = parameters["pref"];
	alarm << 'L' << (pref ? *pref : "0");
	frameInfo.pref = pref ? *pref : "0";
	// acct: Identifiant du transmetteur
	sol::optional<std::string> acct = parameters["acct"];
	if (acct)
	{
		alarm << '#' << *acct;
		frameInfo.acct = *acct;
	}
	// pad: Caractères de remplissage (uniquement quand le message est crypté). 
	// données pseudo-aléatoires (pad) de sorte que le nombre d'octets de la région cryptée est un multiple pair de 16 (sauf "|" (124, x7C), "[" (91, x5B) ou "]" (93, x5D))
	// data: Champ de données
	sol::optional<sol::table> data = parameters["data"];
	if (data)
	{
		sol::table& d = *data;
		for (auto v : d)
		{
			sol::object val = v.second;
			if (val.is<std::string>())
				alarm << '[' << val.as<std::string>() << ']';
		}
	}
	// timestamp: Horodatage, heure de transmission du message(requis si le message est crypté).
	alarm << prepareNowSia();
	return alarm.str();
}

std::string SiaServer::pollingMessage(sol::table& parameters, FrameInfo& frameInfo)
{
	std::stringstream polling;
	polling << '"';
	if (!m_encryptionKey.empty()) polling << '*';
	polling << "NULL";
	polling << '"';
	// seq: Numéro de séquence (numéro de séquence appliqué par PE)
	// Le numéro de séquence 0000 est réservé pour les messages de supervision (NULL)
	polling << "0000";
	frameInfo.sequence = "0000";
	//Rrcvr: Identifiant du récepteur
	sol::optional<std::string> receiver = parameters["rcvr"];
	if (receiver)
	{
		polling << "R" << *receiver;
		frameInfo.receiver = *receiver;
	}
	// pref: Préfixe
	// « L0 », lorsque le PE n'a pas besoin de transmettre de préfixe de compte.
	// acct: Identifiant du transmetteur (DevIOSiaServer)
	sol::optional<std::string> pref = parameters["pref"];
	polling << 'L' << (pref ? *pref : "0");
	frameInfo.pref = pref ? *pref : "0";
	// acct: Identifiant du transmetteur
	sol::optional<std::string> acct = parameters["acct"];
	if (acct)
	{
		polling << '#' << *acct;
		frameInfo.acct = *acct;
	}
	// pad : Caractères de remplissage (uniquement quand le message est crypté).
	// données pseudo-aléatoires (pad) de sorte que le nombre d'octets de la région cryptée est un multiple pair de 16 (sauf "|" (124, x7C), "[" (91, x5B) ou "]" (93, x5D))

	if (m_encryptionKey.empty()) polling << "[]";
	// timestamp: Horodatage, heure de transmission du message(requis si le message est crypté).
	polling << prepareNowSia();
	return polling.str();
}

unsigned short SiaServer::crc16(const std::string& data)
{	
	// Algorithm : crc_16_type( CRC-16/ARC)
	std::vector<byte> vec(data.begin(), data.end());
	boost::crc_optimal<16, 0x8005, 0, 0, true, true> crc_16_type;
	crc_16_type.process_bytes(reinterpret_cast<const char*>(&vec[0]), vec.size());
	boost::uint16_t crc_16 = crc_16_type.checksum();
	return crc_16;
}

void SiaServer::send(const std::string& data, FrameInfo& frameInfo)
{
	std::stringstream frame;
	// <LF><crc><0LLL>... <CR>
	// LF (LineFeed)
	frame << '\n';
	// CRC: XXXX  le CRC est calculé après le cryptage du message (for the characters “token” through ])
	// Si la transmission est non cryptée, le hachage est obligatoire (pas de réponse à un message avec un CRC échoué)
	if (!m_encryptionKey.empty()) frame << "XXXX";
	else 
		frame << std::hex << std::setfill('0') << std::setw(4) << std::uppercase << crc16(data); // hachage crc-16
	// LLL: Longueur du message
	frame << std::hex << std::setfill('0') << std::setw(4) << std::uppercase << (UINT)data.length();
	frame << data;
	// CR (Carriage Return)
	frame << '\r';

	eventManager.pushEvent(new EventSend(frame.str(), frameInfo));
}

void SiaServer::processEvent(const EventAcknowledgement& evnt)
{
	if (m_actions.empty())
	{
		char address[INET_ADDRSTRLEN];
		sockaddr_in from = evnt.sockaddr();
		inet_ntop(AF_INET, &(from.sin_addr), address, INET_ADDRSTRLEN);
		logMessage((boost::format("processEvent: unexpected EventAcknowledgement from [%1%:%2%] %3%") 
			% address
			% ntohs(from.sin_port)
			% siaReplace(evnt.frame())).str());
		return;
	}

	processEventForSiaSocket(evnt, *this, m_actions, &SiaServer::startNextAction);
}

void SiaServer::processEvent(const EventTimer & evnt)
{
	if (!m_timer || !evnt.isGeneratedBy(*m_timer)) return;

	processEventForSiaSocket(evnt, *this, m_actions, &SiaServer::startNextAction);
}

void SiaServer::timerTimeout(const DevIOTimerEvent & event)
{
	eventManager.pushEvent(new EventTimer(event));
}

void SiaServer::startTimer(unsigned long delay)
{
	if (delay == 0)
		delay = m_ackTimeout;

	logMessage((boost::format("startTimer: waiting %1% s") % delay).str());
	if (!m_timer) m_timer = new DevIOTimer(this, &SiaServer::timerTimeout);
	m_timer->start(delay * 1000UL);
}

void SiaServer::restartTimer()
{
	if (m_ackTimeout == 0) return;
	logMessage((boost::format("startTimer: waiting %1% s") % m_ackTimeout).str());
	if (!m_timer)
	{
		m_timer = new DevIOTimer(this, &SiaServer::timerTimeout);
		m_timer->start(m_ackTimeout * 1000UL);
		return;
	}
	m_timer->restart();
}

void SiaServer::stopTimer()
{
	if (m_timer)
	{
		delete m_timer;
		m_timer = 0;
	}
}

void SiaServer::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push(action);

	if (m_actions.size() == 1)
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}

void SiaServer::startNextAction()
{
	while (!m_actions.empty())
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if (result == Action::StillActive)
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}
		}
		catch (const ServNT::Error &e)
		{
			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}
		catch (const std::exception &e)
		{
			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void SiaServer::send(AsyncJobList& asyncJobList)
{
	for (AsyncJob& i1 : asyncJobList)
	{
		for (auto& i2 : i1.opcValueList)
		{
			if (!i2.first)
				break;

			executeScript(i2.first, i2.second);
		}	
	}
}

std::string SiaServer::prepareNowSia()
{
	//The format of sia timestamp is: “_HH:MM:SS,MM-DD-YYYY”
	SYSTEMTIME systime;
	::GetSystemTime(&systime);
	const auto w2 = std::setw(2);
	std::ostringstream oss;
	oss << '_'
		<< std::setfill('0')
		<< w2 << systime.wHour << ':'
		<< w2 << systime.wMinute << ':'
		<< w2 << systime.wSecond << ','
		<< w2 << systime.wMonth << '-'
		<< w2 << systime.wDay << '-'
		<< std::setw(4) << systime.wYear;
	return oss.str();
}

std::string SiaServer::prepareTimestampSia(OPCInfo& opcInfo)
{
	//The format of sia timestamp is: “_HH:MM:SS,MM-DD-YYYY”
	const auto w2 = std::setw(2);
	std::ostringstream oss;
	oss << '_'
		<< std::setfill('0')
		<< w2 << opcInfo.getHours() << ':'
		<< w2 << opcInfo.getMinutes() << ':'
		<< w2 << opcInfo.getSeconds() << ','
		<< w2 << opcInfo.getMonth() << '-'
		<< w2 << opcInfo.getDay() << '-'
		<< std::setw(4) << opcInfo.getYear();
	return oss.str();
}

std::string SiaServer::prepareDate(const ModelConfig* model, const Equipment& eq, OPCInfo& opcInfo)
{
	std::string date = model->dateFormat;
	replace(model, date, eq, opcInfo);
	return date;
}

void SiaServer::replace(const ModelConfig* model, std::string& strToReplace, const Equipment& eq, OPCInfo& opcInfo)
{
	for (auto di : dataToFieldMap)
	{
		std::string::size_type pos;
		if ((pos = strToReplace.find("$" + di.first)) != std::string::npos)
			replaceAll(strToReplace, "$" + di.first, getValue(model, eq, di.second.id, opcInfo));
	}
}

std::string SiaServer::siaReplace(const std::string& frame)
{
	std::string frameToReplace = frame;
	const boost::regex ack("\n(.*)\r");
	boost::smatch match;
	if (!boost::regex_search(frameToReplace, match, ack))
	{
		return frameToReplace;
	}
		
	std::string lf = "\n"; // Begin Message
	frameToReplace.replace(0, lf.length(), "[0A]");
	
	std::string cr = "\r"; // End Message 
	frameToReplace.replace(frameToReplace.length() - cr.length(), cr.length(), "[0D]");

	return frameToReplace;
}

std::string SiaServer::getServerName()
{
	if (m_serverName.empty())
	{
		std::string serverName;
		ULONG	ulLength = MAX_COMPUTERNAME_LENGTH + 1;
		std::unique_ptr<wchar_t> buffer(new wchar_t[ulLength]);
		if (GetComputerName(buffer.get(), &ulLength) != 0)
		{
			std::wstring ws(buffer.get());
			serverName = strconverter.to_bytes(ws);
		}

		m_serverName = serverName;
	}
	return m_serverName;
}

std::string SiaServer::getServerVersion()
{
	if (m_serverVersion.empty())
	{
		_DEVIO_VERSION sDevIOVersion;
		DevIOGetVersion(&sDevIOVersion);
		std::ostringstream oss;
		oss << sDevIOVersion.usVersion << "." << sDevIOVersion.usRevision << "-" << sDevIOVersion.achPackNumber;
		m_serverVersion = oss.str();
	}
	return m_serverVersion;
}

void SiaServer::sendFrame(const std::string& frame)
{
	char address[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &(m_principal.sin_addr), address, INET_ADDRSTRLEN);

	SiaServer::global().logMessage((boost::format("ActionSend: send frame [%1%:%2%] %3%")
		% address
		% m_port
		% siaReplace(frame)).str());

	int nbBytes = sendto(m_siaSocket, frame.data(), frame.size(), 0, reinterpret_cast<sockaddr *>(&m_principal), sizeof(m_principal));
	if (nbBytes == SOCKET_ERROR)
	{
		int error = WSAGetLastError();
		logMessage((boost::format("ActionSend: send %s failed, %d, " PRERROR "")
			% siaReplace(frame)
			% error
			% FORMAT_ERROR_MESSAGE(error)).str());
		return;
	}
}

void SiaServer::sendFrameToBackup(const std::string& frame)
{
	char address[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &(m_backup.sin_addr), address, INET_ADDRSTRLEN);

	SiaServer::global().logMessage((boost::format("ActionSend: send frame [%1%:%2%] %3%")
		% address
		% m_port
		% siaReplace(frame)).str());

	int nbBytes = sendto(m_siaSocket, frame.data(), frame.size(), 0, reinterpret_cast<sockaddr *>(&m_backup), sizeof(m_backup));
	if (nbBytes == SOCKET_ERROR)
	{
		int error = WSAGetLastError();
		logMessage((boost::format("ActionSend: send %s failed, %d, " PRERROR "")
			% siaReplace(frame)
			% error
			% FORMAT_ERROR_MESSAGE(error)).str());
		return;
	}
}

int SiaServer::stopServer()
{
	// stop server start.
	logMessage((boost::format("stopServer: stop %1% start") % m_server).str());
	m_stopThreads = true;

	for (auto eq : m_oldEquipments)
	{
		if (eq.first != m_server) eq.second->unregisterEquipment();
	}

	// close socket
	closesocket(m_siaSocket);
	WSACleanup();

	eventManager.stopEventProcessing();
	for (ThreadPool::iterator ii = m_threadPool.begin(); ii != m_threadPool.end(); ++ii)
		(*ii)->wait();

	// delete timer
	if (m_timer) delete m_timer;

	while (!m_actions.empty())
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}

	// stop server end
	logMessage((boost::format("stopServer: stop %1% end") % m_server).str());
	m_stopServer = true;
	if (m_logFile != 0)
	{
		fclose(m_logFile);
		m_logFile = 0;
	}

	return OPC_OK;
}

int SiaServer::removeVar(OPCINFOVAR& sInfoVar)
{
	std::string equipmentName, dataName, blocName;
	bool ignore = false;
	SiaServer::global().cleanPath(sInfoVar, equipmentName, dataName, blocName, ignore);

	Equipment::Ptr equipment;
	{
		ScopedLock sl(m_registerMutex);

		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName); // remove var - suppression& update d'équipement
		if (equi != m_oldEquipments.end())
		{
			equipment = equi->second;
			equipment->removeData(dataName, sInfoVar);
			if (equipment->noData())
			{
				equipment->unregisterEquipment();
				equi = m_oldEquipments.erase(equi);
				logMessage((boost::format("removeVar : equipment %1% removed") 
					% equipmentName.c_str()).str());
			}
		}
		else
		{
			logMessage((boost::format("removeVar : equipmentName not found %1%")
				% equipmentName.c_str()).str());
		}
	}

	return OPC_OK;
}

int SiaServer::createVar(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
{
	std::string equipmentName, dataName, blocName;
	bool ignore = false;
	SiaServer::global().cleanPath(sInfoVar, equipmentName, dataName, blocName, ignore);

	Equipment::Ptr newEquipment;
	{
		ScopedLock sl(m_registerMutex);

		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
		if (equi == m_oldEquipments.end())
		{
			newEquipment.reset(new Equipment(equipmentName, sInfoVar));
			newEquipment->registerEquipment();
			auto r = m_oldEquipments.insert(std::make_pair(equipmentName, newEquipment));
			equi = r.first;
		}
		else
			newEquipment = equi->second;

		if (!m_serverEquipment && equipmentName == m_server)
			m_serverEquipment = newEquipment;
	}

	ulIndInfoVar = allocIndex(sInfoVar, ulIndInfoVar);
	newEquipment->addData(dataName, sInfoVar, ulIndInfoVar, ignore);
	//newEquipment->registerData();

	return OPC_OK;
}

void SiaServer::pushData(Data* data, bool noEvents)
{
	m_initStructure.pFctEcrOPC(data, noEvents);
}

int SiaServer::endCreateVars()
{
	return OPC_OK;
}

void SiaServer::cleanPath(OPCINFOVAR& sInfoVar, std::string& equipmentName, std::string& dataName, std::string& blocName, bool& ignore)
{
	std::string pathName = sInfoVar.aucChemin;
	pathName += ":";
	pathName += sInfoVar.aucNomVar;

	ignore = false;
	for (IgnoredDataList::iterator ii = m_ignoredDataList.begin(); ii != m_ignoredDataList.end(); ++ii)
	{
		if (boost::regex_match(sInfoVar.aucNomVar, ii->name) && boost::regex_match(sInfoVar.aucChemin, ii->path))
		{
			ignore = true;
			break;
		}
	}

	std::string::size_type pos;
#define CLEAN_PATH(s) \
	while ((pos = pathName.find(std::string(":")+s)) != std::string::npos) \
		pathName.erase(pos, strlen(s)+1)

	static size_t G_OPC_Status_length = ::strlen(G_OPC_Status);
	if (pathName.rfind(G_OPC_Status) != pathName.length() - G_OPC_Status_length)
	{
		CLEAN_PATH(G_OPC_Blocks);
		CLEAN_PATH(G_OPC_Logs);
		CLEAN_PATH(G_OPC_Files);
	}
		
	CLEAN_PATH(G_OPC_Data);
	CLEAN_PATH(G_OPC_Input);
	CLEAN_PATH(G_OPC_Output);
	CLEAN_PATH(G_OPC_IO);

	CLEAN_PATH(G_OPC_Variables);
	CLEAN_PATH(G_OPC_LogicVariables);
	CLEAN_PATH(G_OPC_AlarmVariables);
	CLEAN_PATH(G_OPC_TimerVariables);
	CLEAN_PATH(G_OPC_CounterVariables);
	CLEAN_PATH(G_OPC_PhysicalVariables);

#undef CLEAN_PATH

	pos = 0;
	std::string::size_type first = std::string::npos;
	if((pos = pathName.find(':', pos)) != std::string::npos)
	{
		if (first == std::string::npos)
			first = pos;
	}

	if (first != std::string::npos)
	{
		equipmentName = pathName.substr(0, first);
		if (equipmentName == "Server")
			equipmentName = m_server;

		pathName = pathName.substr(first + 1);
		pos = 0;
		if ((pos = pathName.rfind(':')) != std::string::npos)
		{
			blocName = pathName.substr(0, pos);
			dataName = pathName.substr(pos + 1);
		}
		else
			dataName = pathName;
	}

	if (blocName == G_OPC_Blocks) // _state des blocs
	{
		pos = 0;
		if ((pos = dataName.find(':')) != std::string::npos)
		{
			blocName = dataName.substr(0, pos);
		}	
	}

	// _state des historiques / _state des fichiers
	if ((blocName == G_OPC_Logs) || (blocName == G_OPC_Files)) //noms longs OPC.
	{
		blocName = "";
	}
	else if (!blocName.empty() && dataName == G_OPC_Status) //noms courts OPC.
	{
		dataName = blocName + ":" + G_OPC_Status;
		blocName = "";
	}
}

Data::Ptr SiaServer::getData(ULONG index)
{
	Data::Ptr result;
	DataMap::iterator di = m_infovarMap.find(index);
	if (di != m_infovarMap.end())
		result = di->second;
	return result;
}

int SiaServer::writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice)
{
	Data::Ptr data = getData(ulIndice);
	if (data.get() == 0)
		return 1;
	data->writeVar(data, sInfoVar);

	return OPC_OK;
}

SiaServer::BlocContext* SiaServer::getBlocContext()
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

int SiaServer::writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	BlocContext* blocContext = getBlocContext();

	if (blocContext == nullptr)
		return 1;

	if (end == TRUE && !blocContext->started)
		return 1;

	if (blocContext->started)
	{
		blocContext->started = false;
		if (!blocContext->queue.empty())
		{
			ScopedLock sl(m_delayedWriteMutex);
			m_delayedPublish.splice(m_delayedPublish.end(), blocContext->queue);
		}
	}

	if (end == FALSE)
	{
		blocContext->started = true;
		blocContext->equipmentName = pszEquipmentName != NULL ? pszEquipmentName : "";
		blocContext->blocName = pszBlocName != NULL ? pszBlocName : "";
		blocContext->queue.clear();
	}

	return OPC_OK;
}

void SiaServer::registerData(Data::Ptr data)
{
	ScopedLock sl(m_varListMutex);

	m_infovarMap.insert(std::make_pair(data->index(), data));
}

ULONG SiaServer::allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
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

void SiaServer::queueDelayed(Event::Ptr evnt)
{
	BlocContext* blocContext = getBlocContext();
	if (blocContext == nullptr || !blocContext->started)
	{
		ScopedLock sl(m_delayedWriteMutex);
		m_delayedPublish.push_back(evnt);
	}
	else
		blocContext->queue.push_back(evnt);
}

int SiaServer::asyncPush(AsyncJobList::iterator ii)
{
	OPCInfoListMap& opcInfoVarMap = ii->opcValueList;
	SiaServer::EventQueue& delayedPublish = ii->delayedPublish;
	int ret = delayedPublish.size();
	while (!delayedPublish.empty())
	{
		Event::Ptr evnt = delayedPublish.front();
		evnt->process();

		EventWriteVar* ewv = dynamic_cast<EventWriteVar*>(evnt.get());
		if (ewv)
		{
			Data::Ptr data = ewv->data();
			if (data.get() == nullptr)
			{
				opcInfoVarMap[ewv->model()].push_back(std::make_pair(ewv->equipment(), OPCInfo()));
			}
			else
			{
				std::string value = "";
				if (!Data::dataRead(value, data->iFormat, ewv->value()))
				{
					delayedPublish.pop_front();
					continue;
				}

				opcInfoVarMap[ewv->model()].push_back(std::make_pair(data->equipment().lock(), OPCInfo(data, value, ewv->state(), ewv->time())));
			}
		}
		delayedPublish.pop_front();
	}

	return ret;
}

bool SiaServer::executeDelayed(AsyncJobList& asyncJobList, bool sync)
{
	bool ret = false;
	{
		ScopedLock sl(m_delayedWriteMutex);
		while (!m_delayedPublish.empty())
		{
			asyncJobList.push_back(SiaServer::AsyncJob());
			EventQueue& delayedPublish = asyncJobList.back().delayedPublish;
			if (static_cast<int>(m_delayedPublish.size()) < m_maxValuesPerMessage)
				delayedPublish.swap(m_delayedPublish);
			else
			{
				EventQueue::iterator ii = m_delayedPublish.begin();
				std::advance(ii, m_maxValuesPerMessage);
				delayedPublish.splice(delayedPublish.end(), m_delayedPublish, m_delayedPublish.begin(), ii);
			}
		}
	}
	for (AsyncJobList::iterator ii = asyncJobList.begin(); ii != asyncJobList.end(); ++ii)
	{
		ii->status = std::async(&SiaServer::asyncPush, this, ii);
	}
	int nb = 0;
	for (AsyncJobList::iterator ii = asyncJobList.begin(); ii != asyncJobList.end(); ++ii)
	{
		nb += ii->status.get();
	}

	return nb != 0;
}

DWORD EventManager::eventProcessing(LPVOID unused) volatile
{
	do 
	{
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

	return OPC_OK;
}

void SiaServer::replaceAll(std::string& str, const std::string& from, const std::string& to)
{
	if (from.empty())
		return;
	size_t start_pos = 0;
	while ((start_pos = str.find(from, start_pos)) != std::string::npos)
	{
		str.replace(start_pos, from.length(), to);
		start_pos += to.length();
	}
}

unsigned __int64 SiaServer::filetimeToTimetMs(const FILETIME& ft)
{
	ULARGE_INTEGER ull;
	ull.LowPart = ft.dwLowDateTime;
	ull.HighPart = ft.dwHighDateTime;

	return ull.QuadPart / 10000ULL - 11644473600000ULL;
}


unsigned __int64 OPCInfo::getTimestamp()
{
	if (timestamp == 0)
		timestamp = SiaServer::filetimeToTimetMs(fTime);
	return timestamp;
}

}}
