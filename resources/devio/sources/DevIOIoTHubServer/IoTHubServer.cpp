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

#pragma warning(disable: 4251 4503 4793 4945)

#include "IoTHubServer.h"
#include "IoTHubCallback.h"
#include "EventEndCreateVars.h"
#include "EventWriteVar.h"
#include <DevIOKitParameter.h>

extern "C" {
#define HSYSSEM HANDLE
#include <devio_srv.h>
}

//BOOST
#include <boost/property_tree/xml_parser.hpp>

#include <iostream>
#include <direct.h>

#include <codecvt>
#include <locale>

using namespace System::Text;
namespace DevIO { namespace IoTHubServer {

IoTHubServer * IoTHubServer::pServer = 0;

const IoTHubServer::DataToFieldMap dataToFieldMap = {
	{ "Year" ,{ 1, json_spirit::int_type, false } },
	{ "Month",{ 2, json_spirit::int_type, false } },
	{ "Day",{ 3, json_spirit::int_type, false } },
	{ "Hours",{ 4, json_spirit::int_type, false } },
	{ "Minutes",{ 5, json_spirit::int_type, false } },
	{ "Seconds",{ 6, json_spirit::int_type, false } },
	{ "Millisecs",{ 7, json_spirit::int_type, false } },
	{ "Timestamp",{ 8, json_spirit::int_type, true } },
	{ "Date",{ 9, json_spirit::str_type, true } },
	{ "Value",{ 10, json_spirit::null_type, false } },
	{ "ObjectType",{ 11, json_spirit::int_type, false } },
	{ "State",{ 12, json_spirit::int_type, false } },
	{ "Type",{ 13, json_spirit::int_type, false } },
	{ "EquipmentName",{ 14, json_spirit::str_type, true } },
	{ "DataName",{ 15, json_spirit::str_type, true } },
	{ "ServerName",{ 16, json_spirit::str_type, true } },
	{ "IsHisto",{ 17, json_spirit::bool_type, false } },
	{ "Now",{ 18, json_spirit::int_type, false } },
	{ "NowISO",{ 19, json_spirit::str_type, false } },
	{ "BlocName",{ 20, json_spirit::str_type, true } },
	{ "EquipmentAddress",{ 21, json_spirit::str_type, true } },
	{ "EquipmentParameters",{ 22, json_spirit::str_type, true } },
	{ "DataAddress",{ 23, json_spirit::str_type, true } },
	{ "ServerVersion",{ 24, json_spirit::str_type, true } },
	{ "RecordType",{ 25, json_spirit::int_type, true } },
	{ "HistoValue",{ 26, json_spirit::bool_type, true } },
	{ "Alarm",{ 27, json_spirit::bool_type, true } },
	{ "Internal",{ 28, json_spirit::bool_type, true } },
	{ "Family",{ 29, json_spirit::int_type, true } },
	{ "AlarmFamily",{ 30, json_spirit::bool_type, true } },
	{ "ObjectTypeName",{ 31, json_spirit::str_type, true } },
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
	{ 10, "Value" },
	{ 11, "ObjectType" },
	{ 12, "State" },
	{ 13, "Type" },
	{ 14, "EquipmentName" },
	{ 15, "DataName" },
	{ 16, "ServerName" },
	{ 17, "IsHisto" },
	{ 18, "Now" },
	{ 19, "NowISO" },
	{ 20, "BlocName" },
	{ 21, "EquipmentAddress" },
	{ 22, "EquipmentParameters" },
	{ 23, "DataAddress" },
	{ 24, "ServerVersion" },
	{ 25, "RecordType" },
	{ 26, "HistoValue" },
	{ 27, "Alarm" },
	{ 28, "Internal" },
	{ 29, "Family" },
	{ 30, "AlarmFamily" },
	{ 31, "ObjectTypeName" },
};

const std::map<USHORT, std::string> devioTypes = {
	{ OPCDEVIO_DATA_BOOL,       "bool" },
	{ OPCDEVIO_DATA_BYTE,       "byte" },
	{ OPCDEVIO_DATA_CHAR,       "char" },
	{ OPCDEVIO_DATA_USHORT,     "ushort" },
	{ OPCDEVIO_DATA_SHORT,      "short" },
	{ OPCDEVIO_DATA_INT,        "int" },
	{ OPCDEVIO_DATA_UINT,       "uint" },
	{ OPCDEVIO_DATA_ULONG,      "ulong" },
	{ OPCDEVIO_DATA_LONG,       "long" },
	{ OPCDEVIO_DATA_FLOAT,      "float" },
	{ OPCDEVIO_DATA_DOUBLE,	    "double" },
	{ OPCDEVIO_DATA_STRING,	    "string" },
	{ OPCDEVIO_DATA_DAY_TIME,   "day_time" },
	{ OPCDEVIO_DATA_ARRAY,      "array" },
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

DWORD IoTHubServer::m_allocBlocContext = TLS_OUT_OF_INDEXES;

IoTHubServer::IoTHubServer()
	: m_logFile(0)
	, m_logFileCount(0)
	, m_logLevel(0)
	, m_logBufferSize(0x100000)
	, m_pushPeriod(45)
	, m_reconnectPeriod(60)
	, m_connectedCounter(0)
	, m_retryTimeout(10)
	, m_maxValuesPerMessage(2000)
	, m_autoReset(false)
	, m_stopServer(false)
	, m_serverStopped(false)
	, m_logBufferFlush(false)
	, m_hasPublishingManager(true)
	, m_registerDevices(false)
	, m_registerServer(true)
	, m_noRetry(false)
	, m_subscribeToReceive(false)
	, m_x509(false)
	, m_bTrueFalse(false)
	, m_oldEquipmentModified(false)
	, m_server("DevIOIoTHubServer")
	, m_messageId(1)
	, m_maxRetry(0)
{
	time(&m_logTime);
	InitializeSRWLock(&m_srwLock);
}

std::string IoTHubServer::traceMessage(const std::string& data)
{
	std::string message = "";
	if (m_logLevel == IOTHUBSERVER_TRACE_START_MESSAGES && data.length() > 30)
	{
		// first 30 characters of messages.
		message = data.substr(0, 30);
		message += "...}";
	}
	else
		message = data;

	return message;
}

void IoTHubServer::logMessage(enum IOTHUBSERVER_TRACE_LEVELS level, const std::string& message)
{
	if (level > m_logLevel)
		return;

	logMessage(message);
}

void IoTHubServer::logMessage(const std::string& message)
{
	struct timeb t;
	ftime(&t);

	struct tm *psTime = localtime(&t.time);

	std::ostringstream msg;
	msg << std::setw(4) << std::setfill('0') << psTime->tm_year + 1900 << "-"
		<< std::setw(2) << std::setfill('0') << psTime->tm_mon + 1 << "-"
		<< std::setw(2) << std::setfill('0') << psTime->tm_mday << " "
		<< std::setw(2) << std::setfill('0') << psTime->tm_hour << ":"
		<< std::setw(2) << std::setfill('0') << psTime->tm_min << ":"
		<< std::setw(2) << std::setfill('0') << psTime->tm_sec << " "
		<< std::setw(3) << std::setfill('0') << t.millitm << " "
		<< GetCurrentThreadId() << " " 
		<< message;

	logFunction((char*)msg.str().c_str());
}

void IoTHubServer::logFunction(char* message)
{
	if (m_serverStopped)
		return;

	if (m_logFile == 0 || m_logMessageCount > 65536)
	{
		// Implement a exclusive Lock (Write Lock)
		AcquireSRWLockExclusive(&m_srwLock);

		if (m_logFile == 0 || m_logMessageCount > 65536)
		{
			if (m_logFile != 0) fclose(m_logFile);
			std::ostringstream oss;
			oss << m_logDirectory << "\\DevIOIoTHubServer_" << m_logTime << "_" << m_logFileCount << ".log";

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

		fprintf(m_logFile, "%s\n",message);
		if (m_logBufferFlush) fflush(m_logFile);
		m_logMessageCount += 1;	

		// Unlock the resources
		ReleaseSRWLockShared(&m_srwLock);
	}	
}

struct DevIOInterface {
	static int writeData(lua_State* L) {
		return writeBlocOrData(L, false);
	}
	static int writeBlocOrData(lua_State* L, bool bloc)
	{
		int argIndex = 1;

		std::string equipmentName;
		if (lua_isstring(L, argIndex))
			equipmentName = lua_tostring(L, argIndex);
		argIndex += 1;

		std::string blocName;
		if (bloc)
		{
			if (lua_isstring(L, argIndex))
				blocName = lua_tostring(L, argIndex);
			argIndex += 1;
		}

		IoTHubServer::WriteValues dataArray;
		if (lua_istable(L, argIndex))
		{
			lua_pushnil(L);  /* first key */
			while (lua_next(L, argIndex) != 0)
			{
				IoTHubServer::global().logMessage((boost::format("%s - %s") % lua_typename(L, lua_type(L, -2)) % lua_typename(L, lua_type(L, -1))).str());

				json_spirit::mValue dataValue;
				std::string dataName;
				lua_getfield(L, -1, "dataName");
				if (lua_isstring(L, -1))
				{
					dataName = lua_tostring(L, -1);
					lua_pop(L, 1);
					lua_getfield(L, -1, "dataValue");
					switch (lua_type(L, -1))
					{
					case LUA_TNUMBER:
						if (lua_isinteger(L, -1))
							dataValue = lua_tointeger(L, -1);
						else
							dataValue = lua_tonumber(L, -1);
						break;
					case LUA_TBOOLEAN:
						dataValue = lua_toboolean(L, -1) == 0 ? false : true;
						break;
					case LUA_TSTRING:
						dataValue = lua_tostring(L, -1);
						break;
					case LUA_TNIL:
					case LUA_TTABLE:
					case LUA_TFUNCTION:
					case LUA_TUSERDATA:
					case LUA_TTHREAD:
					case LUA_TLIGHTUSERDATA:
						break;
					}
					lua_pop(L, 1);
					dataArray.push_back(std::make_pair(dataName, dataValue));
				}
				/* removes 'value'; keeps 'key' for next iteration */
				lua_pop(L, 1);
			}
		}
		argIndex += 1;

		bool writeState = false;
		if (bloc)
		{
			if (lua_isboolean(L, argIndex))
				writeState = lua_toboolean(L, argIndex) != 0;
			argIndex += 1;
		}

		bool update = false;
		if (lua_isboolean(L, argIndex))
			update = lua_toboolean(L, argIndex) != 0;
		argIndex += 1;

		if (equipmentName.empty())
		{
			IoTHubServer::global().logMessage("writeData : equipment name value not found");
			return 0;
		}

		if (bloc && blocName.empty())
		{
			IoTHubServer::global().logMessage("writeData : bloc name value not found");
			return 0;
		}

		if (dataArray.size() == 0)
			return 0;

		IoTHubServer::global().writeData(equipmentName, blocName, dataArray, writeState, !update);
		return 0;
	}
	static int writeBloc(lua_State* L) {
		return writeBlocOrData(L, true);
	}
};

bool IoTHubServer::writeData(std::string const& equipmentName, std::string const& blocName, WriteValues& table, bool writeState, bool noUpdate)
{
	json_spirit::mArray dataArray;
	for (auto v : table)
	{
		json_spirit::mObject obj;
		obj["dataName"] = v.first;
		obj["dataValue"] = v.second;
		dataArray.push_back(obj);
	}

	Equipment::Ptr wEquipment;
	{
		ScopedLock sl(m_registerMutex, __FILE__, __FUNCTION__, __LINE__);
		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
		if (equi == m_oldEquipments.end())
		{
			IoTHubServer::global().logMessage((boost::format("writeData : equipment name %1% not found") % equipmentName).str());
			return false;
		}
		wEquipment = equi->second;
	}
	
	wEquipment->writeData(dataArray, blocName, writeState, noUpdate);
	return true;
}

int IoTHubServer::luaPrint(lua_State* L)
{
	const char* s = lua_tostring(L, 1);
	IoTHubServer::global().logMessage((boost::format("LUA print : %1%") % s).str());
	return 0;
}

bool IoTHubServer::parseConfigFile(const std::string& file)
{
	std::ifstream xmlFile(file);
	if (!xmlFile)
	{
		logMessage((boost::format("parseConfigFile : %1% is not a valid xml file") % file).str());
		return false;
	}
		
	boost::property_tree::ptree pt;
	boost::property_tree::read_xml(xmlFile, pt);

	std::string logBufferFlush = pt.get("DevIOIoTHubServer.<xmlattr>.logFlush", "false");
	if (_stricmp(logBufferFlush.c_str(), "true") == 0)
		m_logBufferFlush = true;

	boost::regex numeric("[0-9]+");
	std::string period = pt.get("DevIOIoTHubServer.<xmlattr>.period", "45");
	if (period != "" && boost::regex_match(period, numeric))
		m_pushPeriod = atoi(period.c_str());
	else
	{
		logMessage("parseConfigFile : Failed to parse config file: invalid period value");
		return false;
	}

	std::string reconnectPeriod = pt.get("DevIOIoTHubServer.<xmlattr>.reconnectPeriod", "60");
	if (reconnectPeriod != "" && boost::regex_match(reconnectPeriod, numeric))
		m_reconnectPeriod = atoi(reconnectPeriod.c_str());
	else
	{
		logMessage("parseConfigFile : Failed to parse config file: invalid reconnect period value");
		return false;
	}

	std::string retryTimeout = pt.get("DevIOIoTHubServer.<xmlattr>.retryTimeout", "10");
	if (retryTimeout != "" && boost::regex_match(retryTimeout, numeric))
		m_retryTimeout = atoi(retryTimeout.c_str());
	else
	{
		logMessage("parseConfigFile : Failed to parse config file: invalid retry timeout value");
		return false;
	}

	std::string maxRetry = pt.get("DevIOIoTHubServer.<xmlattr>.maxRetry", "0");
	if (maxRetry != "" && boost::regex_match(maxRetry, numeric))
		m_maxRetry = std::stoul(maxRetry.c_str());

	std::string noRetry = pt.get("DevIOIoTHubServer.<xmlattr>.noRetry", "true");
	if (_stricmp(noRetry.c_str(), "true") == 0)
		m_noRetry = true;

	std::string subscribeToReceive = pt.get("DevIOIoTHubServer.<xmlattr>.subscribeToReceive", "false");
	if (_stricmp(subscribeToReceive.c_str(), "true") == 0)
		m_subscribeToReceive = true;

	std::string autoReset = pt.get("DevIOIoTHubServer.<xmlattr>.autoReset", "false");
	if (_stricmp(autoReset.c_str(), "true") == 0)
		m_autoReset = true;

	std::string msgSize = pt.get("DevIOIoTHubServer.<xmlattr>.maxValuesPerMessage", "2000");
	if (msgSize != "" && boost::regex_match(msgSize, numeric))
		m_maxValuesPerMessage = atoi(msgSize.c_str());
	else
		return false;

	std::string bTrueFalse = pt.get("DevIOIoTHubServer.<xmlattr>.bTrueFalse", "false");
	if (_stricmp(bTrueFalse.c_str(), "true") == 0)
		m_bTrueFalse = true;

	m_server = pt.get("DevIOIoTHubServer.<xmlattr>.server", "DevIOIoTHubServer");
	m_hostName = pt.get("DevIOIoTHubServer.<xmlattr>.hostName", "");
	m_sharedAccessName = pt.get("DevIOIoTHubServer.<xmlattr>.sharedAccessName", "");
	m_sharedAccessKey = pt.get("DevIOIoTHubServer.<xmlattr>.sharedAccessKey", "");	
	m_deviceId = pt.get("DevIOIoTHubServer.<xmlattr>.deviceId", "");
	if (m_deviceId == "")
	{
		logMessage("parseConfigFile : deviceId value not found");
		return false;
	}

	m_protocol = pt.get("DevIOIoTHubServer.<xmlattr>.protocol", "");
	if (m_protocol.empty())
	{
		logMessage("parseConfigFile : protocol value not found");
		return false;
	}

	m_dpsProtocol = pt.get("DevIOIoTHubServer.<xmlattr>.dpsProtocol", "");
	if(m_dpsProtocol.empty()) m_dpsProtocol = m_protocol;

	std::string registerDevices = pt.get("DevIOIoTHubServer.<xmlattr>.registerDevices", "false");
	if (_stricmp(registerDevices.c_str(), "true") == 0)
		m_registerDevices = true;

	std::string registerServer = pt.get("DevIOIoTHubServer.<xmlattr>.registerServer", "true");
	if (_stricmp(registerServer.c_str(), "false") == 0)
		m_registerServer = false;

	std::string idScope = pt.get("DevIOIoTHubServer.<xmlattr>.idScope", "");
	if (!idScope.empty())
	{
		m_registerDPS.idScope = idScope;
		std::string enrollmentGroupSharedAccessKey = pt.get("DevIOIoTHubServer.<xmlattr>.enrollmentGroupSharedAccessKey", "");
		if (!enrollmentGroupSharedAccessKey.empty())
			m_registerDPS.enrollmentGroupSharedAccessKey = enrollmentGroupSharedAccessKey;
	}

	m_registerDPS.serviceUri = pt.get("DevIOIoTHubServer.<xmlattr>.serviceUri", "");

	m_storeLocation = pt.get("DevIOIoTHubServer.<xmlattr>.storeLocation", "");
	if (!m_storeLocation.empty())
		m_x509 = true;

	try
	{
		for (boost::property_tree::ptree::value_type const& m : pt.get_child("DevIOIoTHubServer"))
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
			else if (m.first == "IgnoreEquipment")
			{
				if (!parseIgnoredEquipment(m.second))
					return false;
			}
			else if (m.first == "CloudToDevice")
			{
				if (!parseCloudToDevice(scriptMessage(), m.second))
					return false;
			}
			else if (m.first == "DevIOIoTHubServer.Script")
			{
				m_luaConnectScript = m.second.data();
				m_luaState.reset(luaL_newstate());
				lua_State* L = m_luaState.get();
				luaL_openlibs(L);

				lua_pushcfunction(L, &IoTHubServer::luaPrint);
				lua_setglobal(L, "print");
				lua_pushcfunction(L, &IoTHubServer::luaPrint);
				lua_setglobal(L, "out");

				auto attribs = m.second.get_child_optional("<xmlattr>");
				if (attribs)
				{
					for (auto a : *attribs)
						m_luaConnectScriptParameters[a.first] = a.second.data();
				}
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

void IoTHubServer::parseMessageProperty(ModelConfig& model, const boost::property_tree::ptree& n)
{
	for (boost::property_tree::ptree::value_type const& o : n)
	{
		if (o.first == "Property")
		{
			std::string propertyName = o.second.get("<xmlattr>.name", "");
			if (propertyName.empty()) continue;

			std::string propertyValue = o.second.get("<xmlattr>.value", "");
			if (propertyValue.empty()) continue;

			model.messageProperties.insert(std::pair<std::string, std::string>(propertyName, propertyValue));
		}
	}
}

bool IoTHubServer::parseModel(ModelConfig &model, const boost::property_tree::ptree& m, bool one)
{
	try
	{
		std::string name = m.get("<xmlattr>.name", "");
		if (name.empty())
		{
			logMessage("parseModel : model name not found");
			return false;
		}
		model.name = name;

		model.filterKey = m.get("<xmlattr>.filterKey", "");
		model.filterValue = m.get("<xmlattr>.filterValue", "");
		if (!model.filterKey.empty())
		{
			std::string f = "(?:^| )" + model.filterKey + (model.filterValue.empty() ? "(?: |$)" : " " + model.filterValue);
			model.reKeyValue = f;
		}

		bool one = false;
		for (boost::property_tree::ptree::value_type const& e : m)
		{
			if (e.first == "DeviceToCloudMessage") //device to cloud Message format
			{
				if (one)
					return false;

				std::string dtcMessageFormat = e.second.data();
				if (dtcMessageFormat.empty())
					return false;

				if (!setdtcMessageFormat(model, dtcMessageFormat))
					return false;

				one = true;
			}
			if (e.first == "DeviceToCloudMessageProperties") //device to cloud Message Property
			{
				parseMessageProperty(model, e.second);
			}
			else if (e.first == "Date") //Date format
			{
				std::string date = e.second.get("<xmlattr>.format", "");
				model.dateFormat = date;

				std::string separator = e.second.get("<xmlattr>.msSeparator", ".");
				model.msSeparator = separator;
			}
			else if (e.first == "Ignore")
			{
				std::string eqName = e.second.get("<xmlattr>.equipmentName", "");
				if (!eqName.empty())
					model.equipments.insert(eqName);
			}
		}
		if (!one)
			return false;
	}
	catch (std::exception const& exc)
	{
		logFunction((char*)exc.what());
		return false;
	}

	return true;
}

IoTHubServer::DataToFieldMap::const_iterator IoTHubServer::parseStringInterpolation(std::string const& value, std::string& pattern, std::string& format, int& count)
{
	if (value.empty() || value[0] != '$')
		return dataToFieldMap.end();

	boost::regex re("\\$([a-zA-Z]+)(?:(.)(.*)\\2(.*)\\2(g|[1-9][0-9]*)?)?");
	boost::smatch m;
	if (boost::regex_match(value, m, re))
	{
		DataToFieldMap::const_iterator foundItem = dataToFieldMap.find(m.str(1));
		pattern = m.str(3);
		format = m.str(4);
		std::string n = m.str(5);
		if (pattern.empty() && format.empty())
			count = 0;
		else if (n == "g")
			count = -1;
		else if (n.empty())
			count = 1;
		else
			count = atoi(n.c_str());

		return foundItem;
	}

	return dataToFieldMap.end();
}

bool IoTHubServer::setdtcMessageFormat(ModelConfig& model, const std::string& dtcMessageFormat)
{
	return parseMessageTemplate(model.m_messageTemplate, dtcMessageFormat);
}

bool IoTHubServer::parseMessageTemplate(TemplateElement& tmpl, const std::string& model)
{
	json_spirit::mValue jsonMessage;
	try {

		json_spirit::read_string_or_throw(model, jsonMessage);
	}
	catch (const json_spirit::Error_position e)
	{
		IoTHubServer::global().logMessage((boost::format("parseMessageTemplate : json format error line: %1%, column: %2%, reason: %3%")
			% e.line_
			% e.column_
			% e.reason_.c_str()).str());
		return false;
	}

	if (jsonMessage.type() != json_spirit::obj_type)
	{
		IoTHubServer::global().logMessage((boost::format("parseMessageTemplate : model type error")).str());
		return false;
	}

	return parseMessageTemplate(tmpl, jsonMessage);
}

bool IoTHubServer::parseIgnoredData(const boost::property_tree::ptree& e)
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

bool IoTHubServer::parseIgnoredEquipment(const boost::property_tree::ptree& e)
{
	try
	{
		std::string eqName = e.get("<xmlattr>.equipmentName", "");
		if (!eqName.empty())
			m_ignoredEquipments.insert(eqName);
	}
	catch (std::exception const& exc)
	{
		logFunction((char*)exc.what());
		return false;
	}

	return true;
}

static const luaL_Reg DevIOInterface_f[] = {
	{ "writeData", &DevIOInterface::writeData },
	{ "writeBloc", &DevIOInterface::writeBloc },
	{ nullptr, nullptr },
};

static const luaL_Reg DevIOInterface_m[] = {
	{ nullptr, nullptr },
};

bool IoTHubServer::parseCloudToDevice(ScriptMessage& scriptMessage, const boost::property_tree::ptree& e)
{
	try
	{
		for (auto const& t : e)
		{
			if (t.first == "Script")
			{
				scriptMessage.luaScript = t.second.data();
				scriptMessage.luaState.reset(luaL_newstate());
				lua_State* L = scriptMessage.luaState.get();
				luaL_openlibs(L);

				lua_pushcfunction(L, &IoTHubServer::luaPrint);
				lua_setglobal(L, "print");
				lua_pushcfunction(L, &IoTHubServer::luaPrint);
				lua_setglobal(L, "out");

				luaL_newlib(L, DevIOInterface_f);
				lua_setglobal(L, "DevIO");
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

static void LUA_setString(lua_State* L, const char* name, const std::string& value)
{
	lua_pushstring(L, value.c_str());
	lua_setfield(L, -2, name);
}

static void LUA_setInt(lua_State* L, const char* name, int value)
{
	lua_pushinteger(L, value);
	lua_setfield(L, -2, name);
}

bool IoTHubServer::scriptOverride()
{
	if (!m_luaConnectScript.empty())
	{
		try {
			lua_State* L = m_luaState.get();
			lua_createtable(L, 0, m_luaConnectScriptParameters.size() + 4);

			for (auto v : m_luaConnectScriptParameters)
			{
				// inputParameters[v.first] = v.second;
				LUA_setString(L, v.first.c_str(), v.second.c_str());
			}

			LUA_setString(L, "hostname", m_hostName);
			LUA_setString(L, "protocol", m_protocol);
			LUA_setString(L, "deviceId", m_deviceId);
			LUA_setString(L, "sharedAccessName", m_sharedAccessName);
			LUA_setString(L, "sharedAccessKey", m_sharedAccessKey);

			lua_setglobal(L, "parameters");

			luaL_loadstring(L, m_luaConnectScript.c_str());
			int r = lua_pcall(L, 0, 1, 0);

			if (r == 0 && lua_istable(L, -1))
			{
				if (lua_getfield(L, -1, "hostname") == LUA_TSTRING)
					m_hostName = lua_tostring(L, -1);
				lua_pop(L, 1);
				if (lua_getfield(L, -1, "protocol") == LUA_TSTRING)
					m_protocol = lua_tostring(L, -1);
				lua_pop(L, 1);
				if (lua_getfield(L, -1, "deviceId") == LUA_TSTRING)
					m_deviceId = lua_tostring(L, -1);
				lua_pop(L, 1);
				if (lua_getfield(L, -1, "sharedAccessName") == LUA_TSTRING)
					m_sharedAccessName = lua_tostring(L, -1);
				lua_pop(L, 1);
				if (lua_getfield(L, -1, "sharedAccessKey") == LUA_TSTRING)
					m_sharedAccessKey = lua_tostring(L, -1);
				lua_pop(L, 1);

				lua_pop(L, 1);
			}
			else
				return false;
		}
		catch (std::exception& e)
		{
			return false;
		}
	}

	return true;
}

void jsonPushString(lua_State* L, const char* s) { lua_pushstring(L, s); }
void jsonPushInteger(lua_State* L, int i) { lua_pushinteger(L, i); }

template<class T>
bool jsonToLua(json_spirit::mValue const& val, lua_State* lua, T index, void (*push)(lua_State*L, T i));

bool jsonToLua(json_spirit::mObject const& obj, lua_State* lua)
{
	for (auto v : obj)
	{
		if (!jsonToLua(v.second, lua, v.first.c_str(), &jsonPushString))
			return false;
	}
	return true;
}

bool jsonToLua(json_spirit::mArray const& arr, lua_State* lua)
{
	int i = 0;
	for (auto v : arr)
	{
		if (!jsonToLua(v, lua, ++i, &jsonPushInteger))
			return false;
	}
	return true;
}

template<class T>
bool jsonToLua(json_spirit::mValue const& val, lua_State* lua, T index, void (*pushIndex)(lua_State*L, T i))
{
	switch (val.type())
	{
	case json_spirit::obj_type:
	{
		lua_createtable(lua, 0, (int)val.get_obj().size());
		pushIndex(lua, index);
		lua_pushvalue(lua, -2);
		lua_settable(lua, -4);
		jsonToLua(val.get_obj(), lua);
		lua_pop(lua, 1);
		break;
	}
	case json_spirit::array_type:
	{
		lua_createtable(lua, (int)val.get_array().size(), 0);
		pushIndex(lua, index);
		lua_pushvalue(lua, -2);
		lua_settable(lua, -4);
		jsonToLua(val.get_array(), lua);
		lua_pop(lua, 1);
		break;
	}
	case json_spirit::str_type:
		pushIndex(lua, index);
		lua_pushstring(lua, val.get_str().c_str());
		lua_settable(lua, -3);
		break;
	case json_spirit::int_type:
		pushIndex(lua, index);
		lua_pushinteger(lua, val.get_int());
		lua_settable(lua, -3);
		break;
	case json_spirit::real_type:
		pushIndex(lua, index);
		lua_pushnumber(lua, val.get_real());
		lua_settable(lua, -3);
		break;
	case json_spirit::bool_type:
		pushIndex(lua, index);
		lua_pushboolean(lua, val.get_bool() ? 1 : 0);
		lua_settable(lua, -3);
		break;
	case json_spirit::null_type:
		return false;
		break;
	}
	return true;
}

void IoTHubServer::processReceivedMessage(lua_State* L, const std::string& script, json_spirit::mObject& dataObj)
{
	if (script.empty())
		return;
	logMessage((boost::format("LUA script : %1%") % script).str());
	try {
		lua_createtable(L, 0, 0);
		jsonToLua(dataObj, L);
		lua_setglobal(L, "incoming_message");

		int load_error = luaL_loadstring(L, script.c_str());
		if (load_error != 0)
		{
			logMessage((boost::format("processReceivedMessage : LUA load string failed %1%")
				% lua_tostring(L, -1)).str());
			lua_pop(L, 1);
			return;
		}

		int call_error = lua_pcall(L, 0, 1, 0);
		if (call_error != 0)
		{
			logMessage((boost::format("processReceivedMessage : LUA call failed %1%")
				% lua_tostring(L, -1)).str());
			lua_pop(L, 1);
			return;
		}
	}
	catch (const std::exception& ex)
	{
		logMessage((boost::format("processReceivedMessage failed : %1%")
			% ex.what()).str());
		return;
	}
}

static std::string getValueFromObject(json_spirit::mObject& obj, const std::string& path)
{
	std::string::size_type p = path.find('/');
	if (p != std::string::npos)
	{
		auto it = obj.find(path.substr(0, p));
		if (it == obj.end() || it->second.type() != json_spirit::obj_type)
			return "";

		return getValueFromObject(it->second.get_obj(), path.substr(p + 1));
	}

	auto it = obj.find(path);
	if (it == obj.end())
		return "";

	switch (it->second.type())
	{
		case json_spirit::str_type:
			return it->second.get_str();
		case json_spirit::null_type:
		case json_spirit::obj_type:
		case json_spirit::array_type:
			return "";
		default:
			return json_spirit::write_string((const json_spirit::mValue &)obj);
	}

}

std::string IoTHubServer::prepareDate(const ModelConfig* model, const Equipment& eq, OPCInfo& opcInfo)
{
	std::ostringstream oss;
	std::string date = model->dateFormat;
	if (date == "UNIX")
	{
		oss << opcInfo.getTimestamp() / 1000UL;
	}
	else if (date == "ISO") //AAAA-mm-qqThh:mi:ss.msZ 
	{
		const auto w2 = std::setw(2);
		oss << std::setfill('0') << std::setw(4) << opcInfo.getYear() << '-'
			<< w2 << opcInfo.getMonth() << '-'
			<< w2 << opcInfo.getDay() << 'T'
			<< w2 << opcInfo.getHours() << ':'
			<< w2 << opcInfo.getMinutes() << ':'
			<< w2 << opcInfo.getSeconds() << model->msSeparator
			<< std::setw(3) << opcInfo.getMilliseconds() << 'Z';
	}
	else
	{
		replace(model, date, eq, opcInfo);
		oss << date;
	}

	return oss.str();
}

void IoTHubServer::replace(const ModelConfig* model, std::string& strToReplace, const Equipment& eq, OPCInfo& opcInfo)
{
	for (auto di : dataToFieldMap)
	{
		std::string::size_type pos;
		if ((pos = strToReplace.find("$" + di.first)) != std::string::npos)
			replaceAll(strToReplace, "$" + di.first, getValue(model, eq, di.second.id, opcInfo).get_str());
	}
}

void IoTHubServer::replaceAll(std::string& str, const std::string& from, const std::string& to)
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

std::string IoTHubServer::getServerName()
{
	if (m_serverName.empty())
	{
		std::string serverName;
		ULONG	ulLength = MAX_COMPUTERNAME_LENGTH + 1;
		auto buffer = std::make_unique<wchar_t[]>(ulLength);
		if (GetComputerName(buffer.get(), &ulLength) != 0)
		{
			std::wstring ws(buffer.get());
			serverName = std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t>().to_bytes(ws);
		}

		m_serverName = serverName;
	}
	return m_serverName;
}

std::string IoTHubServer::getServerVersion()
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

json_spirit::mValue IoTHubServer::getValue(const ModelConfig* model, const Equipment& eq, int position, OPCInfo& opcInfo)
{
	return getValue(model, eq, position, opcInfo, boost::regex(), std::string(), 0);
}

json_spirit::mValue IoTHubServer::getValue(const ModelConfig* model, const Equipment& eq, int position, OPCInfo& opcInfo, boost::regex const& re, std::string const& format, int count)
{
	json_spirit::mValue val;
	switch (position)
	{
	case 1: //Year
		val = opcInfo.getYear();
		break;
	case 2: // Month
		val = opcInfo.getMonth();
		break;
	case 3: // Day
		val = opcInfo.getDay();
		break;
	case 4: // Hours
		val = opcInfo.getHours();
		break;
	case 5: // Minutes
		val = opcInfo.getMinutes();
		break;
	case 6: // Seconds
		val = opcInfo.getSeconds();
		break;
	case 7: // Millisecs
		val = opcInfo.getMilliseconds();
		break;
	case 8: // Timestamp
		val = opcInfo.getTimestamp();
		break;
	case 9: //Date
		val = prepareDate(model, eq, opcInfo);
		break;
	case 10: // Value
		val = opcInfo.sValue;
		break;
	case 11: // objectType
		val = opcInfo.objectType;
		break;
	case 12: // State
		val = opcInfo.state;
		break;
	case 13: // Type
		val = opcInfo.type;
		break;
	case 14: // EquipmentName
		val = eq.name();
		break;
	case 15: // DataName
		val = opcInfo.name;
		break;
	case 16: // ServerName
		val = getServerName();
		break;
	case 17: // IsHisto
		val = opcInfo.isHisto;
		break;
	case 18: // Now
	{
		FILETIME systime;
		::GetSystemTimeAsFileTime(&systime);
		val = filetimeToTimetMs(systime);
		break;
	}
	case 19: // NowISO
	{
		SYSTEMTIME systime;
		::GetSystemTime(&systime);
		const auto w2 = std::setw(2);
		std::ostringstream oss;
		oss << std::setfill('0') << std::setw(4) << systime.wYear << '-'
			<< w2 << systime.wMonth << '-'
			<< w2 << systime.wDay << 'T'
			<< w2 << systime.wHour << ':'
			<< w2 << systime.wMinute << ':'
			<< w2 << systime.wSecond << model->msSeparator
			<< std::setw(3) << systime.wMilliseconds << 'Z';
		val = oss.str();
		break;
	}
	case 20: // BlocName
		val = opcInfo.blocName.empty() ? "" : opcInfo.blocName.c_str();
		break;
	case 21: // EquipmentAddress
		val = eq.address();
		break;
	case 22: // EquipmentParameters
		val = eq.parameters();
		break;
	case 23: // DataAddress
		val = opcInfo.address;
		break;
	case 24: // ServerVersion
		val = getServerVersion();
		break;
	case 25: // RecordType
		val = opcInfo.typeRecord;
		break;
	case 26: // HistoValue
		val = opcInfo.histoValue;
		break;
	case 27: // Alarm
		val = opcInfo.typeRecord == HISTO_RECORD_TYPE_ALARM;
		break;
	case 28: // Internal
		val = opcInfo.family == 254;
		break;
	case 29: // Family
		val = opcInfo.family;
		break;
	case 30: // AlarmFamily
		val = opcInfo.family == 253;
		break;
	case 31: // ObjectTypeName
	{
		auto ti = devioTypes.find(opcInfo.objectType);
		val = ti == devioTypes.end() ? "unknown" : ti->second;
		break;
	}
	default:
		break;
	}

	if (val.type() == json_spirit::str_type && count != 0)
	{
		std::string v = val.get_str();
		boost::smatch m;
		int n = 0;
		while ((count == -1 || n < count) && boost::regex_search(v, m, re))
		{
			v = m.prefix() + m.format(format) + m.suffix();
			n += 1;
		}
		val = v;
	}
	return val;
}

std::string IoTHubServer::mValueToString(const json_spirit::mValue& v)
{
	std::ostringstream oss;
	switch (v.type())
	{
	case json_spirit::null_type:
		break;
	case json_spirit::bool_type:
		return v.get_bool() ? "true" : "false";
	case json_spirit::int_type:
		if (v.is_uint64())
			oss << v.get_uint64();
		else
			oss << v.get_int64();
		break;
	case json_spirit::real_type:
		oss << v.get_real();
		break;
	case json_spirit::obj_type:
	case json_spirit::array_type:
		return json_spirit::write_string(v);
	case json_spirit::str_type:
		return v.get_str();
	default:
		break;
	}

	return oss.str();
}

unsigned __int64 IoTHubServer::filetimeToTimetMs(const FILETIME& ft)
{
	ULARGE_INTEGER ull;
	ull.LowPart = ft.dwLowDateTime;
	ull.HighPart = ft.dwHighDateTime;

	return ull.QuadPart / 10000ULL - 11644473600000ULL;
}

bool IoTHubServer::parseMessageTemplate(TemplateElement& messageTemplate, json_spirit::mValue& model)
{
	return parseMessageTemplate(messageTemplate, model, "");
}

bool IoTHubServer::parseMessageTemplate(TemplateElement& element, json_spirit::mValue& model, const std::string& name)
{
	std::string fieldName;
	DataToFieldMap::const_iterator foundItem;

	element.type = model.type();
	element.name = name;
	element.key = false;
	element.nameField = 0;
	std::string pattern, format;
	int count;
	if (!element.name.empty()
		&& element.name[0] == '$'
		&& (foundItem = parseStringInterpolation(element.name, pattern, format, count)) != dataToFieldMap.end()
		/*&& foundItem->second.type == json_spirit::str_type*/)
	{
		element.nameField = foundItem->second.id;
		if (!pattern.empty())
		{
			element.pattern = pattern;
			element.format = format;
			element.count = count;
		}
	}

	if (element.type == json_spirit::obj_type)
		return parseMessageTemplate(element, model.get_obj());
	else if (element.type == json_spirit::array_type)
		return parseMessageTemplate(element, model.get_array());
	else if (element.type == json_spirit::str_type
		&& (fieldName = model.get_str()).find('$') == 0
		&& (foundItem = parseStringInterpolation(fieldName, pattern, format, count)) != dataToFieldMap.end())
	{
		element.field = foundItem->second.id;
		element.type = foundItem->second.type;
		element.key = foundItem->second.isKey;
		if (!pattern.empty())
		{
			element.pattern = pattern;
			element.format = format;
			element.count = count;
		}
		return true;
	}
	else
	{
		element.constantValue = model;
		return true;
	}

	return false;
}

bool IoTHubServer::parseMessageTemplate(TemplateElement& element, json_spirit::mObject& model)
{
	for (json_spirit::mObject::iterator ii = model.begin(); ii != model.end(); ++ii)
	{
		element.content.push_back(TemplateElement());
		if (!parseMessageTemplate(element.content.back(), ii->second, ii->first))
			return false;
	}

	return true;
}

bool IoTHubServer::parseMessageTemplate(TemplateElement& element, json_spirit::mArray& model)
{
	for (json_spirit::mArray::iterator ii = model.begin(); ii != model.end(); ++ii)
	{
		element.content.push_back(TemplateElement());
		if (!parseMessageTemplate(element.content.back(), *ii, ""))
			return false;
	}

	return true;
}

std::string IoTHubServer::getMessageProperty(const ModelConfig* model, const Equipment& eq, const std::string& key, OPCInfo& opcInfo)
{
	DataToFieldMap::const_iterator foundItem = dataToFieldMap.find(key);
	if (foundItem == dataToFieldMap.end())
		return "";

	json_spirit::mValue v = IoTHubServer::global().getValue(model, eq, foundItem->second.id, opcInfo);
	std::string value = v.type() == json_spirit::str_type ? v.get_str() : json_spirit::write_string(v);
	return value;
}

std::string ModelConfig::getMessageSubKey(TemplateElement& element, const Equipment& eq, OPCInfo& infos)
{
	if (element.type == json_spirit::array_type)
		return std::string();

	std::string key = (boost::format("%1$016x") % infos.messageId).str();
	if (element.type != json_spirit::obj_type && element.field != 0 && element.key)
	{
		json_spirit::mValue v = IoTHubServer::global().getValue(this, eq, element.field, infos, element.pattern, element.format, element.count);
		key += "/";
		key += IoTHubServer::mValueToString(v);
	}
	for (TemplateElement& elem : element.content)
	{
		std::string k = getMessageSubKey(elem, eq, infos);
		if (!key.empty() && !k.empty())
			key += "/" + k;
		else if (!k.empty())
			key = k;
	}
	return key;
}

void ModelConfig::messagePropertiesTriage(const Equipment& eq, MessageTriageMap& messagePool, OPCInfo& infos)
{
	MessageTriageSubMap& triageMap = messagePool[eq.name()];
	std::string subKey = getMessageSubKey(m_messageTemplate, eq, infos);
	MessageProperties& mp = triageMap[subKey].messageProperties;

	for (auto it : messageProperties)
	{
		if (it.second[0] != '$')
		{
			mp.insert(std::pair<std::string, std::string>(it.first, it.second));
			continue;
		}

		boost::regex re("\\$([a-zA-Z]+)");
		boost::smatch m;
		if (!boost::regex_match(it.second, m, re))
			continue;

		mp.insert(std::pair<std::string, std::string>(it.first, IoTHubServer::global().getMessageProperty(this, eq, m.str(1), infos)));
	}
}

bool ModelConfig::messageTriage(const Equipment& eq, MessageTriageMap& messagePool, OPCInfo& infos)
{
	MessageTriageSubMap& triageMap = messagePool[eq.name()];

	std::string subKey = getMessageSubKey(m_messageTemplate, eq, infos);
	json_spirit::mValue& value = triageMap[subKey].value;

	return messageTriage(eq, value, m_messageTemplate, infos);
}

bool ModelConfig::messageTriage(const Equipment& eq, json_spirit::mObject& object, TemplateElement& element, OPCInfo& infos)
{
	for (TemplateElement& elem : element.content)
	{
		if (elem.nameField == 0 && !messageTriage(eq, object[elem.name], elem, infos))
			return false;
		else if (elem.nameField != 0)
		{
			json_spirit::mValue v = IoTHubServer::global().getValue(this, eq, elem.nameField, infos, element.pattern, element.format, element.count);
			std::string elemName = v.type() == json_spirit::str_type ? v.get_str() : json_spirit::write_string(v);
			if (!messageTriage(eq, object[elemName], elem, infos))
				return false;
		}
	}

	return true;
}

bool ModelConfig::messageTriage(const Equipment& eq, json_spirit::mArray& array, TemplateElement& element, OPCInfo& infos)
{
	for (TemplateElement& elem : element.content)
	{
		// Pour remplir au maximum les structures internes
		//  En commentaires pour l'instant par manque d'inspiration
		//if (array.empty() || !canInsert(equipmentName, elem, array.back(), infos))
		array.push_back(json_spirit::mValue());
		if (!messageTriage(eq, array.back(), elem, infos))
			return false;
	}

	return true;
}

bool ModelConfig::canInsert(const Equipment& eq, TemplateElement& element, json_spirit::mValue& value, OPCInfo& infos)
{
	if (value.type() == json_spirit::obj_type)
	{
		json_spirit::mObject& obj = value.get_obj();
		json_spirit::mObject::iterator ii;
		if (element.nameField == 0 && (ii = obj.find(element.name)) == obj.end())
			return true;
		else if (element.nameField == 0 && (element.constantValue.type() != json_spirit::null_type || element.field != 0))
		{

		}
		else if (element.nameField != 0)
		{
			json_spirit::mValue v = IoTHubServer::global().getValue(this, eq, element.nameField, infos, element.pattern, element.format, element.count);
			std::string elemName = v.type() == json_spirit::str_type ? v.get_str() : json_spirit::write_string(v);
			if (obj.find(element.name) == obj.end())
				return true;
		}
	}
	else if (value.type() == json_spirit::array_type)
		return true;

	return false;
}

bool ModelConfig::messageTriage(const Equipment& eq, json_spirit::mValue& value, TemplateElement& element, OPCInfo& infos)
{
	if (element.field != 0 && value.type() == json_spirit::null_type)
		value = IoTHubServer::global().getValue(this, eq, element.field, infos, element.pattern, element.format, element.count);
	else if (element.type == json_spirit::obj_type)
	{
		if (value.type() != json_spirit::obj_type)
			value = json_spirit::mObject();
		return messageTriage(eq, value.get_obj(), element, infos);
	}
	else if (element.type == json_spirit::array_type)
	{
		if (value.type() != json_spirit::array_type)
			value = json_spirit::mArray();
		return messageTriage(eq, value.get_array(), element, infos);
	}
	else if (element.field == 0)
		value = element.constantValue;

	return true;
}

void IoTHubServer::cleanPath(OPCINFOVAR& sInfoVar, std::string& equipmentName, std::string& dataName, std::string& blocName, bool& ignore)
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

	if (pathName.find(G_OPC_Status) == std::string::npos)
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
	if ((pos = pathName.find(':', pos)) != std::string::npos)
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
		if ((pos = pathName.find(':')) != std::string::npos)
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
			// dataName = dataName.substr(0, pos) + ":" /* "REMOTE" */ + dataName.substr(pos + 1);
		}
	}

	// _state des historiques / _state des fichiers
	if ((blocName == G_OPC_Logs) || (blocName == G_OPC_Files)) //noms longs OPC.
	{
		blocName = "";
	}
	else if (!blocName.empty() && dataName == G_OPC_Status) //noms courts OPC.
	{
		dataName = blocName + ":" /* "REMOTE" */ + G_OPC_Status;
		blocName = "";
	}
}

Data::Ptr IoTHubServer::getData(ULONG index)
{
	Data::Ptr result;
	try
	{
		DataMap::iterator di = m_infovarMap.find(index);
		if (di != m_infovarMap.end())
			result = di->second;
	}
	catch (Exception^ ex)
	{
	}
	return result;
}

void IoTHubServer::registerData(Data::Ptr data)
{
	ScopedLock sl(m_varListMutex, __FILE__, __FUNCTION__, __LINE__);
	m_infovarMap.insert(std::make_pair(data->index(), data));
}

void IoTHubServer::unRegisterData(Data::Ptr data)
{
	ScopedLock sl(m_varListMutex, __FILE__, __FUNCTION__, __LINE__);
	m_infovarMap.erase(data->index());
}

void IoTHubServer::registerOldEquipment(const std::string& deviceId)
{
	if (m_stopServer)
	{
		logMessage("registerOldEquipment : stop registering device");
		return;
	}

	{
		ScopedLock sl(m_registerMutex, __FILE__, __FUNCTION__, __LINE__);
		EquipmentMap::iterator it = m_oldEquipments.find(deviceId);
		if (it == m_oldEquipments.end())
			return;

		if (strcmp(deviceId.c_str(), m_server.c_str()) == 0)
		{
			try
			{
				m_serverEquipment->registerData();
				m_serverEquipment->registerEquipment();
				if (m_registerServer)
				{
					if (!m_registerDPS.idScope.empty() && !m_registerDPS.enrollmentGroupSharedAccessKey.empty()) // DPS register equipment using symmetric Key
					{
						m_serverEquipment->registerDPSEquipment(m_registerDPS.idScope, m_registerDPS.serviceUri, m_registerDPS.enrollmentGroupSharedAccessKey, m_server);
					}
					else if (!m_registerDPS.idScope.empty() && m_x509) // DPS register euipment using x509 certificate
					{
						m_serverEquipment->registerX509DPSEquipment(m_registerDPS.idScope, m_registerDPS.serviceUri, m_server);
					}
					else if (!m_sharedAccessKey.empty())// RegistryManager register equipment using symmetric Key or x509 certificate
					{
						m_serverEquipment->registerEquipment(m_hostName, m_server);
					}
					else
						logMessage("registerOldEquipment : parseConfigFile sharedAccessKey value not found");
				}
				m_serverEquipment->sendRegisterMessage();
			}
			catch (Exception^ ex)
			{
				logMessage((boost::format("registerOldEquipment : %1%{%2%}")
					% m_server.c_str()
					% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
			}
		}
		else
		{
			try
			{
				Equipment::Ptr equipment = it->second;
				if (equipment->noRegistration())
				{
					logMessage((boost::format("registerOldEquipment : stop registering device %1%  -> No data found")
						% equipment->name().c_str()).str());
					return;
				}
				equipment->registerData();
				equipment->registerEquipment();
				if (m_registerDevices)
				{
					if (!m_registerDPS.idScope.empty() && !m_registerDPS.enrollmentGroupSharedAccessKey.empty()) // DPS register equipment using symmetric Key
					{
						equipment->registerDPSEquipment(m_registerDPS.idScope, m_registerDPS.serviceUri, m_registerDPS.enrollmentGroupSharedAccessKey, m_deviceId);
					}
					else if (!m_registerDPS.idScope.empty() && m_x509) // DPS register euipment using x509 certificate
					{
						equipment->registerX509DPSEquipment(m_registerDPS.idScope, m_registerDPS.serviceUri, m_deviceId);
					}
					else if (!m_sharedAccessKey.empty())// RegistryManager register equipment using symmetric Key or x509 certificate
					{
						equipment->registerEquipment(m_hostName, m_deviceId);
					}
					else
						logMessage("registerOldEquipment : parseConfigFile sharedAccessKey value not found");
				}
				equipment->sendRegisterMessage();
			}
			catch (Exception^ ex)
			{
				logMessage((boost::format("registerOldEquipment : %1%{%2%}")
					% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
			}
		}
	}
}

void IoTHubServer::registerNewEquipments()
{
	if (m_stopServer)
	{
		logMessage("registerNewEquipments : stop registering devices");
		return;
	}

	{
		ScopedLock sl(m_registerMutex, __FILE__, __FUNCTION__, __LINE__);
		if (m_serverEquipment.get() == 0)
		{
			EquipmentMap::iterator ii = m_newEquipments.find(m_server);
			if (ii != m_newEquipments.end())
			{
				try
				{
					m_serverEquipment = ii->second;
					m_oldEquipments.insert(*ii);
					m_newEquipments.erase(ii);
					m_serverEquipment->registerData();
					m_serverEquipment->registerEquipment();
					m_oldEquipmentModified = true;

					if (m_registerServer)
					{
						if (!m_registerDPS.idScope.empty() && !m_registerDPS.enrollmentGroupSharedAccessKey.empty()) // DPS register equipment using symmetric Key
						{
							m_serverEquipment->registerDPSEquipment(m_registerDPS.idScope, m_registerDPS.serviceUri, m_registerDPS.enrollmentGroupSharedAccessKey, m_server);
						}
						else if (!m_registerDPS.idScope.empty() && m_x509) // DPS register euipment using x509 certificate
						{
							m_serverEquipment->registerX509DPSEquipment(m_registerDPS.idScope, m_registerDPS.serviceUri, m_server);
						}
						else if (!m_sharedAccessKey.empty())// RegistryManager register equipment using symmetric Key or x509 certificate
						{
							m_serverEquipment->registerEquipment(m_hostName, m_server);
						}
						else
							logMessage("registerNewEquipments : parseConfigFile sharedAccessKey value not found");
					}
					m_serverEquipment->sendRegisterMessage();
				}
				catch (Exception^ ex)
				{
					logMessage((boost::format("registerNewEquipments : %1%{%2%}")
						% m_server.c_str()
						% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
				}
			}
		}

		EquipmentMap::iterator ti;
		while ((ti = m_newEquipments.begin()) != m_newEquipments.end())
		{
			if (m_stopServer)
			{
				logMessage("registerNewEquipments : stop registering devices");
				return;
			}
			
			try
			{
				Equipment::Ptr equipment = ti->second;
				if (equipment->noRegistration())
				{
					logMessage((boost::format("registerNewEquipments : stop registering device %1%  -> No data found")
						% equipment->name().c_str()).str());
					m_newEquipments.erase(ti);
					continue;
				}

				m_oldEquipments.insert(*ti);
				m_newEquipments.erase(ti);
				equipment->registerData();
				equipment->registerEquipment();
				m_oldEquipmentModified = true;

				if (m_registerDevices)
				{
					if (!m_registerDPS.idScope.empty() && !m_registerDPS.enrollmentGroupSharedAccessKey.empty()) // DPS register equipment using symmetric Key
					{
						equipment->registerDPSEquipment(m_registerDPS.idScope, m_registerDPS.serviceUri, m_registerDPS.enrollmentGroupSharedAccessKey, m_deviceId);
					}
					else if (!m_registerDPS.idScope.empty() && m_x509) // DPS register euipment using x509 certificate
					{
						equipment->registerX509DPSEquipment(m_registerDPS.idScope, m_registerDPS.serviceUri, m_deviceId);
					}			
					else if(!m_sharedAccessKey.empty())// RegistryManager register equipment using symmetric Key or x509 certificate
					{
						equipment->registerEquipment(m_hostName, m_deviceId);
					}
					else
						logMessage("parseConfigFile : sharedAccessKey value not found");
				}
				equipment->sendRegisterMessage();
			}
			catch (Exception^ ex)
			{
				logMessage((boost::format("registerNewEquipments : %1%")
					% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
				break;
			}
		}
	}
}

ModelConfig::Ptr IoTHubServer::selectModel(const std::string &name, const std::string &equipementName, const std::string &parameters) const
{
	auto ii = m_modelConfigList.find(name);
	if (ii == m_modelConfigList.end())
		return ModelConfig::Ptr();
	for (ModelConfig::Ptr m : ii->second)
	{
		if (m->equipments.count(equipementName) != 0)
			continue;
		if (m->filterKey.empty())
			return m;
		boost::smatch match;
		if (boost::regex_search(parameters, match, m->reKeyValue))
			return m;
	}

	return ModelConfig::Ptr();
}

ULONG IoTHubServer::allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
{
	std::string pathName = sInfoVar.aucChemin;
	pathName += ":";
	pathName += sInfoVar.aucNomVar;

	ScopedLock sl(m_varListMutex, __FILE__, __FUNCTION__, __LINE__);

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

bool IoTHubServer::queueDelayedPublish(Event::Ptr evnt)
{
	BlocContext* blocContext = getBlocContext();
	if (blocContext == nullptr || !blocContext->started)
		return false;
	else
	{
		evnt->messageId(blocContext->mid);
		blocContext->queue.push_back(evnt);
	}

	return true;
}

Task<int>^ IoTHubServer::asyncPush(AsyncJobList::iterator ii)
{
	OPCInfoListMap& opcInfoVarMap = ii->opcValueList;

	EventQueue& delayedPublish = ii->delayedPublish;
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
				json_spirit::mValue value;
				if (!Data::dataRead(value, data->iFormat, ewv->value()))
				{
					delayedPublish.pop_front();
					continue;
				}

				opcInfoVarMap[ewv->model()].push_back(std::make_pair(data->equipment().lock(), OPCInfo(data, value, ewv->state(), ewv->time(), ewv->typeRecord(), ewv->histoValue(), ewv->isHisto(), ewv->messageId())));
			}
		}
		delayedPublish.pop_front();
	}

	ModelConfig::MessageTriageByModelMap messagePool;
	for (auto il : opcInfoVarMap)
	{
		ModelConfig::Ptr eqtModel = il.first;
		for (auto il2 : il.second)
		{
			const Equipment& eq = *il2.first;

			eqtModel->messageTriage(eq, messagePool[eqtModel], il2.second);
			eqtModel->messagePropertiesTriage(eq, messagePool[eqtModel], il2.second);
		}
	}

	for (auto i1 : messagePool)
	{
		ModelConfig::Ptr eqtModel = i1.first;
		for (auto i2 : i1.second)
		{
			const std::string& equipmentName = i2.first;
			for (auto i3 : i2.second)
			{
				if (i3.second.value.type() == json_spirit::null_type)
					continue;

				ii->messages.push_back(iothubMessage());
				iothubMessage& msg = ii->messages.back();

				msg.s_message = json_spirit::write_string(i3.second.value, 0, eqtModel->precisionOfDoubles);
				msg.s_deviceId = equipmentName;
				msg.s_messageProperties = i3.second.messageProperties;
			}
		}
	}

	return Task::FromResult(ret);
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

X509Certificate2^ IoTHubServer::loadCertificate(const std::string& device_id)
{
	StoreLocation store_location = StoreLocation::CurrentUser;
	storeLocation(m_storeLocation, store_location);

	X509Store^ store = gcnew X509Store(StoreName::My, store_location);
	store->Open(OpenFlags::ReadOnly);

	X509Certificate2^ certificate = nullptr;

	try
	{
		auto certificateCollection = gcnew X509Certificate2Collection(store->Certificates);
		if (certificateCollection->Count == 0)
		{
			store->Close();
			return nullptr;
		}

		String^ subjectName = gcnew String(device_id.c_str());
		auto certificateCollectionFind = gcnew X509Certificate2Collection(store->Certificates->Find(X509FindType::FindBySubjectName, subjectName, false));
		if (certificateCollectionFind->Count == 1)
			certificate = gcnew X509Certificate2(certificateCollectionFind[0]);
	}
	catch (Exception^ ex)
	{
		IoTHubServer::global().logMessage((boost::format("loadCertificate : exception on loading certificate for device %1% -> %2%")
			% device_id
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
	}

	if (certificate == nullptr)
	{
		IoTHubServer::global().logMessage((boost::format("loadCertificate : no certificate found for device %1%")
			% device_id).str());
		store->Close();
		return nullptr;
	}

	store->Close();
	return certificate;
}

void IoTHubServer::startPushThread()
{
	boost::shared_ptr<DevIO::kit::Thread> thread(new DevIO::kit::Thread);
	thread->start(this, &IoTHubServer::pushAllDatas);
	m_threadPool.push_back(thread);
}

int IoTHubServer::createFromX509Certificate(const std::string& hostName, const std::string& device_id, DeviceAuthenticationWithX509Certificate^ auth)
{
	scriptOverride();
	IoTHubCallback^ iotHubCallback = nullptr;
	try
	{
		String^ deviceId = gcnew String(device_id.c_str());
		iotHubCallback = gcnew IoTHubCallback(deviceId, dynamic_cast<IAuthenticationMethod^>(auth), gcnew String(hostName.c_str()), m_reconnectPeriod,
			m_autoReset, m_subscribeToReceive);
		iotHubCallback->createDevice();
		if (iotHubCallback->deviceClient() == nullptr)
		{
			logMessage((boost::format("createFromX509Certificate : create DeviceClient %1% for %2% Failed") % device_id % hostName).str());
			return OPC_ERR_LOAD;
		}

		// Register callback to be called when a connection status is changed
		iotHubCallback->deviceClient()->SetConnectionStatusChangesHandler(gcnew ConnectionStatusChangesHandler(iotHubCallback, &IoTHubCallback::connectionStatusCallback));
		// The retry mechanism stops after m_retryTimeout, DefaultOperationTimeoutInMilliseconds =  4 minutes.
		iotHubCallback->deviceClient()->OperationTimeoutInMilliseconds = m_retryTimeout * 1000;

		//The default retry policy is defined by the following
		//new ExponentialBackoff(int.MaxValue, TimeSpan.FromMilliseconds(100), TimeSpan.FromSeconds(10), TimeSpan.FromMilliseconds(100));
		// The retry mechanism will stop after DefaultOperationTimeoutInMilliseconds
		if (m_noRetry)
			iotHubCallback->deviceClient()->SetRetryPolicy(gcnew NoRetry());

		// Subscribe to receive C2D messages through a callback (which isn't supported over HTTP).
		// Since you are subscribed to receive messages through the callback, any call to the polling ReceiveAsync() API will now return "null".
		TransportType transportType = TransportType::Http1;
		IoTHubServer::global().transportType(IoTHubServer::global().protocol(), transportType);
		if (!scriptMessage().luaScript.empty() && m_subscribeToReceive && transportType != TransportType::Http1)
		{
			logMessage((boost::format("createFromX509Certificate : %1% waiting for C2D messages from the hub...") % device_id).str());
			iotHubCallback->deviceClient()->SetReceiveMessageHandlerAsync(gcnew ReceiveMessageCallback(&iotHubCallback->receiveMessageCallback), iotHubCallback, m_cancellationTokenSource->Token);
		}

		// Save device client in map
		{
			msclr::lock l(m_deviceClientMap);

			if (!m_deviceClientMap->ContainsKey(deviceId))
				m_deviceClientMap->Add(deviceId, iotHubCallback);
			else
				static_cast<DeviceClientMap^>(m_deviceClientMap)[deviceId] = iotHubCallback;
		}

		// Open device client
		iotHubCallback->currentOpenTask() = iotHubCallback->deviceClient()->OpenAsync(m_cancellationTokenSource->Token);
		iotHubCallback->currentOpenTask()->ContinueWith(gcnew Action<Task^>(iotHubCallback, &IoTHubCallback::openCallback),
			m_cancellationTokenSource->Token, 
			TaskContinuationOptions::None, 
			TaskScheduler::Default);

		if (iotHubCallback != nullptr)
		{
			delete iotHubCallback;
			iotHubCallback = nullptr;
		}
		return OPC_OK;
	}
	catch (Exception^ ex)
	{
		logMessage((boost::format("createFromX509Certificate : exception on create DeviceClient for %1% -> %2%")
			% device_id
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
	}
	
	if (iotHubCallback != nullptr)
	{
		delete iotHubCallback;
		iotHubCallback = nullptr;
	}
	return OPC_ERR_LOAD;
}

int IoTHubServer::createFromSymmetricKey(const std::string& hostName, const std::string& device_id, const std::string& key)
{	
	scriptOverride();
	IoTHubCallback^ iotHubCallback = nullptr;
	try
	{
		String^ deviceId = gcnew String(device_id.c_str());
		DeviceAuthenticationWithRegistrySymmetricKey^ auth = gcnew DeviceAuthenticationWithRegistrySymmetricKey(deviceId, gcnew String(key.c_str()));
		iotHubCallback = gcnew IoTHubCallback(deviceId, dynamic_cast<IAuthenticationMethod^>(auth), gcnew String(hostName.c_str()), m_reconnectPeriod, 
			m_autoReset, m_subscribeToReceive);
		iotHubCallback->createDevice();
		if (iotHubCallback->deviceClient() == nullptr)
		{
			logMessage((boost::format("createFromSymmetricKey : create DeviceClient %1% for %2% Failed") % device_id % hostName).str());
			return OPC_ERR_LOAD;
		}

		// Register callback to be called when a connection status is changed
		iotHubCallback->deviceClient()->SetConnectionStatusChangesHandler(gcnew ConnectionStatusChangesHandler(iotHubCallback, &IoTHubCallback::connectionStatusCallback));
		// The retry mechanism stops after m_retryTimeout, DefaultOperationTimeoutInMilliseconds =  4 minutes.
		iotHubCallback->deviceClient()->OperationTimeoutInMilliseconds = m_retryTimeout * 1000;

		//The default retry policy is defined by the following
		//new ExponentialBackoff(int.MaxValue, TimeSpan.FromMilliseconds(100), TimeSpan.FromSeconds(10), TimeSpan.FromMilliseconds(100));
		// The retry mechanism will stop after DefaultOperationTimeoutInMilliseconds
		if (m_noRetry)
			iotHubCallback->deviceClient()->SetRetryPolicy(gcnew NoRetry());
		
		// Subscribe to receive C2D messages through a callback (which isn't supported over HTTP).
		// Since you are subscribed to receive messages through the callback, any call to the polling ReceiveAsync() API will now return "null".
		TransportType transportType = TransportType::Http1;
		IoTHubServer::global().transportType(IoTHubServer::global().protocol(), transportType);
		if (!scriptMessage().luaScript.empty() && m_subscribeToReceive && transportType != TransportType::Http1)
		{
			logMessage((boost::format("createFromSymmetricKey : %1% waiting for C2D messages from the hub...") % device_id).str());
			iotHubCallback->deviceClient()->SetReceiveMessageHandlerAsync(gcnew ReceiveMessageCallback(&iotHubCallback->receiveMessageCallback), iotHubCallback, m_cancellationTokenSource->Token);
		}

		// Save device client in map
		{
			msclr::lock l(m_deviceClientMap);
	
			if (!m_deviceClientMap->ContainsKey(deviceId))
				m_deviceClientMap->Add(deviceId, iotHubCallback);
			else
				static_cast<DeviceClientMap^>(m_deviceClientMap)[deviceId] = iotHubCallback;
		}
			
		// Open device client
		iotHubCallback->currentOpenTask() = iotHubCallback->deviceClient()->OpenAsync(m_cancellationTokenSource->Token);
		iotHubCallback->currentOpenTask()->ContinueWith(gcnew Action<Task^>(iotHubCallback, &IoTHubCallback::openCallback), 
			m_cancellationTokenSource->Token, 
			TaskContinuationOptions::None, 
			TaskScheduler::Default);

		if (iotHubCallback != nullptr)
		{
			delete iotHubCallback;
			iotHubCallback = nullptr;
		}
		return OPC_OK;
	}
	catch (Exception^ ex)
	{
		logMessage((boost::format("createFromSymmetricKey : exception on create DeviceClient for %1% -> %2%")
			% device_id
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
	}


	if (iotHubCallback != nullptr)
	{
		delete iotHubCallback;
		iotHubCallback = nullptr;
	}
	return OPC_ERR_LOAD;
}

int IoTHubServer::initServer(OPCINIT& sInit)
{
	//Sleep(30000);
	pServer = this;
	m_initStructure = sInit;

	m_pathBase = std::string(m_initStructure.achPathBase) + "\\";
	m_pathBin = std::string(m_initStructure.achPathBin) + "\\";
	m_logDirectory = m_pathBin + "..\\log";
	time(&m_logTime);
	logMessage((boost::format("initServer : %1%") % m_server).str());
	
	m_pathConfigFile = m_pathBase + "DevioIoTHubServer.xml";
	struct stat fs;
	if (stat(m_pathConfigFile.c_str(), &fs) != 0)
		m_pathConfigFile = m_pathBin + "DevioIoTHubServer.xml";
	if (!parseConfigFile(m_pathConfigFile))
		return OPC_ERR_LOAD;

	IOTHUBSERVER_TRACE_LEVELS level = IOTHUBSERVER_TRACE_ALL;
	switch (m_initStructure.usLogging)
	{
	case 0:
	case 1: level = IOTHUBSERVER_TRACE_START_MESSAGES; break; // the start of the JSON message (the first 30 characters)
	case 2: level = IOTHUBSERVER_TRACE_FULL_MESSAGES; break;  // trace the complete JSON message
	case 3: level = IOTHUBSERVER_TRACE_LOCK_MESSAGES; break;  // trace critical section messages
	case 4: level = IOTHUBSERVER_TRACE_INFO_MESSAGES; break;  // trace additional informations
	case 5: level = IOTHUBSERVER_TRACE_ALL; break;
	default:
		break;
	}

	m_logLevel = level;
	m_deviceClientMap = gcnew DeviceClientMap();
	m_cancellationTokenSource = gcnew System::Threading::CancellationTokenSource();
	if (!m_registerDevices && !m_x509 && (m_deviceId.find("$") == std::string::npos))
		createFromSymmetricKey(m_hostName, m_deviceId, m_sharedAccessKey);

	if (!m_registerDevices && m_x509 && (m_deviceId.find("$") == std::string::npos))
	{
		X509Certificate2^ certificate = nullptr;
		certificate = loadCertificate(m_deviceId);
		if (certificate == nullptr)
			return OPC_ERR_LOAD;

		String^ deviceId = gcnew String(m_deviceId.c_str());
		auto auth = gcnew DeviceAuthenticationWithX509Certificate(deviceId, certificate, nullptr);
		createFromX509Certificate(m_hostName, m_deviceId, auth);
	}
	
	startPushThread();
	eventManager.startEventProcessing();
	return OPC_OK;
}

int IoTHubServer::startServer()
{
	return OPC_OK;
}

int IoTHubServer::stopServer()
{
	// unregister equipments.
	auto ii = m_modelConfigList.find("unregisterEqt");
	if (ii != m_modelConfigList.end())
	{
		logMessage("stopServer : unregister equipments start");
		{
			ScopedLock sl(m_registerMutex, __FILE__, __FUNCTION__, __LINE__);		
			for (auto eq : m_oldEquipments)
			{
				{
					ScopedUnlock sul(m_registerMutex, __FILE__, __FUNCTION__, __LINE__);
					if (eq.first != m_server) eq.second->unregisterEquipment();
				}	
			}
		}
		
		m_serverEquipment->unregisterEquipment();
		logMessage("stopServer : unregister equipments end");
	}
	
	// stop server start.
	logMessage((boost::format("stopServer : stop %1% start") % m_server).str());
	m_stopServer = true;

	// cancel all tasks.
	logMessage("stopServer : cancel all tasks");
	m_cancellationTokenSource->Cancel();

	eventManager.stopEventProcessing();
	for (ThreadPool::iterator ii = m_threadPool.begin(); ii != m_threadPool.end(); ++ii)
		(*ii)->wait();

	// close devices client & stop server end.
	closeDevices();
	logMessage((boost::format("stopServer : stop %1% end") % m_server).str());
	m_serverStopped = true;

	if (m_logFile != 0)
	{
		fclose(m_logFile);
		m_logFile = 0;
	}

	return 0;
}

void IoTHubServer::sendEvent(String^ buffer, String^ deviceId, MessageProperties& messageProperties)
{
	try
	{
		IoTHubCallback^ callback;
		{
			msclr::lock l(m_deviceClientMap);
			if (m_deviceClientMap.operator->() == nullptr)
				return;

			m_deviceClientMap->TryGetValue(deviceId, callback);
			if (callback == nullptr)
				return;
		}
	
		if (callback->deviceClient() == nullptr)
			return;

		// Corps du message
		Message^ eventMessage = gcnew Message(Encoding::UTF8->GetBytes(buffer));
		eventMessage->ContentType = "application/json";
		eventMessage->ContentEncoding = "utf-8";
		// Propriétés des messages IoT Hub Device To Cloud
		for (auto it = messageProperties.begin(); it!= messageProperties.end(); ++it)
		{
			//"properties": {}
			eventMessage->Properties->Add(gcnew String(it->first.c_str()), gcnew String(it->second.c_str()));
			logMessage(IOTHUBSERVER_TRACE_FULL_MESSAGES, (boost::format("sendEvent : {%1%} -> message property - %2%:%3%")
				% msclr::interop::marshal_as<std::string>(deviceId)
				% it->first.c_str()
				% it->second.c_str()).str());
		}
		
		auto task = callback->deviceClient()->SendEventAsync(eventMessage)->ConfigureAwait(false);
		task.GetAwaiter().GetResult();
		
		logMessage((boost::format("sendEvent : {%1%} -> %2%")
			% msclr::interop::marshal_as<std::string>(deviceId)
			% traceMessage(msclr::interop::marshal_as<std::string>(buffer))).str());
	}
	catch (Exception^ ex)
	{
		logMessage((boost::format("sendEvent : exception on sendEvent {%1%} -> %2%-%3%")
			% msclr::interop::marshal_as<std::string>(deviceId)
			% traceMessage(msclr::interop::marshal_as<std::string>(buffer))
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
	}
}

void IoTHubServer::publish(AsyncJobList& asyncJobList)
{
	for (AsyncJob& i1 : asyncJobList)
	{
		for (iothubMessage& i2 : i1.messages)
		{
			String^ buffer = msclr::interop::marshal_as<String^>(i2.s_message.c_str());
			String^ deviceId = msclr::interop::marshal_as<String^>(i2.s_deviceId.c_str());
			sendEvent(buffer, deviceId, i2.s_messageProperties);
		}
	}
}

DWORD IoTHubServer::pushAllDatas(LPVOID unused)
{
	bool stopThread = false;
	while (!stopThread)
	{
		//if at least one device is connected
		if (connected())
		{
			bool deviceClientStopThread = true; 
			ScopedLock sl(m_registerMutex, __FILE__, __FUNCTION__, __LINE__);
			for (auto it = m_oldEquipments.begin(); it != m_oldEquipments.end(); ++it)
			{
				m_oldEquipmentModified = false;
				if (it->second->noPublish())
					continue;

				Equipment::Ptr equipment = it->second;
				{
					ScopedUnlock sul(m_registerMutex, __FILE__, __FUNCTION__, __LINE__);
					String^ device = gcnew String(equipment->name().c_str());
					if (!connected(device))
						continue;

					AsyncJobList asyncJobList;
					bool hasMessages = true;
					if (m_hasPublishingManager)
					{
						while (!equipment->noPublish())
						{
							asyncJobList.push_back(AsyncJob());
							EventQueue& delayedPublish = asyncJobList.back().delayedPublish;
							equipment->executeDelayedPublish(delayedPublish, true);
						}
						
						for (AsyncJobList::iterator ii = asyncJobList.begin(); ii != asyncJobList.end(); ++ii)
						{
							auto task = IoTHubServer::global().asyncPush(ii)->ConfigureAwait(false);
							ii->status = task.GetAwaiter().GetResult();
						}
						int nb = 0;
						for (AsyncJobList::iterator ii = asyncJobList.begin(); ii != asyncJobList.end(); ++ii)
						{
							nb += ii->status;
						}

						hasMessages = nb != 0;
					}

					if (hasMessages)
					{
						//publish message 
						publish(asyncJobList);
					}

					if (m_stopServer && hasMessages)
						deviceClientStopThread = false;
				}
				
				if (m_oldEquipmentModified)				
					break;
			}
			stopThread = m_stopServer && deviceClientStopThread;
		}
		else if (m_stopServer && !connected())
			stopThread = true;
		
		// Forces immediate garbage collection on all generations
		 GC::Collect();

		Sleep(m_pushPeriod);
	}
	return 0;
}

void IoTHubServer::receivedMessage(std::string& data, std::string& deviceId)
{
	logMessage((boost::format("receivedMessage : {%1%} -> %2%") %deviceId % traceMessage(data)).str());
	json_spirit::mValue jsonMessage;
	try 
	{
		try 
		{
			json_spirit::read_string(data, jsonMessage);
		}
		catch (const json_spirit::Error_position e)
		{
			logMessage((boost::format("receivedMessage : json format error line: %2%, column: %3%, reason: %4%")
				% e.line_
				% e.column_
				% e.reason_).str());
			return;
		}
	}
	catch (const std::exception ex)
	{
		logMessage(ex.what());
		return;
	}

	if (jsonMessage.is_null())
	{
		logMessage((boost::format("receivedMessage : json data is_null !!")).str());
		return;
	}

	if (jsonMessage.type() != json_spirit::obj_type)
	{
		logMessage((boost::format("receivedMessage : receivedMessage type error")).str());
		return;
	}

	processReceivedMessage(m_scriptMessage.luaState.get(), m_scriptMessage.luaScript, jsonMessage.get_obj());
}

int IoTHubServer::createVar(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
{
	std::string equipmentName, dataName, blocName;
	bool ignore = false;
	IoTHubServer::global().cleanPath(sInfoVar, equipmentName, dataName, blocName, ignore);

	IoTHubServer::global().logMessage(IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("createVar : equipment<%1%> data<%2%>")
		% equipmentName.c_str() % dataName.c_str()).str());
	Equipment::Ptr newEquipment;
	{
		ScopedLock sl(m_registerMutex, __FILE__, __FUNCTION__, __LINE__);

		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
		if (equi != m_oldEquipments.end())
		{
			newEquipment = equi->second;
			m_oldEquipments.erase(equi);
			m_newEquipments.insert(std::make_pair(equipmentName, newEquipment));
			m_oldEquipmentModified = true;
		}
		else if ((equi = m_newEquipments.find(equipmentName)) != m_newEquipments.end())
		{
			newEquipment = equi->second;
		}
		else
		{
			newEquipment.reset(new Equipment(equipmentName, sInfoVar));
			m_newEquipments.insert(std::make_pair(equipmentName, newEquipment));
		}
	}

	ulIndInfoVar = allocIndex(sInfoVar, ulIndInfoVar);
	newEquipment->addData(dataName, sInfoVar, ulIndInfoVar, ignore);
	return 0;
}

int IoTHubServer::removeVar(OPCINFOVAR& sInfoVar)
{
	std::string equipmentName, dataName, blocName;
	bool ignore = false;
	IoTHubServer::global().cleanPath(sInfoVar, equipmentName, dataName, blocName, ignore);

	IoTHubServer::global().logMessage(IOTHUBSERVER_TRACE_INFO_MESSAGES, (boost::format("removeVar : equipment<%1%> data<%2%>")
		% equipmentName.c_str() % dataName.c_str()).str());
	Equipment::Ptr equipment;
	{
		ScopedLock sl(m_registerMutex, __FILE__, __FUNCTION__, __LINE__);
		
		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName); // remove var - suppression d'équipement
		if (equi != m_oldEquipments.end())
		{
			equipment = equi->second;
			equipment->removeData(dataName, sInfoVar);
			if (equipment->noData())
			{
				equipment->unregisterEquipment();
				removeDevice(equipmentName);
				equi = m_oldEquipments.erase(equi);
				m_oldEquipmentModified = true;
			}
		}
		else if ((equi = m_newEquipments.find(equipmentName)) != m_newEquipments.end()) // remove var - update d'équipement
		{
			equipment = equi->second;
			equipment->removeData(dataName, sInfoVar);
			if (equipment->noData())
			{
				equipment->unregisterEquipment();
				removeDevice(equipmentName);
				equi = m_newEquipments.erase(equi);
			}
		}
		else
		{
			logMessage((boost::format("removeVar : equipmentName not found %1%") % equipmentName).str());
		}
	}

	return 0;
}

int IoTHubServer::endCreateVars()
{
	eventManager.pushEvent(new EventEndCreateVars);
	return 0;
}

int IoTHubServer::writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice)
{
	Data::Ptr data = getData(ulIndice);
	if (data.get() == 0)
		return 1;
	data->writeVar(data, sInfoVar);

	return 0;
}

IoTHubServer::BlocContext* IoTHubServer::getBlocContext()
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

int IoTHubServer::writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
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
			Equipment::Ptr wEquipment;
			{
				ScopedLock sl(m_registerMutex, __FILE__, __FUNCTION__, __LINE__);
				EquipmentMap::iterator equi = m_oldEquipments.find(blocContext->equipmentName);
				if (equi == m_oldEquipments.end())
				{
					IoTHubServer::global().logMessage((boost::format("writeBloc : equipment name %1% not found") % blocContext->equipmentName).str());
					return 1;
				}
				wEquipment = equi->second;
			}		
			wEquipment->writeBloc(blocContext->queue);
		}
	}

	if (end == FALSE)
	{
		blocContext->started = true;
		blocContext->equipmentName = pszEquipmentName != NULL ? pszEquipmentName : "";
		blocContext->blocName = pszBlocName != NULL ? pszBlocName : "";
		blocContext->mid = messageId();
		blocContext->queue.clear();
	}

	return 0;
}

void IoTHubServer::pushData(Data* data, bool noEvents)
{
	m_initStructure.pFctEcrOPC(data, noEvents);
}

void IoTHubServer::transportType(std::string protocol, TransportType %transportType)
{
	if (protocol == TRANSPORT_TYPE_AMQP)
		transportType = TransportType::Amqp;
	else if (protocol == TRANSPORT_TYPE_AMQP_WS)
		transportType = TransportType::Amqp_WebSocket_Only;
	else if (protocol == TRANSPORT_TYPE_AMQP_TCP)
		transportType = TransportType::Amqp_Tcp_Only;
	else if (protocol == TRANSPORT_TYPE_HTTP)
		transportType = TransportType::Http1;
	else if (protocol == TRANSPORT_TYPE_MQTT)
		transportType = TransportType::Mqtt;
	else if (protocol == TRANSPORT_TYPE_MQTT_WS)
		transportType = TransportType::Mqtt_WebSocket_Only;
	else if (protocol == TRANSPORT_TYPE_MQTT_TCP)
		transportType = TransportType::Mqtt_Tcp_Only;
	else
		transportType = TransportType::Http1;
}

void IoTHubServer::storeLocation(std::string location, StoreLocation %storeLocation)
{
	if (location == CURRENT_USER)
		storeLocation = StoreLocation::CurrentUser;
	else if(location == LOCAL_MACHINE)
		storeLocation = StoreLocation::LocalMachine;
	else
		storeLocation = StoreLocation::CurrentUser;
}

unsigned __int64 OPCInfo::getTimestamp()
{
	if (timestamp == 0)
		timestamp = IoTHubServer::filetimeToTimetMs(fTime);
	return timestamp;
}

bool IoTHubServer::connected()
{
	ScopedLock sl(m_connectedCounterMutex, __FILE__, __FUNCTION__, __LINE__);
	return m_connectedCounter >= 1;
}

bool IoTHubServer::connected(String^ deviceId)
{
	try
	{
		msclr::lock l(m_deviceClientMap);
		if (!m_deviceClientMap->ContainsKey(deviceId))
			return false;

		IoTHubCallback^ callback = nullptr;
		m_deviceClientMap->TryGetValue(deviceId, callback);
		if (callback == nullptr)
			return false;

		if (callback->connected())
			return true;
	}
	catch (Exception^ ex)
	{
		logMessage((boost::format("connected : %1%{%2%}")
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())
			% msclr::interop::marshal_as<std::string>(deviceId->ToString())).str());
	}
	return false;
}
void IoTHubServer::createDevice(const std::string& deviceId)
{
	try
	{
		logMessage((boost::format("createDevice : %1%")
			% deviceId).str());

		if (!m_registerDevices && !m_x509 && (deviceId.find("$") == std::string::npos))
			createFromSymmetricKey(m_hostName, deviceId, m_sharedAccessKey);

		if (!m_registerDevices && m_x509 && (deviceId.find("$") == std::string::npos))
		{
			X509Certificate2^ certificate = nullptr;
			certificate = loadCertificate(m_deviceId);
			if (certificate == nullptr)
				return;

			auto auth = gcnew DeviceAuthenticationWithX509Certificate(gcnew String(deviceId.c_str()), certificate, nullptr);
			createFromX509Certificate(m_hostName, m_deviceId, auth);
		}
	}
	catch (Exception^ ex)
	{
		logMessage((boost::format("createDevice : %1%{%2%}")
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())
			% deviceId).str());
	}
}

void IoTHubServer::removeDevice(const std::string& deviceId, bool registerEquipment)
{
	try
	{
		msclr::lock l(m_deviceClientMap);
		String^ s_device = gcnew String(deviceId.c_str());
		if (!m_deviceClientMap->ContainsKey(s_device))
		{
			logMessage((boost::format("removeDevice : %1% not found")
				% deviceId).str());
			return;
		}

		IoTHubCallback^ callback = nullptr;
		m_deviceClientMap->TryGetValue(s_device, callback);
		if (callback == nullptr)
			return;

		callback->closeDevice();
		callback->deleted();
		if (callback != nullptr)
		{
			delete callback;
			callback = nullptr;
		}

		m_deviceClientMap->Remove(s_device);
		logMessage((boost::format("removeDevice : %1% removed")
			% deviceId).str());

		if (registerEquipment)
			registerOldEquipment(deviceId);
	}
	catch (Exception^ ex)
	{
		logMessage((boost::format("removeDevice : %1%{%2%}")
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())
			% deviceId).str());
	}
}

void IoTHubServer::closeDevices()
{
	msclr::lock l(m_deviceClientMap);
	if (m_deviceClientMap->Count == 0)
		return;

	auto it = m_deviceClientMap->GetEnumerator();
	while (it.MoveNext())
	{
		if (it.Current.Value->deviceClient() == nullptr)
			continue;

		std::string deviceId = msclr::interop::marshal_as<std::string>(it.Current.Key);
		IoTHubCallback^ callback = it.Current.Value;
		if (callback == nullptr) continue;

		try
		{
			callback->closeDevice();
			callback->deleted();
		}
		catch (Exception^ ex)
		{
			logMessage((boost::format("closeDevices :%1%{%2%}")
				% msclr::interop::marshal_as<std::string>(ex->Message->ToString())
				% deviceId).str());
			continue;
		}
	}
}

void IoTHubServer::connectedCounter(bool connected)
{
	ScopedLock sl(m_connectedCounterMutex, __FILE__, __FUNCTION__, __LINE__);
	if (connected)
		InterlockedIncrement(&m_connectedCounter);
	else if (m_connectedCounter > 0)
		InterlockedDecrement(&m_connectedCounter);

	if (m_connectedCounter >= 0)
		logMessage((boost::format("connectedCounter :the number of connected devices is %1%") % m_connectedCounter).str()); }
}}
