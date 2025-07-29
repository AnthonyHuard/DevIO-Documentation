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

#include "EventHubServer.h"
#include "EventEndCreateVars.h"
#include "EventWriteVar.h"
#include <DevIOKitParameter.h>

extern "C" {
#define HSYSSEM HANDLE
#include <devio_srv.h>
}

//BOOST
#include <boost/property_tree/xml_parser.hpp>

using namespace System::Text;
namespace DevIO { namespace EventHubServer {

EventHubServer * EventHubServer::pServer = 0;

typedef std::map<std::string, FieldDesc> DataToFieldMap;
const DataToFieldMap dataToFieldMap = {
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
};
DWORD EventHubServer::m_allocBlocContext = TLS_OUT_OF_INDEXES;

EventHubServer::EventHubServer()
	: m_logFile(0)
	, m_logFileCount(0)
	, m_logLevel(0)
	, m_logBufferSize(0x100000)
	, m_pushPeriod(45)
	, m_maxValuesPerMessage(2000)
	, m_stopThreads(false)
	, m_logBufferFlush(false)
	, m_hasPublishingManager(true)
	, m_server("DevIOEventHubServer")
	, m_eventHubConnectionString("")
	, m_storageConnectionString("")
{
	time(&m_logTime);
}

void EventHubServer::logMessage(const std::string& message)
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
		<< message;

	logFunction((char*)msg.str().c_str());
}

void EventHubServer::logFunction(char* message)
{
	if (m_logFile == 0 || m_logMessageCount > 65536)
	{
		if (m_logFile != 0) fclose(m_logFile);
		std::ostringstream oss;
		oss << m_logDirectory << "\\DevIOEventHubServer_" << m_logTime << "_" << m_logFileCount << ".log";

		m_logFileCount += 1;
		m_logMessageCount = 0;
		if (m_logFile != 0) fclose(m_logFile);

		m_logFile = fopen(oss.str().c_str(), "w");
		if (m_logBuffer.get() == 0)
			m_logBuffer.reset(new char[m_logBufferSize]);
		setvbuf(m_logFile, m_logBuffer.get(), _IOFBF, m_logBufferSize);
	}

	if (m_logFile != 0)
	{
		fprintf(m_logFile, "%s\n", message);
		if (m_logBufferFlush)
			fflush(m_logFile);
		m_logMessageCount += 1;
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

		EventHubServer::WriteValues dataArray;
		if (lua_istable(L, argIndex))
		{
			lua_pushnil(L);  /* first key */
			while (lua_next(L, argIndex) != 0)
			{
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
			EventHubServer::global().logMessage("writeData : equipment name value not found");
			return 0;
		}

		if (bloc && blocName.empty())
		{
			EventHubServer::global().logMessage("writeData : bloc name value not found");
			return 0;
		}

		EventHubServer::global().writeData(equipmentName, blocName, dataArray, writeState, !update);
		return 0;
	}
	static int writeBloc(lua_State* L) {
		return writeBlocOrData(L, true);
	}
};

bool EventHubServer::writeData(std::string const& equipmentName, std::string const& blocName, WriteValues& table, bool writeState, bool noUpdate)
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
	EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
	if (equi == m_oldEquipments.end())
	{
		EventHubServer::global().logMessage((boost::format("writeData : equipment name %1% not found") % equipmentName).str());
		return false;
	}

	wEquipment = equi->second;
	wEquipment->writeData(dataArray, blocName, writeState, noUpdate);
	return true;
}

int EventHubServer::luaPrint(lua_State* L)
{
	const char* s = lua_tostring(L, 1);
	EventHubServer::global().logMessage((boost::format("LUA print : %1%") % s).str());
	return 0;
}

bool EventHubServer::parseConfigFile(const std::string& file)
{
	std::ifstream xmlFile(file);
	if (!xmlFile)
	{
		logMessage((boost::format("parseConfigFile : %1% is not a valid xml file") % file).str());
		return false;
	}

	boost::property_tree::ptree pt;
	boost::property_tree::read_xml(xmlFile, pt);

	std::string logBufferFlush = pt.get("DevIOEventHubServer.<xmlattr>.logFlush", "false");
	if (_stricmp(logBufferFlush.c_str(), "true") == 0)
		m_logBufferFlush = true;

	boost::regex numeric("[0-9]+");
	std::string period = pt.get("DevIOEventHubServer.<xmlattr>.period", "45");
	if (period != "" && boost::regex_match(period, numeric))
		m_pushPeriod = atoi(period.c_str());
	else
	{
		logMessage("parseConfigFile : Failed to parse config file: invalid period value");
		return false;
	}

	std::string msgSize = pt.get("DevIOEventHubServer.<xmlattr>.maxValuesPerMessage", "2000");
	if (msgSize != "" && boost::regex_match(msgSize, numeric))
		m_maxValuesPerMessage = atoi(msgSize.c_str());
	else
		return false;

	m_server = pt.get("DevIOEventHubServer.<xmlattr>.server", "DevIOEventHubServer");
	m_eventHubsNamespace = pt.get("DevIOEventHubServer.<xmlattr>.eventHubsNamespace", "");
	if (m_eventHubsNamespace.empty())
	{
		logMessage("parseConfigFile : eventHubsNamespace value not found");
		return false;
	}

	std::string sharedAccessKeyName = pt.get("DevIOEventHubServer.<xmlattr>.sharedAccessKeyName", "");
	if (!sharedAccessKeyName.empty())
	{
		std::string sharedAccessKey = pt.get("DevIOEventHubServer.<xmlattr>.sharedAccessKey", "");
		if (sharedAccessKey.empty())
		{
			logMessage("parseConfigFile : sharedAccessKey value not found");
			return false;
		}

		m_eventHubConnectionString = (boost::format("Endpoint=sb://%1%.servicebus.windows.net/;SharedAccessKeyName=%2%;SharedAccessKey=%3%")
			% m_eventHubsNamespace
			% sharedAccessKeyName
			% sharedAccessKey).str();
	}

	m_eventHubsNamespace = pt.get("DevIOEventHubServer.<xmlattr>.eventHubsNamespace", "");
	if (m_eventHubsNamespace.empty())
	{
		logMessage("parseConfigFile : eventHubsNamespace value not found");
		return false;
	}

	m_eventHubName = pt.get("DevIOEventHubServer.<xmlattr>.eventHubName", "");
	m_storageContainerName = pt.get("DevIOEventHubServer.<xmlattr>.storageContainerName", "");
	std::string storageAccountName = pt.get("DevIOEventHubServer.<xmlattr>.storageAccountName", "");
	if (!storageAccountName.empty())
	{
		std::string storageAccountKey = pt.get("DevIOEventHubServer.<xmlattr>.storageAccountKey", "");
		if (storageAccountKey.empty())
		{
			logMessage("parseConfigFile : storageAccountKey value not found");
			return false;
		}

		m_storageConnectionString = (boost::format("DefaultEndpointsProtocol=https;AccountName=%1%;AccountKey=%2%")
			% storageAccountName
			% storageAccountKey).str();
	}

	try
	{
		for (boost::property_tree::ptree::value_type const& m : pt.get_child("DevIOEventHubServer"))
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
			else if (m.first == "EventHubToDevice")
			{
				if (!parseEventHubToDevice(scriptMessage(), m.second))
					return false;
			}
			else if (m.first == "EventHubStorage")
			{
				StorageConfig::Ptr storageConfig = std::make_shared<StorageConfig>();
				if (!parseEventHubStorage(*storageConfig, m.second))
					return false;
				m_storageConfigList[storageConfig->equipmentName] = storageConfig;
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

bool EventHubServer::parseModel(ModelConfig &model, const boost::property_tree::ptree& m, bool one)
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

		model.eventHubName = m.get("<xmlattr>.eventHubName", "");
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
			if (e.first == "DeviceToEventHubMessage") //device to Event Hub Message format
			{
				if (one)
					return false;

				std::string dteMessageFormat = e.second.data();
				if (dteMessageFormat.empty())
					return false;

				if (!setdteMessageFormat(model, dteMessageFormat))
					return false;
				one = true;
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

bool EventHubServer::setdteMessageFormat(ModelConfig& model, const std::string& dtcMessageFormat)
{
	return parseMessageTemplate(model.m_messageTemplate, dtcMessageFormat);
}

bool EventHubServer::parseMessageTemplate(TemplateElement& tmpl, const std::string& model)
{
	json_spirit::mValue jsonMessage;
	try {

		json_spirit::read_string_or_throw(model, jsonMessage);
	}
	catch (const json_spirit::Error_position e)
	{
		EventHubServer::global().logMessage((boost::format("parseMessageTemplate : json format error line: %1%, column: %2%, reason: %3%")
			% e.line_
			% e.column_
			% e.reason_.c_str()).str());
		return false;
	}

	if (jsonMessage.type() != json_spirit::obj_type)
	{
		EventHubServer::global().logMessage((boost::format("parseMessageTemplate : model type error")).str());
		return false;
	}

	return parseMessageTemplate(tmpl, jsonMessage);
}

bool EventHubServer::parseIgnoredData(const boost::property_tree::ptree& e)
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

bool EventHubServer::parseEventHubStorage(StorageConfig &storage, const boost::property_tree::ptree& e)
{
	try
	{
		std::string equipmentName = e.get("<xmlattr>.equipmentName", "");
		if (equipmentName.empty())
		{
			logMessage("parseEventHubStorage : equipment name not found");
			return false;
		}
		storage.equipmentName = equipmentName;

		std::string eventHubName = e.get("<xmlattr>.eventHubName", "");
		if (eventHubName.empty() && m_eventHubName.empty())
		{
			logMessage("parseEventHubStorage : eventHub name not found");
			return false;
		}
		storage.eventHubName = eventHubName;

		std::string storageContainerName = e.get("<xmlattr>.storageContainerName", "");
		if (storageContainerName.empty() && m_storageContainerName.empty())
		{
			logMessage("parseEventHubStorage : storageContainer name not found");
			return false;
		}
		storage.storageContainerName = storageContainerName;

		std::string consumerGroup = e.get("<xmlattr>.consumerGroup", "");
		if (consumerGroup.empty())
		{
			logMessage("parseEventHubStorage : consumer group not found");
			return false;
		}
		storage.consumerGroup = consumerGroup;	
	}
	catch (std::exception const& exc)
	{
		logFunction((char*)exc.what());
		return false;
	}

	return true;
}

bool EventHubServer::parseIgnoredEquipment(const boost::property_tree::ptree& e)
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

bool EventHubServer::parseEventHubToDevice(ScriptMessage& scriptMessage, const boost::property_tree::ptree& e)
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

				lua_pushcfunction(L, &EventHubServer::luaPrint);
				lua_setglobal(L, "print");
				lua_pushcfunction(L, &EventHubServer::luaPrint);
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

void jsonPushString(lua_State* L, const char* s) { lua_pushstring(L, s); }
void jsonPushInteger(lua_State* L, int i) { lua_pushinteger(L, i); }

template<class T>
bool jsonToLua(json_spirit::mValue const& val, lua_State* lua, T index, void(*push)(lua_State*L, T i));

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
bool jsonToLua(json_spirit::mValue const& val, lua_State* lua, T index, void(*pushIndex)(lua_State*L, T i))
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

void EventHubServer::processReceivedMessage(lua_State* L, const std::string& script, json_spirit::mObject& dataObj)
{
	if (script.empty())
		return;
	logMessage((boost::format("processReceivedMessage : LUA script -> %1%") % script).str());
	try
	{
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

std::string EventHubServer::prepareDate(const ModelConfig* model, const Equipment& eq, OPCInfo& opcInfo)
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

void EventHubServer::replace(const ModelConfig* model, std::string& strToReplace, const Equipment& eq, OPCInfo& opcInfo)
{
	for (auto di : dataToFieldMap)
	{
		std::string::size_type pos;
		if ((pos = strToReplace.find("$" + di.first)) != std::string::npos)
			replaceAll(strToReplace, "$" + di.first, getValue(model, eq, di.second.id, opcInfo).get_str());
	}
}

std::string EventHubServer::getServerName()
{
	if (m_serverName.empty())
	{
		std::string serverName;
		ULONG	ulLength = MAX_COMPUTERNAME_LENGTH + 1;
		std::auto_ptr<wchar_t> buffer(new wchar_t[ulLength]);
		if (GetComputerName(buffer.get(), &ulLength) != 0)
		{
			std::wstring ws(buffer.get());
			std::string str(ws.begin(), ws.end());
			serverName = str;
		}

		m_serverName = serverName;
	}
	return m_serverName;
}

std::string EventHubServer::getServerVersion()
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

json_spirit::mValue EventHubServer::getValue(const ModelConfig* model, const Equipment& eq, int position, OPCInfo& opcInfo)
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
	default:
		break;
	}

	return val;
}

std::string EventHubServer::mValueToString(const json_spirit::mValue& v)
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

unsigned __int64 EventHubServer::filetimeToTimetMs(const FILETIME& ft)
{
	ULARGE_INTEGER ull;
	ull.LowPart = ft.dwLowDateTime;
	ull.HighPart = ft.dwHighDateTime;

	return ull.QuadPart / 10000ULL - 11644473600000ULL;
}

void EventHubServer::replaceAll(std::string& str, const std::string& from, const std::string& to)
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

bool EventHubServer::parseMessageTemplate(TemplateElement& messageTemplate, json_spirit::mValue& model)
{
	return parseMessageTemplate(messageTemplate, model, "");
}

bool EventHubServer::parseMessageTemplate(TemplateElement& element, json_spirit::mValue& model, const std::string& name)
{
	std::string fieldName;
	DataToFieldMap::const_iterator foundItem;

	element.type = model.type();
	element.name = name;
	element.key = false;
	element.nameField = 0;
	if (!element.name.empty()
		&& element.name[0] == '$'
		&& (foundItem = dataToFieldMap.find(element.name.substr(1))) != dataToFieldMap.end())
	{
		element.nameField = foundItem->second.id;
	}

	if (element.type == json_spirit::obj_type)
		return parseMessageTemplate(element, model.get_obj());
	else if (element.type == json_spirit::array_type)
		return parseMessageTemplate(element, model.get_array());
	else if (element.type == json_spirit::str_type && (fieldName = model.get_str()).find('$') == 0)
	{
		foundItem = dataToFieldMap.find(fieldName.substr(1));
		if (foundItem != dataToFieldMap.end())
		{
			element.field = foundItem->second.id;
			element.type = foundItem->second.type;
			element.key = foundItem->second.isKey;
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

bool EventHubServer::parseMessageTemplate(TemplateElement& element, json_spirit::mObject& model)
{
	for (json_spirit::mObject::iterator ii = model.begin(); ii != model.end(); ++ii)
	{
		element.content.push_back(TemplateElement());
		if (!parseMessageTemplate(element.content.back(), ii->second, ii->first))
			return false;
	}

	return true;
}

bool EventHubServer::parseMessageTemplate(TemplateElement& element, json_spirit::mArray& model)
{
	for (json_spirit::mArray::iterator ii = model.begin(); ii != model.end(); ++ii)
	{
		element.content.push_back(TemplateElement());
		if (!parseMessageTemplate(element.content.back(), *ii, ""))
			return false;
	}

	return true;
}

std::string ModelConfig::getMessageSubKey(TemplateElement& element, const Equipment& eq, OPCInfo& infos)
{
	if (element.type == json_spirit::array_type)
		return std::string();

	std::string key;
	if (element.type != json_spirit::obj_type && element.field != 0 && element.key)
	{
		json_spirit::mValue v = EventHubServer::global().getValue(this, eq, element.field, infos);
		key = EventHubServer::mValueToString(v);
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

bool ModelConfig::messageTriage(const Equipment& eq, MessageTriageMap& messagePool, OPCInfo& infos)
{
	MessageTriageSubMap& triageMap = messagePool[eq.name()];

	std::string subKey = getMessageSubKey(m_messageTemplate, eq, infos);
	json_spirit::mValue& value = triageMap[subKey];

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
			json_spirit::mValue v = EventHubServer::global().getValue(this, eq, elem.nameField, infos);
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
			json_spirit::mValue v = EventHubServer::global().getValue(this, eq, element.nameField, infos);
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
		value = EventHubServer::global().getValue(this, eq, element.field, infos);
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

void EventHubServer::cleanPath(OPCINFOVAR& sInfoVar, std::string& equipmentName, std::string& dataName, std::string& blocName, bool& ignore)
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
			//			dataName = dataName.substr(0, pos) + ":" /* "REMOTE" */ + dataName.substr(pos + 1);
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

Data::Ptr EventHubServer::getData(ULONG index)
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
		logMessage((boost::format("getData failed: : %1%")
			% msclr::interop::marshal_as<std::string>(ex->ToString())).str());
	}
	return result;
}

void EventHubServer::registerData(Data::Ptr data)
{
	ScopedLock sl(m_varListMutex);

	m_infovarMap.insert(std::make_pair(data->index(), data));
}

void EventHubServer::unRegisterData(Data::Ptr data)
{
	ScopedLock sl(m_varListMutex);

	m_infovarMap.erase(data->index());
}

void EventHubServer::registerNewEquipments()
{
	{
		ScopedLock sl(m_registerMutex);
		if (m_serverEquipment.get() == 0)
		{
			EquipmentMap::iterator ii = m_newEquipments.find(m_server);
			if (ii != m_newEquipments.end())
			{
				m_serverEquipment = ii->second;
				m_oldEquipments.insert(*ii);
				m_newEquipments.erase(ii);
				m_serverEquipment->registerData();
				m_serverEquipment->registerEquipment();
				m_serverEquipment->sendRegisterMessage();
			}
		}

		bool newThing = false;
		EquipmentMap::iterator ti;
		while ((ti = m_newEquipments.begin()) != m_newEquipments.end())
		{
			try
			{
				ti->second->registerData();
				ti->second->registerEquipment();

				if (ti->second->storage().get() != nullptr)
					createEventProcessorHost(ti->second->storage(), *ti->second);
				
				if (!ti->second->dataModel()->eventHubName.empty() && ti->second->dataModel()->eventHubName != m_eventHubName)
					createFromConnectionString(ti->second->dataModel()->eventHubName);
					
				ti->second->sendRegisterMessage();
				newThing = true;
				m_oldEquipments.insert(*ti);
				m_newEquipments.erase(ti);
			}
			catch (Exception^ ex)
			{
				logMessage((boost::format("registerNewEquipments : %1%")
					% msclr::interop::marshal_as<std::string>(ex->ToString())).str());
			}
		}
	}
}

ModelConfig::Ptr EventHubServer::selectModel(const std::string &name, const std::string &equipementName, const std::string &parameters) const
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

StorageConfig::Ptr EventHubServer::selectStorage(const std::string &equipementName) const
{
	auto ii = m_storageConfigList.find(equipementName);
	if (ii == m_storageConfigList.end())
		return StorageConfig::Ptr();

	return ii->second;
}

ULONG EventHubServer::allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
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

void EventHubServer::queueDelayedPublish(Event::Ptr evnt)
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

Task<int>^ EventHubServer::asyncPush(AsyncJobList::iterator ii)
{
	OPCInfoListMap& opcInfoVarMap = ii->opcValueList;

	EventHubServer::EventQueue& delayedPublish = ii->delayedPublish;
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

				opcInfoVarMap[ewv->model()].push_back(std::make_pair(data->equipment().lock(), OPCInfo(data, value, ewv->state(), ewv->time(), ewv->typeRecord(), ewv->histoValue(), ewv->isHisto())));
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
		}
	}

	for (auto i1 : messagePool)
	{
		ModelConfig::Ptr eqtModel = i1.first;
		for (auto i2 : i1.second)
		{
			for (auto i3 : i2.second)
			{
				if (i3.second.type() == json_spirit::null_type)
					continue;

				ii->messages.push_back(EventHubMessage());
				EventHubMessage& msg = ii->messages.back();

				std::string eventHubName = m_eventHubName;
				if (!eqtModel->eventHubName.empty())
					eventHubName = eqtModel->eventHubName;

				msg.s_message = json_spirit::write_string(i3.second, 0, eqtModel->precisionOfDoubles);
				msg.s_eventHubName = eventHubName;
			}
		}
	}

	return Task::FromResult(ret);
}

bool EventHubServer::executeDelayedPublish(AsyncJobList& asyncJobList, bool sync)
{
	bool ret = false;
	{
		ScopedLock sl(m_delayedWriteMutex);
		while (!m_delayedPublish.empty())
		{
			asyncJobList.push_back(EventHubServer::AsyncJob());
			EventQueue& delayedPublish = asyncJobList.back().delayedPublish;
			if (m_delayedPublish.size() < m_maxValuesPerMessage)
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
		auto task = asyncPush(ii)->ConfigureAwait(false);
		ii->status = task.GetAwaiter().GetResult();
	}
	int nb = 0;
	for (AsyncJobList::iterator ii = asyncJobList.begin(); ii != asyncJobList.end(); ++ii)
	{
		nb += ii->status;
	}

	return nb != 0;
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

int EventHubServer::createFromConnectionString(const std::string& eventHubName)
{
	try
	{
		String^ evtHubName = gcnew String(eventHubName.c_str());
		EventHubsConnectionStringBuilder^ connectionStringBuilder = gcnew EventHubsConnectionStringBuilder(gcnew String(m_eventHubConnectionString.c_str()));
		connectionStringBuilder->EntityPath = evtHubName;
		
		EventHubClient^ eventHubClient = EventHubClient::CreateFromConnectionString(connectionStringBuilder->ToString());
		if (eventHubClient == nullptr)
		{
			logMessage((boost::format("createFromConnectionString : create EventHubClient for %1% Failed") % eventHubName).str());
			return OPC_ERR_LOAD;
		}

		if (!m_eventHubClientMap->ContainsKey(evtHubName))
		{
			m_eventHubClientMap->Add(evtHubName, eventHubClient);

			boost::shared_ptr<DevIO::kit::Thread> thread(new DevIO::kit::Thread);
			thread->start(this, &EventHubServer::pushAllDatas);
			m_threadPool.push_back(thread);

			logMessage((boost::format("createFromConnectionString : create EventHubClient for %1% succeed") % eventHubName).str());
		}		
		else
			static_cast<EventHubClientMap ^>(m_eventHubClientMap)[evtHubName] = eventHubClient;
		
		return OPC_OK;
	}
	catch (Exception^ ex)
	{
		logMessage((boost::format("createFromConnectionString : exception on create EventHubClient for %1% -> %2%")
			% eventHubName
			% msclr::interop::marshal_as<std::string>(ex->ToString())).str());
	}

	return OPC_ERR_LOAD;
}

void EventHubServer::createEventProcessorHost(StorageConfig::Ptr storage, Equipment& equipment)
{
	try
	{
		EventProcessorHost^ eventProcessorHost = gcnew EventProcessorHost(
			gcnew String(storage->eventHubName.c_str()),
			storage->consumerGroup.empty() ? PartitionReceiver::DefaultConsumerGroupName : gcnew String(storage->consumerGroup.c_str()),
			gcnew String(m_eventHubConnectionString.c_str()),
			gcnew String(m_storageConnectionString.c_str()),
			storage->storageContainerName.empty() ? gcnew String(m_storageContainerName.c_str()) : gcnew String(storage->storageContainerName.c_str()));
		
		if (eventProcessorHost == nullptr)
		{
			logMessage((boost::format("createEventProcessorHost : create EventProcessorHost for equipment %1% failed") % storage->equipmentName).str());
			return;
		}
	
		EventProcessorFactory^ eventProcessorFactory = gcnew EventProcessorFactory(equipment);
		eventProcessorHost->RegisterEventProcessorFactoryAsync(eventProcessorFactory);
		equipment.registerEventProcessorHost(eventProcessorHost);
		logMessage((boost::format("createEventProcessorHost : create EventProcessorHost for equipment %1% succeed") % storage->equipmentName).str());
	}
	catch (Exception^ ex)
	{
		logMessage((boost::format("createEventProcessorHost : exception on create EventProcessorHost for %1% -> %2%")
			% storage->equipmentName
			% msclr::interop::marshal_as<std::string>(ex->ToString())).str());
	}
}

int EventHubServer::initServer(OPCINIT& sInit)
{
	//Sleep(30000);
	pServer = this;
	m_initStructure = sInit;

	m_pathBase = std::string(m_initStructure.achPathBase) + "\\";
	m_pathBin = std::string(m_initStructure.achPathBin) + "\\";
	m_logDirectory = m_pathBin + "..\\log";
	time(&m_logTime);
	logMessage((boost::format("initServer : %1%") % m_server).str());

	m_pathConfigFile = m_pathBase + "DevioEventHubServer.xml";
	struct stat fs;
	if (stat(m_pathConfigFile.c_str(), &fs) != 0)
		m_pathConfigFile = m_pathBin + "DevioEventHubServer.xml";
	if (!parseConfigFile(m_pathConfigFile))
		return OPC_ERR_LOAD;

	EVTHUBSERVER_TRACE_LEVELS level = EVTHUBSERVER_TRACE_FULL_MESSAGES;
	switch (m_initStructure.usLogging)
	{
	case 0: level = EVTHUBSERVER_TRACE_START_MESSAGES; break; //only start of data messages.
	case 1: level = EVTHUBSERVER_TRACE_FULL_MESSAGES; break; //full data messages.		
	default:
		break;
	}

	m_logLevel = level;

	m_eventHubClientMap = gcnew EventHubClientMap();
	if (!m_eventHubName.empty())
	{
		if (createFromConnectionString(m_eventHubName) != OPC_OK)
			return OPC_ERR_LOAD;
	}

	eventManager.startEventProcessing();
	return OPC_OK;
}

int EventHubServer::startServer()
{
	return OPC_OK;
}

int EventHubServer::stopServer()
{
	for (auto eq : m_oldEquipments)
	{
		if (eq.first != m_server)
		{
			eq.second->unregisterEquipment();
			eq.second->unregisterEventProcessorHost();
		}		
	}
	m_serverEquipment->unregisterEquipment();

	// stop server start.
	logMessage((boost::format("stopServer : stop %1% start") % m_server).str());
	eventManager.stopEventProcessing();
	m_stopThreads = true;

	for (ThreadPool::iterator ii = m_threadPool.begin(); ii != m_threadPool.end(); ++ii)
		(*ii)->wait();

	// close event Hub clients.
	closeEventHubClients();
	logMessage((boost::format("stopServer : stop %1% end") % m_server).str());
	if (m_logFile != 0)
	{
		fclose(m_logFile);
		m_logFile = 0;
	}

	return 0;
}

template<class T>
void sendEvent(T eventData, EventHubClient^ eventHubClient)
{
	eventHubClient->SendAsync(eventData);
}

void EventHubServer::publish(AsyncJobList& asyncJobList)
{
	for (AsyncJob& i1 : asyncJobList)
	{
		for (EventHubMessage& i2 : i1.messages)
		{
			String^ buffer = msclr::interop::marshal_as<String^>(i2.s_message.c_str());
			String^ eventHubName = msclr::interop::marshal_as<String^>(i2.s_eventHubName.c_str());

			String^ message = gcnew String("");
			if (m_logLevel == EVTHUBSERVER_TRACE_START_MESSAGES)
			{
				// first 30 characters of messages.
				message = buffer->Substring(0, 30);
				message += "...}";
			}
			else
				message = buffer;

			try
			{
				msclr::lock l(m_eventHubClientMap);
				if (m_eventHubClientMap.operator->() == nullptr)
					continue;

				EventHubClient^ eventHubClient;
				m_eventHubClientMap->TryGetValue(eventHubName, eventHubClient);
				if (eventHubClient == nullptr)
					continue;

				EventData^ eventData = gcnew EventData(Encoding::UTF8->GetBytes(buffer));
				eventData->ContentType = "application/json";
				sendEvent(eventData, eventHubClient);

				logMessage((boost::format("sendEvent : {%1%} -> %2%")
					% msclr::interop::marshal_as<std::string>(eventHubName)
					% msclr::interop::marshal_as<std::string>(message)).str());
			}
			catch (Exception^ ex)
			{
				logMessage((boost::format("sendEvent : exception on sendEvent {%1%} -> %2%-%3%")
					% msclr::interop::marshal_as<std::string>(eventHubName)
					% msclr::interop::marshal_as<std::string>(message)
					% msclr::interop::marshal_as<std::string>(ex->ToString())).str());
				continue;
			}	
		}
	}
}

DWORD EventHubServer::pushAllDatas(LPVOID unused)
{
	bool stopThread = false;
	while (!stopThread)
	{
		AsyncJobList asyncJobList;
		if (m_stopThreads)
			stopThread = true;
		else
		{
			bool hasMessages = true;
			if (m_hasPublishingManager)
			{
				hasMessages = executeDelayedPublish(asyncJobList, true);
			}

			if (hasMessages)
			{
				//publish message 
				publish(asyncJobList);
			}

			stopThread = m_stopThreads && !hasMessages;
		}

		Sleep(m_pushPeriod);
	}

	return 0;
}

void EventHubServer::receivedMessage(std::string& data, std::string& equipmentName)
{
	std::string message = "";
	if (m_logLevel == EVTHUBSERVER_TRACE_START_MESSAGES)
	{
		// first 30 characters of messages.
		message = data.substr(0, 30);
		message += "...}";
	}
	else
		message = data;

	logMessage((boost::format("receivedMessage : {%1%} -> %2%") % equipmentName % message).str());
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
	catch (Exception^ ex)
	{
		logMessage((boost::format("receivedMessage : %1%")
			% msclr::interop::marshal_as<std::string>(ex->ToString())).str());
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

int EventHubServer::createVar(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
{
	std::string equipmentName, dataName, blocName;
	bool ignore = false;
	EventHubServer::global().cleanPath(sInfoVar, equipmentName, dataName, blocName, ignore);

	Equipment::Ptr newEquipment;
	{
		ScopedLock sl(m_registerMutex);

		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
		if (equi != m_oldEquipments.end())
		{
			newEquipment = equi->second;
			m_oldEquipments.erase(equi);
			m_newEquipments.insert(std::make_pair(equipmentName, newEquipment));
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

int EventHubServer::removeVar(OPCINFOVAR& sInfoVar)
{
	std::string equipmentName, dataName, blocName;
	bool ignore = false;
	EventHubServer::global().cleanPath(sInfoVar, equipmentName, dataName, blocName, ignore);

	Equipment::Ptr equipment;
	{
		ScopedLock sl(m_registerMutex);

		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);  // remove var - suppression d'équipement
		if (equi != m_oldEquipments.end())
		{
			equipment = equi->second;
			equipment->removeData(dataName, sInfoVar);
			if (equipment->noData())
			{
				equipment->unregisterEquipment();
				removeDevice(equipmentName);
				equi = m_oldEquipments.erase(equi);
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

void EventHubServer::removeDevice(const std::string& deviceId)
{
	try
	{
		msclr::lock l(m_eventHubClientMap);
		String^ s_device = gcnew String(deviceId.c_str());
		if (!m_eventHubClientMap->ContainsKey(s_device))
		{
			logMessage((boost::format("removeDevice : %1% not found")
				% deviceId).str());
			return;
		}

		EventHubClient^ eventHubClient = nullptr;
		m_eventHubClientMap->TryGetValue(s_device, eventHubClient);
		if (eventHubClient == nullptr)
			return;

		eventHubClient->CloseAsync();
		m_eventHubClientMap->Remove(s_device);
		logMessage((boost::format("removeDevice : %1% removed")
			% deviceId).str());
	}
	catch (Exception^ ex)
	{
		logMessage((boost::format("removeDevice : %1%{%2%}")
			% msclr::interop::marshal_as<std::string>(ex->Message->ToString())
			% deviceId).str());
	}
}

int EventHubServer::endCreateVars()
{
	eventManager.pushEvent(new EventEndCreateVars);
	return 0;
}

int EventHubServer::writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice)
{
	Data::Ptr data = getData(ulIndice);
	if (data.get() == 0)
		return 1;
	data->writeVar(data, sInfoVar);

	return 0;
}

EventHubServer::BlocContext* EventHubServer::getBlocContext()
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

int EventHubServer::writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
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

	return 0;
}

void EventHubServer::pushData(Data* data, bool noEvents)
{
	m_initStructure.pFctEcrOPC(data, noEvents);
}

unsigned __int64 OPCInfo::getTimestamp()
{
	if (timestamp == 0)
		timestamp = EventHubServer::filetimeToTimetMs(fTime);
	return timestamp;
}

void EventHubServer::closeEventHubClients()
{
	{
		msclr::lock l(m_eventHubClientMap);
		if (m_eventHubClientMap->Count == 0)
			return;

		auto it = m_eventHubClientMap->GetEnumerator();
		for (; it.MoveNext();)
		{
			std::string evtHubName = msclr::interop::marshal_as<std::string>(it.Current.Key);
			EventHubClient^ eventHubClient = it.Current.Value;
			if (eventHubClient == nullptr)
				continue;

			try
			{
				logMessage((boost::format("closeEventHubClients : close EventHubClient for %1%")
					% evtHubName).str());
				eventHubClient->CloseAsync();
			}
			catch (Exception^ ex)
			{
				logMessage((boost::format("closeEventHubClients : %1%")
					% msclr::interop::marshal_as<std::string>(ex->Message->ToString())).str());
			}
		}
	}
}
}}
