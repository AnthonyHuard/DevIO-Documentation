//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning(disable: 4503)

#include "MqttServer.h"
#include "EventEndCreateVars.h"
#include "EventWriteVar.h"
#include "DevIOKitScrambleText.h"

extern "C" {
#define HSYSSEM HANDLE
#include <devio_srv.h>
}

extern "C" __declspec(dllimport) USHORT DevIOGetVersion(_PDEVIO_VERSION pDevIOVersion);

//BOOST
#include <boost/property_tree/xml_parser.hpp>

#include <iostream>
#include <direct.h>
#include <future>

#include <codecvt>
#include <locale>


namespace DevIO { namespace MqttServer {

std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> strconverter;

MqttServer * MqttServer::pServer = 0;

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
		{ "ObjectTypeName",{ 11, json_spirit::str_type, true } },
		{ "State",{ 12, json_spirit::int_type, false } },
		{ "Type",{ 13, json_spirit::int_type, false } },
		{ "EquipmentName",{ 14, json_spirit::str_type, true } },
		{ "DataName",{ 15, json_spirit::str_type, true } },
		{ "ServerName",{ 16, json_spirit::str_type, true } },
		{ "IsHisto",{ 17, json_spirit::bool_type, false } },
		{ "NowISO",{ 18, json_spirit::str_type, false } },
		{ "Now",{ 19, json_spirit::int_type, false } },
		{ "BlocName",{ 20, json_spirit::str_type, true } },
		{ "EquipmentAddress",{ 21, json_spirit::str_type, true } },
		{ "EquipmentParameters",{ 22, json_spirit::str_type, true } },
		{ "DataAddress",{ 23, json_spirit::str_type, true } },
		{ "ServerVersion",{ 24, json_spirit::str_type, true } },
		{ "RecordType",{ 25, json_spirit::int_type, true } },
		{ "HistoValue",{ 26, json_spirit::bool_type, true } },
		{ "AlarmFamily",{ 27, json_spirit::bool_type, true } },
		{ "Internal",{ 28, json_spirit::bool_type, true } },
		{ "Family",{ 29, json_spirit::int_type, true } },
		{ "Alarm",{ 30, json_spirit::bool_type, true } },
		{ "ObjectType",{ 31, json_spirit::int_type, false } },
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
	{ 11, "ObjectTypeName" },
	{ 12, "State" },
	{ 13, "Type" },
	{ 14, "EquipmentName" },
	{ 15, "DataName" },
	{ 16, "ServerName" },
	{ 17, "IsHisto" },
	{ 18, "NowISO" },
	{ 19, "Now" },
	{ 20, "BlocName" },
	{ 21, "EquipmentAddress" },
	{ 22, "EquipmentParameters" },
	{ 23, "DataAddress" },
	{ 24, "ServerVersion" },
	{ 25, "RecordType" },
	{ 26, "HistoValue" },
	{ 27, "AlarmFamily" },
	{ 28, "Internal" },
	{ 29, "Family" },
	{ 30, "Alarm" },
	{ 31, "ObjectType" },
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


const std::set<std::string> modelNames = { "data", "registerEqt", "unregisterEqt", "connected", "closing" };

DWORD MqttServer::m_allocBlocContext = TLS_OUT_OF_INDEXES;

MqttServer::MqttServer()
	: m_stopThreads(false)
	, m_logFile(0)
	, m_logFileCount(0)
	, m_logBufferSize(0x100000)
	, m_logBufferFlush(false)
	, m_hasPublishingManager(true)
	, m_pushPeriod(45)
	, m_server("DevIOMQTTServer")
	, m_logLevel(0)
	, m_keepaliveInterval(30)
	, m_connectTimeout(30)
	, m_ack(false)
	, m_cleanSession(false)
	, m_maxValuesPerMessage(2000)
	, m_messageId(1)
{
	time(&m_logTime);
	InitializeSRWLock(&m_srwLock);
}

void MqttServer::log_function(enum MQTTASYNC_TRACE_LEVELS level, char* message)
{
	MqttServer::global().logFunction(level, message);
}

void MqttServer::logMessage(enum MQTTASYNC_TRACE_LEVELS level, const std::string& message)
{
	SYSTEMTIME systime;
	::GetLocalTime(&systime);

	std::ostringstream msg;
	msg << std::setw(4) << std::setfill('0') << systime.wYear
		<< std::setw(2) << std::setfill('0') << systime.wMonth
		<< std::setw(2) << std::setfill('0') << systime.wDay << " "
		<< std::setw(2) << std::setfill('0') << systime.wHour
		<< std::setw(2) << std::setfill('0') << systime.wMinute
		<< std::setw(2) << std::setfill('0') << systime.wSecond << "."
		<< std::setw(3) << std::setfill('0') << systime.wMilliseconds << " "
		<< message;

	logFunction(level, (char*)msg.str().c_str());
}

void MqttServer::logFunction(enum MQTTASYNC_TRACE_LEVELS level, char* message)
{
	if (level < m_logLevel)
		return;

	if (m_stopThreads)
		return;

	if (m_logFile == 0 || m_logMessageCount > 65536)
	{
		// Implement a exclusive Lock (Write Lock)
		AcquireSRWLockExclusive(&m_srwLock);

		if (m_logFile == 0 || m_logMessageCount > 65536)
		{
			if (m_logFile != 0) fclose(m_logFile);
			std::ostringstream oss;
			oss << m_logDirectory << "\\DevIOMqttServer_" << m_logTime << "_" << m_logFileCount << ".log";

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

		// 1.date 2.time 3.thread id 4.function nesting level 5.function entry (>) or exit (<) 6.function name : line of source code file 7.return value (if there is one)
		// 19700101 010000.000 (1152206656) (0)> MQTTClient_connect:893
		fprintf(m_logFile, "%s\n", message); 
		if (m_logBufferFlush)
			fflush(m_logFile);
		m_logMessageCount += 1;

		// Unlock the resources
		ReleaseSRWLockShared(&m_srwLock);
	}
}

bool MqttServer::parseConfigFile(const std::string& file)
{
	std::ifstream xmlFile(file);
	if (!xmlFile)
		return false;

	boost::property_tree::ptree pt;
	boost::property_tree::read_xml(xmlFile, pt);

	boost::regex numeric("[0-9]+");
	std::string period = pt.get("DevIOMqttServer.<xmlattr>.period", "45");
	if (period != "" && boost::regex_match(period, numeric))
		m_pushPeriod = atoi(period.c_str());
	else
	{
		logMessage(MQTTASYNC_TRACE_ERROR, "Failed to parse config file: invalid period value");
		return false;
	}

	std::string logBufferFlush = pt.get("DevIOMqttServer.<xmlattr>.logFlush", "false");
	if (_stricmp(logBufferFlush.c_str(), "true") == 0)
		m_logBufferFlush = true;

	m_server = pt.get("DevIOMqttServer.<xmlattr>.server", "DevIOMQTTServer");

	std::string hostname = pt.get("DevIOMqttServer.<xmlattr>.hostname", "");
	if (hostname != "")
		strncpy(m_initStructure.achServerAddress, hostname.c_str(), sizeof m_initStructure.achServerAddress - 1);
	std::string port = pt.get("DevIOMqttServer.<xmlattr>.port", "");
	if (port != "" && boost::regex_match(port, numeric))
		m_initStructure.iServerIpPort = atoi(port.c_str());
	else if (port != "")
		return false;
	std::string clientId = pt.get("DevIOMqttServer.<xmlattr>.clientId", "");
	size_t p;
	if ((p = m_server.find("$ServerName")) != std::string::npos)
	{
		m_server.replace(p, 11, getValue(nullptr, Equipment(), 16, OPCInfo()).get_str());
	}
	if ((p = clientId.find("$ServerName")) != std::string::npos)
	{
		clientId.replace(p, 11, getValue(nullptr, Equipment(), 16, OPCInfo()).get_str());
	}
	if (clientId != "")
		strncpy(m_initStructure.achServerModule, clientId.c_str(), sizeof m_initStructure.achServerModule - 1);
	std::string websockets = pt.get("DevIOMqttServer.<xmlattr>.websockets", "");
	if (websockets != "")
		m_initStructure.bHisto = websockets == "true" || websockets == "1";

	m_user = pt.get("DevIOMqttServer.<xmlattr>.user", "");
	m_pwd = pt.get("DevIOMqttServer.<xmlattr>.password", "");
	m_endpoint = pt.get("DevIOMqttServer.<xmlattr>.endpoint", "");
	m_certStore = pt.get("DevIOMqttServer.<xmlattr>.certStore", "");
	m_CACertificate = pt.get("DevIOMqttServer.<xmlattr>.caCertificate", "");
	m_ClientCertificate = pt.get("DevIOMqttServer.<xmlattr>.clientCertificate", "");
	m_ClientPrivateKey = pt.get("DevIOMqttServer.<xmlattr>.clientPrivateKey", "");
	m_ClientPrivateKeyPassword = pt.get("DevIOMqttServer.<xmlattr>.clientPrivateKeyPassword", "");

	std::string cleanSession = pt.get("DevIOMqttServer.<xmlattr>.cleanSession", "false");
	if (cleanSession == "")
		return false;

	if (_stricmp(cleanSession.c_str(), "true") == 0)
		m_cleanSession = true;
	else if (_stricmp(cleanSession.c_str(), "false") == 0)
		m_cleanSession = false;

	std::string ack = pt.get("DevIOMqttServer.<xmlattr>.ack", "false");
	if (ack == "")
		return false;

	if (_stricmp(ack.c_str(), "true") == 0)
		m_ack = true;
	else if (_stricmp(ack.c_str(), "false") == 0)
		m_ack = false;


	std::string minInterval = pt.get("DevIOMqttServer.<xmlattr>.minInterval", "60");
	if (minInterval != "" && boost::regex_match(minInterval, numeric))
		m_minInterval = atoi(minInterval.c_str());
	else
		return false;

	std::string maxInterval = pt.get("DevIOMqttServer.<xmlattr>.maxInterval", "60");
	if (maxInterval != "" && boost::regex_match(maxInterval, numeric))
		m_maxInterval = atoi(maxInterval.c_str());
	else
		return false;

	std::string keepaliveInterval = pt.get("DevIOMqttServer.<xmlattr>.keepaliveInterval", "30");
	if (keepaliveInterval != "" && boost::regex_match(keepaliveInterval, numeric))
		m_keepaliveInterval = atoi(keepaliveInterval.c_str());
	else
		return false;

	std::string connectTimeout = pt.get("DevIOMqttServer.<xmlattr>.connectTimeout", "30");
	if (connectTimeout != "" && boost::regex_match(connectTimeout, numeric))
		m_connectTimeout = atoi(connectTimeout.c_str());
	else
		return false;

	std::string msgSize = pt.get("DevIOMqttServer.<xmlattr>.maxValuesPerMessage", "2000");
	if (msgSize != "" && boost::regex_match(msgSize, numeric))
		m_maxValuesPerMessage = atoi(msgSize.c_str());
	else
		return false;

	try
	{
		for (boost::property_tree::ptree::value_type const& m: pt.get_child("DevIOMqttServer"))
		{
			if (m.first == "LastWill")
			{
				m_lastWillTopic = m.second.get("<xmlattr>.topic", "");
				std::string qos = m.second.get("<xmlattr>.qos", "0");
				if (boost::regex_match(qos, numeric))
					m_lastWillQos = atoi(qos.c_str());
				if (m_lastWillQos < 0 || m_lastWillQos>2)
					m_lastWillQos = 0;
				m_lastWillMessage = m.second.data();

				size_t p;
				if ((p = m_lastWillTopic.find("$ServerName")) != std::string::npos)
				{
					m_lastWillTopic.replace(p, 11, getValue(nullptr, Equipment(), 16, OPCInfo()).get_str());
				}
				if ((p = m_lastWillMessage.find("$ServerName")) != std::string::npos)
				{
					m_lastWillMessage.replace(p, 11, getValue(nullptr, Equipment(), 16, OPCInfo()).get_str());
				}
			}
			else if (m.first == "Model")
			{
				ModelConfig::Ptr config = std::make_shared<ModelConfig>();
				if (!parseModel(*config, m.second))
					continue;
				m_modelConfigList[config->name].push_back(config);
			}
			else if (m.first == "Ignore")
			{
				if (!parseIgnoredData(m.second))
					return false;
			}
			else if (m.first == "SubscribeTopics")
			{
				if (!parseSubscribedTopics(subTopics(), m.second))
					return false;
			}
			else if (m.first == "DevIOMqttServer.Script")
			{
				m_luaConnectScript = m.second.data();
				m_luaState = std::make_unique<sol::state>();
				sol::state& lua = *m_luaState;
				lua.open_libraries(sol::lib::base, sol::lib::table, sol::lib::math, sol::lib::bit32, sol::lib::io, sol::lib::os, sol::lib::string, sol::lib::utf8, sol::lib::package);

				lua["print"] = &MqttServer::luaPrint;
				lua["out"] = &MqttServer::luaPrint;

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
		logFunction(MQTTASYNC_TRACE_ERROR, (char*)exc.what());
		return false;
	}

	return true;
}

bool MqttServer::parseModel(ModelConfig &model, const boost::property_tree::ptree& m, bool one)
{
	try
	{
		std::string name = m.get("<xmlattr>.name", "");
		if (name.empty() || modelNames.find(name) == modelNames.end())
		{
			logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("parseModel : model name <%s> not found or invalid") % name).str());
			return false;
		}
		model.name = name;

		//Publish topic
		std::string publishTopic = m.get("<xmlattr>.publishTopic", "");
		model.setPublishTopic(publishTopic);

		model.filterKey = m.get("<xmlattr>.filterKey", "");
		model.filterValue = m.get("<xmlattr>.filterValue", "");
		if (!model.filterKey.empty())
		{
			std::string f = "(?:^| )" + model.filterKey + (model.filterValue.empty() ? "(?: |$)" : " " + model.filterValue);
			model.reKeyValue = f;
		}

		// ignoreOnError
		model.ignoreOnError = false;
		std::string ignoreOnError = m.get("DevIOMqttServer.<xmlattr>.ignoreOnError", "false");
		if (_stricmp(ignoreOnError.c_str(), "true") == 0)
			model.ignoreOnError = true;

		//Qos 
		boost::regex numeric("[0-2]");
		std::string qos = m.get("<xmlattr>.qos", "1");
		if (qos == "" || !boost::regex_match(qos, numeric))
			return false;
		int iQos = atoi(qos.c_str());
		model.qos = iQos;

		std::string precision = m.get("<xmlattr>.PoD", "");
		if (!precision.empty() && boost::regex_match(precision, boost::regex("[0-9]+")))
			model.precisionOfDoubles = atoi(precision.c_str());

		for (boost::property_tree::ptree::value_type const& e: m)
		{
			if (e.first == "PublishMessage") //Publish Message format
			{
				std::string pubMessageFormat = e.second.data();
				if (pubMessageFormat.empty())
					return false;

				if (!setPubMessageFormat(model, pubMessageFormat))
					return false;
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
			//else if (e.first == "IgnoreRead") //Ignore data from Read
			//{
			//	if (!parseIgnoredRW(model.ignoredSetRead, e.second))
			//		return false;
			//}
			//else if (e.first == "IgnoreWrite") //Ignore data from Write
			//{
			//	if (!parseIgnoredRW(model.ignoredSetWrite, e.second))
			//		return false;
			//}
		}
	}
	catch (std::exception const& exc)
	{
		logFunction(MQTTASYNC_TRACE_ERROR, (char*)exc.what());
		return false;
	}

	return true;
}

bool MqttServer::setPubMessageFormat(ModelConfig& model, const std::string& pubMessageFormat)
{
	return parseMessageTemplate(model.m_messageTemplate, pubMessageFormat);
}

bool MqttServer::parseMessageTemplate(TemplateElement& tmpl, const std::string& model)
{
	json_spirit::mValue jsonMessage;
	try {

		json_spirit::read_string_or_throw(model, jsonMessage);
	}
	catch (const json_spirit::Error_position e)
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("parseMessageTemplate : json format error line: %1%, column: %2%, reason: %3%")
			% e.line_
			% e.column_
			% e.reason_.c_str()).str());
		return false;
	}

	if (jsonMessage.type() != json_spirit::obj_type)
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("parseMessageTemplate : model type error")).str());
		return false;
	}

	return parseMessageTemplate(tmpl, jsonMessage);
}

bool MqttServer::parseIgnoredRW(IgnoredSet& ignored, const boost::property_tree::ptree& e)
{
	try
	{
		std::string ignoredName = e.get("<xmlattr>.name", "");
		if(ignoredName != "")
			ignored.insert(ignoredName);
	}
	catch (std::exception const& exc)
	{
		logFunction(MQTTASYNC_TRACE_ERROR, (char*)exc.what());
		return false;
	}

	return true;

}

bool MqttServer::parseIgnoredData(const boost::property_tree::ptree& e)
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
		logFunction(MQTTASYNC_TRACE_ERROR, (char*)exc.what());
		return false;
	}

	return true;
}

struct DevIOInterface {
	DevIOInterface() = default;
	void writeData(std::string const& equipmentName, sol::table& dataArray, bool update) {
		MqttServer::global().writeData(equipmentName, dataArray, !update);
	}
	void writeBloc(std::string const& equipmentName, std::string const& blocName, sol::table& dataArray, bool writeState, bool update) {
		MqttServer::global().writeData(equipmentName, blocName, dataArray, writeState, !update);
	}
	sol::table enumerateEquipments(sol::this_state s) {
		return MqttServer::global().enumerateEquipments(s);
	}
	sol::table enumerateDataForEquipment(sol::this_state s, std::string const& equipmentName) {
		return MqttServer::global().enumerateDataForEquipment(s, equipmentName);
	}
};

void MqttServer::luaPrint(std::string const& str)
{
	MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("LUA print : %1%") % str).str());
}

bool MqttServer::parseSubscribedTopics(TopicsList& subTopics, const boost::property_tree::ptree& e)
{
	try
	{
		for (auto const& t: e)
		{
			if (t.first == "Topic")
			{
				std::string topicName = t.second.get("<xmlattr>.name", "");
				if (topicName != "")
				{
					size_t p;
					if ((p = topicName.find("$ServerName")) != std::string::npos)
					{
						topicName.replace(p, 11, getValue(nullptr, Equipment(), 16, OPCInfo()).get_str());
					}

					//Qos 
					boost::regex numeric("[0-2]");
					int iQos;
					std::string qos = t.second.get("<xmlattr>.qos", "1");
					if (qos != "" && boost::regex_match(qos, numeric))
						iQos = atoi(qos.c_str());
					else
						return false;

					//Update
					bool bUpdate = false;
					std::string update = t.second.get("<xmlattr>.update", "1");
					if (update == "1" || update == "true")
						bUpdate = true;
					else if (update == "0" || update == "false")
						bUpdate = false;
					else
						return false;

					//Type
					std::string type = t.second.get("<xmlattr>.type", "");
					Topic::Type topicType = Topic::Unknown;
					if (_stricmp(type.c_str(), "Discovery") == 0)
						topicType = Topic::Discovery;
					else if (_stricmp(type.c_str(), "Commands") == 0)
						topicType = Topic::Commands;
					Topic::Ptr newTopic = std::make_shared<Topic>(topicName, topicType, iQos, bUpdate);
					std::string topicTemplate;

					for (auto const& v : t.second)
					{
						if (v.first == "Value")
						{
							std::string name = v.second.get("<xmlattr>.name", "");
							if (name.empty())
								return false;

							auto& iv = newTopic->values[name];
							iv.fromMessage = v.second.get("<xmlattr>.from", "message") == "message";
							iv.path = v.second.get("<xmlattr>.path", "");
						}
						else if (v.first == "Template")
						{
							if (!topicTemplate.empty())
								return false;

							parseMessageTemplate(newTopic->topicTemplate, topicTemplate);
						}
						else if (v.first == "Script")
						{
							newTopic->luaScript = v.second.data();
							sol::state& lua = newTopic->lua;
							lua.open_libraries(sol::lib::base, sol::lib::table, sol::lib::math, sol::lib::bit32, sol::lib::io, sol::lib::os, sol::lib::string, sol::lib::utf8, sol::lib::package);

							lua["print"] = &MqttServer::luaPrint;
							lua["out"] = &MqttServer::luaPrint;
							lua.new_usertype<DevIOInterface>("DevIO",
										"writeData", &DevIOInterface::writeData,
										"writeBloc", &DevIOInterface::writeBloc,
										"enumerateEquipments", &DevIOInterface::enumerateEquipments,
										"enumerateDataForEquipment", &DevIOInterface::enumerateDataForEquipment);
						}
					}

					subTopics.push_back(newTopic);
				}
			}
		}
	}
	catch (std::exception const& exc)
	{
		logFunction(MQTTASYNC_TRACE_ERROR, (char*)exc.what());
		return false;
	}

	return true;
}

const MqttServer::Topic::Ptr MqttServer::getTopic(const std::string& topic)
{
	for (const MqttServer::Topic::Ptr& t : m_subTopics)
	{
		size_t p;
		if (topic == t->name)
			return t;
		if ((p = t->name.find('#')) == std::string::npos)
			continue;

		if (topic.find(t->name.substr(0, p)) == 0)
			return t;
	}

	return Topic::Ptr();
}

DWORD MqttServer::pushAllDatas(LPVOID unused)
{
	bool stopThread = false;
	while (!stopThread)
	{
		AsyncJobList asyncJobList;
		if (m_cb.get() != nullptr && m_cb->connected())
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
		else if (m_stopThreads && !m_cb->connected())
			stopThread = true;

		Sleep(m_pushPeriod);
	}

	return 0;
}

bool MqttServer::scriptOverride()
{
	if (!m_luaConnectScript.empty())
	{
		try {
			sol::state& lua = *m_luaState;
			sol::table inputParameters = lua.create_table(0, m_luaConnectScriptParameters.size());
			for (auto v : m_luaConnectScriptParameters)
				inputParameters[v.first] = v.second;
			inputParameters["hostname"] = m_initStructure.achServerAddress;
			inputParameters["port"] = m_initStructure.iServerIpPort;
			inputParameters["certStore"] = m_certStore;
			inputParameters["caCertificate"] = m_CACertificate;
			inputParameters["clientCertificate"] = m_ClientCertificate;
			inputParameters["clientPrivateKey"] = m_ClientPrivateKey;
			inputParameters["clientPrivateKeyPassword"] = m_ClientPrivateKeyPassword;

			lua["parameters"] = inputParameters;
			auto result = lua.safe_script(m_luaConnectScript, [this](lua_State*, sol::protected_function_result pfr) {
				sol::error err = pfr;

				logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("LUA connect script error : %1%") % err.what()).str());

				return pfr;
			});

			if (result)
			{
				sol::optional<sol::table> params = result;
				if (params)
				{
					sol::table& parameters = *params;
					sol::optional<std::string> endpoint = parameters["endpoint"];
					sol::optional<std::string> user = parameters["user"];
					sol::optional<std::string> password = parameters["password"];
					sol::optional<std::string> certStore = parameters["certStore"];
					sol::optional<std::string> caCertificate = parameters["caCertificate"];
					sol::optional<std::string> clientCertificate = parameters["clientCertificate"];
					sol::optional<std::string> clientPrivateKey = parameters["clientPrivateKey"];
					sol::optional<std::string> clientPrivateKeyPassword = parameters["clientPrivateKeyPassword"];
					sol::optional<std::string> pathCaCertificate = parameters["pathCaCertificate"];
					sol::optional<std::string> pathClientCertificate = parameters["pathClientCertificate"];
					sol::optional<std::string> pathClientPrivateKey = parameters["pathClientPrivateKey"];
					sol::optional<std::string> hostname = parameters["hostname"];
					sol::optional<int> port = parameters["port"];
					sol::optional<std::string> clientId = parameters["clientId"];
					sol::optional<sol::table> headers = parameters["httpHeaders"];

					if (endpoint)
						m_endpoint = *endpoint;
					if (user)
						m_user = *user;
					if (password)
						m_pwd = *password;

					if (certStore)
						m_certStore = *certStore;
					if (caCertificate)
						m_CACertificate = *caCertificate;
					if (clientCertificate)
						m_ClientCertificate = *clientCertificate;
					if (clientPrivateKey)
						m_ClientPrivateKey = *clientPrivateKey;
					if (clientPrivateKeyPassword)
						m_ClientPrivateKeyPassword = *clientPrivateKeyPassword;


					if (pathCaCertificate)
						m_pathCACertFile = *pathCaCertificate;
					if (pathClientCertificate)
						m_pathClientCertFile = *pathClientCertificate;
					if (pathClientPrivateKey)
						m_pathClientPrivateKeyFile = *pathClientPrivateKey;


					if (clientId)
						strncpy(m_initStructure.achServerModule, (*clientId).c_str(), sizeof m_initStructure.achServerModule - 1);
					if (hostname)
						strncpy(m_initStructure.achServerAddress, (*hostname).c_str(), sizeof m_initStructure.achServerAddress - 1);
					if (port)
						m_initStructure.iServerIpPort = *port;
					if (headers)
					{
						sol::table httpHeaders = *headers;
						for (auto v : httpHeaders)
						{

						}
					}
				}
				else
					return false;
			}
			else
				return false;
		}
		catch (sol::error& e)
		{
			return false;
		}
	}

	return true;
}

int MqttServer::initializeMQTTOpcAsync()
{
	if (!scriptOverride())
		return 1;

	std::string::size_type pos;
	while ((pos = m_certStore.find("%PATH_BIN%")) != std::string::npos)
	{
		m_certStore.replace(pos, 10, m_initStructure.achPathBin);
	}
	while ((pos = m_certStore.find("%PATH_BASE%")) != std::string::npos)
	{
		m_certStore.replace(pos, 11, m_initStructure.achPathBase);
	}

	if (m_certStore.empty())
		m_certStore = m_initStructure.achPathBin;

	if (!m_ClientCertificate.empty())
	{
		m_pathClientCertFile = m_certStore;
		m_pathClientCertFile += "\\" + m_ClientCertificate;

		struct stat s;
		int rc = stat(m_pathClientCertFile.c_str(), &s);
		if (rc != 0)
			m_pathClientCertFile += ".pem";
	}

	if (!m_ClientPrivateKey.empty())
	{
		m_pathClientPrivateKeyFile = m_certStore;
		m_pathClientPrivateKeyFile += "\\" + m_ClientPrivateKey;

		struct stat s;
		int rc = stat(m_pathClientPrivateKeyFile.c_str(), &s);
		if (rc != 0)
			m_pathClientPrivateKeyFile += ".pem";
	}

	std::ostringstream oss;
	if (!m_CACertificate.empty())
	{
		m_pathCACertFile = m_certStore;
		m_pathCACertFile += "\\" + m_CACertificate;

		struct stat s;
		int rc = stat(m_pathCACertFile.c_str(), &s);
		if (rc != 0)
			m_pathCACertFile += ".pem";
	}

	if (!m_initStructure.bHisto && !m_pathCACertFile.empty())
		oss << URI_SSL;
	else if (!m_initStructure.bHisto)
		oss << URI_TCP;
	else if (!m_pathCACertFile.empty())
		oss << URI_WSS;
	else
		oss << URI_WS;
	
	oss << m_initStructure.achServerAddress << ":";
	oss << m_initStructure.iServerIpPort;
	
	if (!m_endpoint.empty())
	{
		if (m_endpoint.find('/') != 0)
			oss << "/";
		oss << m_endpoint;
	}
	m_brokerAddress = oss.str();

	m_mqttClient = new mqtt::async_client(m_brokerAddress, m_initStructure.achServerModule);

	
	boost::shared_ptr<DevIO::kit::Thread> thread(new DevIO::kit::Thread);
	thread->start(this, &MqttServer::pushAllDatas);
	m_threadPool.push_back(thread);

	eventManager.startEventProcessing();

	return 0;
}

int MqttServer::initServer(OPCINIT& sInit)
{
	//Sleep(30000);
	pServer = this;
	m_initStructure = sInit;
	// ne plus utiliser sInit à partir de ce point

	m_pathBase = std::string(m_initStructure.achPathBase) + "\\";
	m_pathBin = std::string(m_initStructure.achPathBin) + "\\";
	m_logDirectory = m_pathBin + "..\\log";
	time(&m_logTime);

	m_pathConfigFile = m_pathBase + "DevIOMqttServer.xml";
	struct stat fs;
	if (stat(m_pathConfigFile.c_str(), &fs) != 0)
		m_pathConfigFile = m_pathBin + "DevIOMqttServer.xml";
	if (!parseConfigFile(m_pathConfigFile))
		return OPC_ERR_LOAD;

	if (m_modelConfigList.count("connected") != 0 && !m_modelConfigList["connected"].empty())
		m_connectedModel = m_modelConfigList["connected"].front();

	if (m_modelConfigList.count("connected") != 0 && !m_modelConfigList["closing"].empty())
		m_closingModel = m_modelConfigList["closing"].front();

	MQTTASYNC_TRACE_LEVELS level = MQTTASYNC_TRACE_MAXIMUM;
	switch (m_initStructure.usLogging)
	{
		case 0:
		case 1: level = MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE); break; //only MQTT SERVER traces.
		case 2: level = MQTTASYNC_TRACE_FATAL;    break;
		case 3: level = MQTTASYNC_TRACE_SEVERE;   break;
		case 4: level = MQTTASYNC_TRACE_ERROR;    break;
		case 5: level = MQTTASYNC_TRACE_PROTOCOL; break;
		case 6: level = MQTTASYNC_TRACE_MINIMUM;  break;
		case 7: level = MQTTASYNC_TRACE_MEDIUM;   break;
		case 8: level = MQTTASYNC_TRACE_MAXIMUM;  break;  //all traces entries at all levels.		
		default:
			break;
	}

	m_logLevel = level;

	if (m_initStructure.usLogging == 0 || m_initStructure.usLogging == 1)
		MQTTAsync_setTraceCallback(NULL);
	else
	{
		MQTTAsync_setTraceCallback(&MqttServer::log_function);
		MQTTAsync_setTraceLevel(level);
	}
	
	logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("Config file : %1%") % m_pathConfigFile).str());
	logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("server : %1%") % m_server).str());
	logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("cleanSession : %1%") % (m_cleanSession ? "true" : "false")).str());

	std::stringstream sMinInterval;
	sMinInterval << m_minInterval;
	logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("minInterval : %1%") % sMinInterval.str()).str());

	std::stringstream sMaxInterval;
	sMaxInterval << m_maxInterval;
	logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("maxInterval : %1%") % sMaxInterval.str()).str());

	std::stringstream sKeepAlive;
	sKeepAlive << m_keepaliveInterval;
	logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("keepaliveInterval : %1%") % sKeepAlive.str()).str());

	try
	{
		m_initFuture = std::async(&MqttServer::initializeMQTTOpcAsync, this);
	}
	catch (std::exception const& exc)
	{
		logFunction(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (char*)exc.what());
		return OPC_ERR_LOAD;
	}
	
	return OPC_OK;
}

int MqttServer::connectMQTTOpcAsync()
{
	try
	{
		int err;
		if ((err = m_initFuture.get()) != 0)
			return err;

		m_connOptsPtr = std::make_shared<mqtt::connect_options>();

		if (!m_lastWillMessage.empty() && !m_lastWillTopic.empty())
		{
			mqtt::will_options lwt;
			lwt.set_payload(m_lastWillMessage);
			lwt.set_qos(m_lastWillQos);
			lwt.set_topic(m_lastWillTopic);
			m_connOptsPtr->set_will(lwt);
		}

		// activer ou désactiver clean session
		// définit si le serveur doit mémoriser l'état du client via les reconnexions.
		m_connOptsPtr->set_clean_session(m_cleanSession);

		// Activer ou désactiver les reconnexions automatiques
		m_connOptsPtr->set_automatic_reconnect(m_minInterval, m_maxInterval);

		//Activer ou désactiver l'ack automatique
		m_connOptsPtr->set_automatic_ack(m_ack);

		if (m_keepaliveInterval != 0)
			m_connOptsPtr->set_keep_alive_interval(m_keepaliveInterval);

		if (!m_user.empty())
			m_connOptsPtr->set_user_name(m_user);

		if (!m_pwd.empty())
			m_connOptsPtr->set_password(m_pwd);

		if (!m_pathCACertFile.empty())
		{
			mqtt::ssl_options sslopts;
			sslopts.set_trust_store(m_pathCACertFile);

			if(!m_pathClientCertFile.empty())
				sslopts.set_key_store(m_pathClientCertFile);

			if (!m_pathClientPrivateKeyFile.empty())
				sslopts.set_private_key(m_pathClientPrivateKeyFile);

			if (!m_ClientPrivateKeyPassword.empty())
			{
				char pwd[256];
				if (DevIOKitUnscrambleText64(m_ClientPrivateKeyPassword.c_str(), pwd, 256) == DEVIO_OK)
				{
					std::string privateKeyPassword = pwd;
					sslopts.set_private_key_password(privateKeyPassword);
				}
			}
				
			//sslopts.set_ssl_version(MQTT_SSL_VERSION_TLS_1_2);
			m_connOptsPtr->set_ssl(sslopts);
		}
		//m_connOptsPtr->set_mqtt_version(4);
		m_connOptsPtr->set_connect_timeout(m_connectTimeout);

		m_cb = std::make_shared<MqttCallback>();
		m_mqttClient->set_callback(*m_cb);

		m_mqttClient->connect(*m_connOptsPtr, nullptr, *m_cb);
		return OPC_OK;
	}
	catch (const mqtt::exception& exc)
	{
		logFunction(MQTTASYNC_TRACE_ERROR, (char*)exc.what());
		return OPC_ERR_LOAD;
	}
	catch (ServNT::Error& )
	{
		return OPC_ERR_LOAD;
	}

	return OPC_OK;
}

void MqttServer::onMqttFailure(const mqtt::token& token)
{
	std::string s_error = MqttCallback::mqttCodeToCodeResponse(token.get_return_code());
	logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("MqttCallback :The client connection to the broker(%1%) failed <error-%2%>")
		% brokerAddress()
		% s_error.c_str()).str());

	scriptOverride();
}

int MqttServer::startServer()
{
	return connectMQTTOpcAsync();
}

void MqttServer::subscribe()
{
	TopicsList::iterator it = callSubTopics().begin();
	subscribe((*it)->name, (*it)->qos);
	callSubTopics().erase(it);
}

void MqttServer::subscribe(const std::string& topic, int qos)
{
	try
	{
		m_cbSubListener = std::make_shared<subscribe_listener>();
		mqtt::token_ptr substok = m_mqttClient->subscribe(topic, qos, nullptr, *m_cbSubListener);	
		
		logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("subscribe : topic name %1%")
			% topic).str());
	}
	catch (const mqtt::exception& exc)
	{
		logFunction(MQTTASYNC_TRACE_ERROR, (char*)exc.what());
	}	
}

void MqttServer::arrivedMessage(std::string& data, const std::string& topic, int& msgid, int& qos)
{
	json_spirit::mValue jsonMessage;
	try {

		json_spirit::read_string_or_throw(data, jsonMessage);
	}
	catch (const json_spirit::Error_position e)
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("msgId(%1%) : json format error line: %2%, column: %3%, reason: %4%")
			% msgid
			% e.line_
			% e.column_
			% e.reason_).str());
		sendACK("arrivedMessage: json format error", msgid, qos);
		return;
	}

	if (jsonMessage.is_null())
	{
		logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("msgId(%1%) : json data is_null !!")
			% msgid).str());
		sendACK("arrivedMessage: json data is_null", msgid, qos);
		return;
	}

	if (jsonMessage.type() != json_spirit::obj_type)
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("msgId(%1%) : arrivedMessage type error")
			% msgid).str());
		sendACK("arrivedMessage: type error(!obj_type)", msgid, qos);
		return;
	}

	const Topic::Ptr topicPtr = getTopic(topic);
	if (!topicPtr->luaScript.empty())
	{
		processReceivedMessage(topicPtr->lua, topicPtr->luaScript, topic, jsonMessage.get_obj());

		std::string msg = "Write data for equipment : received data to write with success";
		sendACK(msg, msgid, qos);
	}
	else if (topicPtr != nullptr && topicPtr->type == Topic::Discovery) // Réponse aux demandes d'auto découverte.
	{
		std::string equipmentName;
		std::string replyTopic;
		std::string blocName, dataName;
		bool read = false;
		if (!getRequestParam(jsonMessage.get_obj(), equipmentName, replyTopic, read, blocName, dataName))
		{
			//send ack - KO
			sendACK("discovered data: getRequestParam error", msgid, qos);
			return;
		}
			
		json_spirit::mObject discover_obj;
		if (equipmentName.empty())
		{
			json_spirit::mArray equipmentsArray;
			for (EquipmentMap::iterator equi = m_oldEquipments.begin(); equi != m_oldEquipments.end(); equi++)
			{
				equipmentsArray.push_back(equi->first);
			}

			discover_obj["equipments"] = equipmentsArray;
		}
		else
		{
			json_spirit::mObject dataObject;
			std::string equipmentParameters = "";
			Equipment::Ptr wEquipment;
			EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
			if (equi != m_oldEquipments.end())
			{
				wEquipment = equi->second;
				wEquipment->discoverData(dataObject, read, blocName, dataName);
				equipmentParameters = wEquipment->equipmentParameters();
			}
			else
			{
				MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("discovered data: equipment name (%1%),not found")
					% equipmentName).str());
				//send ack -KO
				sendACK("discovered data: equipment name not found", msgid, qos);
				return;
			}

			discover_obj["data"] = dataObject;
			discover_obj["equipmentName"] = equipmentName;
			discover_obj["equipmentParameters"] = equipmentParameters;
		}

		std::string message = json_spirit::write_string((const json_spirit::mValue &)discover_obj);
		if (message.empty())
			return;

		//send ack -OK
		std::string msg = "discovered data: received discovery request <"+ equipmentName +"> with success";
		sendACK(msg, msgid, qos);
		publish(Message(message, replyTopic, qos));
	}
	else if (topicPtr != nullptr && topicPtr->type == Topic::Commands)// Écriture d'une seule donnée/ bloc de données
	{
		std::string equipmentName, blocName;
		bool write = false;
		json_spirit::mArray dataArray;
		json_spirit::mObject obj = jsonMessage.get_obj();
		decodeReceivedMessage(topicPtr->values, topic, obj, equipmentName, blocName, write, dataArray);

		if (equipmentName.empty())
		{
			logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("msgId(%1%) : equipment name not found")
				% msgid).str());
			//send ack -KO
			sendACK(" Write data: equipment name not found", msgid, qos);
			return;
		}

		Equipment::Ptr wEquipment;
		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
		if (equi != m_oldEquipments.end())
		{
			wEquipment = equi->second;
			wEquipment->writeData(dataArray, blocName, write, topicPtr->noUpdate);
		}

		//send ack -OK
		std::string msg = "Write data for equipment<" + equipmentName + "> : received data to write with success";
		sendACK(msg, msgid, qos);
	}
	else
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("msgId(%1%) : topic type not found for (%2%)")
			% msgid % topic).str());
		//send ack -KO
		sendACK("topic type not found", msgid, qos);
	}

	return;
}

bool MqttServer::getRequestParam(json_spirit::mObject& dataObj, std::string& equipmentName, std::string& replyTopic, bool& read, std::string& blocName, std::string& dataName)
{
	auto it = dataObj.find("equipmentName");
	if (it == dataObj.end() || it->second.type() != json_spirit::str_type)
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("getRequestParam : equipment name not found in request file/not a STR_TYPE")).str());
		return false;
	}
	equipmentName = it->second.get_str();

	it = dataObj.find("responseTopic");
	if (it == dataObj.end() || it->second.type() != json_spirit::str_type)
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("getRequestParam : response topic not found in request file/not a STR_TYPE")).str());
		return false;
	}
	replyTopic = it->second.get_str();

	it = dataObj.find("read");
	if (it != dataObj.end() && it->second.type() == json_spirit::bool_type)
		read = it->second.get_bool();

	it = dataObj.find("blocName");
	if (it != dataObj.end() && it->second.type() == json_spirit::str_type)
		blocName = it->second.get_str();

	it = dataObj.find("dataName");
	if (it != dataObj.end() && it->second.type() == json_spirit::str_type)
		dataName = it->second.get_str();

	return true;
}

static
bool checkTopic(const std::string& topic, const std::string& path)
{
	std::string::size_type p = path.find('/');
	if (p != std::string::npos)
	{
		std::string subpath = path.substr(0, p);
		if (subpath=="+")
		{
			std::string::size_type p2 = topic.find("/");
			if (p2 == std::string::npos)
				return "";
			return checkTopic(topic.substr(p2 + 1), path.substr(p + 1));
		}
		else if (topic.find(subpath + "/") == 0)
			return checkTopic(topic.substr(p + 1), path.substr(p + 1));
	}
	else if (path == "#")
		return true;

	return topic == path;
}

static
std::string getValueFromTopic(const std::string& topic, const std::string& path)
{
	std::string::size_type p = path.find('/');
	if (p != std::string::npos)
	{
		std::string subpath = path.substr(0, p);
		if (subpath == "+")
		{
			std::string::size_type p2 = topic.find("/");
			if (p2 == std::string::npos)
				return "";
			return getValueFromTopic(topic.substr(p2 + 1), path.substr(p + 1));
		}
		else if (subpath == "$")
		{
			std::string::size_type p2 = topic.find("/");
			if (p2 == std::string::npos)
				return "";

			if (checkTopic(topic.substr(p2 + 1), path.substr(p + 1)))
				return topic.substr(0, p2);
		}
		else if (topic.find(subpath + "/") == 0)
			return getValueFromTopic(topic.substr(p + 1), path.substr(p + 1));
	}
	else if (path == "$")
	{
		p = topic.find("/");
		if (p == std::string::npos)
			return topic;
	}

	return "";
}

static
std::string getValueFromObject(json_spirit::mObject& obj, const std::string& path)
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
/*
bool MqttServer::parseTopic(const TemplateElement& tmpl, json_spirit::mValue& msg, TopicValueMap& values)
{
	if (tmpl.field != 0 && msg.type() == tmpl.type)
	{
		auto ii = fieldToDataMap.find(tmpl.field);
		if (ii == fieldToDataMap.end())
			return false;
		values[ii->second].push_back(msg);
	}
	else if (tmpl.type == json_spirit::obj_type)
		return parseTopic(tmpl, msg.get_obj(), values);
	else if (tmpl.type == json_spirit::array_type)
		return parseTopic(tmpl, msg.get_array(), values);
	else if (tmpl.field == 0)
		return msg == tmpl.constantValue;

	return false;
}

bool MqttServer::parseTopic(const TemplateElement& tmpl, json_spirit::mObject& obj, TopicValueMap& values)
{
	for (auto& elem : tmpl.content)
	{
		json_spirit::mObject::iterator ii;
		if (elem.nameField == 0 && (ii=obj.find(elem.name)) != obj.end())
		{

		}
	}

	return true;
}

bool MqttServer::parseTopic(const TemplateElement& tmpl, json_spirit::mArray& arr, TopicValueMap& values)
{
	decltype(tmpl.content)::const_iterator ii = tmpl.content.end();
	for (auto& v : arr)
	{
		if (ii == tmpl.content.end())
			ii = tmpl.content.begin();

		if (!parseTopic(*ii, v, values))
			return false;

		++ii;
	}

	if (ii == tmpl.content.end())
		return true;

	return false;
}
*/
void MqttServer::decodeReceivedMessage(const IncomingValueList& values, const std::string& topic, json_spirit::mObject& dataObj, std::string& equipmentName, std::string& blocName, bool& write, json_spirit::mArray& dataArray)
{
	if (values.empty())
	{
		decodeReceivedMessage(dataObj, equipmentName, blocName, write, dataArray);
		return;
	}

	IncomingValueList::const_iterator ii;
	ii = values.find("equipmentName");
	if (ii != values.end())
		equipmentName = ii->second.fromMessage ? getValueFromObject(dataObj, ii->second.path) : getValueFromTopic(topic, ii->second.path);
	std::string dataName, dataValue;
	ii = values.find("dataName");
	if (ii != values.end())
		dataName = ii->second.fromMessage ? getValueFromObject(dataObj, ii->second.path) : getValueFromTopic(topic, ii->second.path);
	ii = values.find("dataValue");
	if (ii != values.end())
		dataValue = ii->second.fromMessage ? getValueFromObject(dataObj, ii->second.path) : getValueFromTopic(topic, ii->second.path);

	//std::cout << equipmentName << " " << dataName << " " << dataValue;

	json_spirit::mObject obj;
	obj["dataName"] = dataName;
	obj["dataValue"] = dataValue;
	dataArray.push_back(obj);
}

void MqttServer::decodeReceivedMessage(json_spirit::mObject& dataObj, std::string& equipmentName, std::string& blocName, bool& write, json_spirit::mArray& dataArray)
{
	for (auto entry : dataObj)
	{
		if (entry.second.type() == json_spirit::obj_type)
		{
			json_spirit::mObject obj = entry.second.get_obj();
			decodeReceivedMessage(obj, equipmentName, blocName, write, dataArray);
		}
		else if ((entry.second.type() == json_spirit::array_type) && (entry.first == "data"))
		{
			dataArray = entry.second.get_array();
		}
		else if ((entry.second.type() == json_spirit::str_type) && (entry.first == "equipmentName"))
		{
			equipmentName = entry.second.get_str();
		}
		else if ((entry.second.type() == json_spirit::str_type) && (entry.first == "blocName"))
		{
			blocName = entry.second.get_str();
		}
		else if ((entry.second.type() == json_spirit::bool_type) && (entry.first == "write"))
		{
			write = entry.second.get_bool();
		}// sinon array_type, bool_type, int_type, real_type --> continue
	}
}

template<class T>
bool jsonToLua(json_spirit::mValue const& val, sol::state_view& lua, sol::table& table, T index);

bool jsonToLua(json_spirit::mObject const& obj, sol::state_view& lua, sol::table& table)
{
	for (auto v : obj)
	{
		if (!jsonToLua(v.second, lua, table, v.first))
			return false;
	}
	return true;
}

bool jsonToLua(json_spirit::mArray const& arr, sol::state_view& lua, sol::table& table)
{
	int i = 0;
	for (auto v : arr)
	{
		if (!jsonToLua(v, lua, table, ++i))
			return false;
	}
	return true;
}

template<class T>
bool jsonToLua(json_spirit::mValue const& val, sol::state_view& lua, sol::table& table, T index)
{
	switch (val.type())
	{
	case json_spirit::obj_type:
	{
		sol::table tab = lua.create_table(0, (int)val.get_obj().size());
		table[index] = tab;
		jsonToLua(val.get_obj(), lua, tab);
		break;
	}
	case json_spirit::array_type:
	{
		sol::table tab = lua.create_table((int)val.get_array().size());
		table[index] = tab;
		jsonToLua(val.get_array(), lua, tab);
		break;
	}
	case json_spirit::str_type:
		table[index] = val.get_str();
		break;
	case json_spirit::int_type:
		table[index] = val.get_int();
		break;
	case json_spirit::real_type:
		table[index] = val.get_real();
		break;
	case json_spirit::bool_type:
		table[index] = val.get_bool();
		break;
	case json_spirit::null_type:
		return false;
		break;
	}
	return true;
}

void topicToLua(std::string topic, sol::state& lua, sol::table& table)
{
	while (!topic.empty())
	{
		size_t p = topic.find('/');
		if (p == std::string::npos)
		{
			table.add(topic);
			topic = "";
		}
		else
		{
			table.add(topic.substr(0, p));
			topic.erase(0, p + 1);
		}
	}
}

std::string luaToJson(const sol::table& table);
std::string luaToJson(const sol::object& obj)
{
	if (obj.is<sol::table>())
		return luaToJson(obj.as<sol::table>());
	else if (obj.is<std::string>())
		return "\"" + obj.as<std::string>() + "\"";
	else if (obj.is<bool>())
		return obj.as<bool>() ? "true" : "false";
	else
		return obj.as<std::string>();
}
std::string luaToJson(const sol::table& table)
{
	bool sequential = true;
	int i = 0;
	for (auto v : table)
	{
		if (!v.first.is<int>() || v.first.as<int>() != i + 1)
		{
			sequential = false;
			break;
		}
		++i;
	}
	std::string json = sequential ? "[" : "{";
	bool first = true;
	for (auto v : table)
	{
		if (!first)
			json += ",";
		if (!sequential)
			json += "\"" + v.first.as<std::string>() + "\":";
		json += luaToJson(v.second.as<sol::object>());
		first = false;
	}
	json += sequential ? "]" : "}";
	return json;
}

void MqttServer::processReceivedMessage(sol::state& lua, const std::string& script, const std::string& topic, json_spirit::mObject& dataObj)
{
	try {
		sol::table incomingMessage = lua.create_table(0, (int)dataObj.size());
		jsonToLua(dataObj, lua, incomingMessage);
		sol::table incomingTopic = lua.create_table();
		topicToLua(topic, lua, incomingTopic);
		lua["incoming_message"] = incomingMessage;
		lua["incoming_topic"] = incomingTopic;
		auto outgoing = lua.safe_script(script, [this](lua_State*, sol::protected_function_result pfr) {
			sol::error err = pfr;

			logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("LUA script error : %1%") % err.what()).str());

			return pfr;
		});
		std::string outTopic, outJson;
		int outQos = 0;
		if (outgoing.valid() && outgoing.return_count() == 2)
		{
			std::tuple<std::string, sol::table> o = outgoing;

			outTopic = std::get<0>(o);
			outJson = luaToJson(std::get<1>(o));
		}
		else if (outgoing.valid() && outgoing.return_count() == 3)
		{
			std::tuple<std::string, sol::table, int> o = outgoing;

			outTopic = std::get<0>(o);
			outJson = luaToJson(std::get<1>(o));
			outQos = std::get<2>(o);
		}

		if (!outTopic.empty() && !outJson.empty())
		{
			Message msg(outJson, outTopic, outQos);
			publish(msg);
		}
	}
	catch (sol::error& e)
	{

	}
}

void MqttServer::setValue(const std::string& eq, const std::string& n, json_spirit::mValue& v, int& ot, int& t, USHORT& s, FILETIME& ft, BOOL h) 
{
//	m_opcValueMap[eq].push_back(OpcInfo(n, v, ot, t, s, ft, h));
}

void MqttServer::publish(AsyncJobList& asyncJobList)
{
	for (AsyncJob& i1 : asyncJobList)
	{
		for (Message& i2 : i1.messages)
			publish(i2);
	}
}

bool MqttServer::writeData(std::string const& equipmentName, std::string const& blocName, sol::table& table, bool writeState, bool noUpdate)
{
	json_spirit::mArray dataArray;
	for (auto v : table)
	{
		auto t = v.second.get_type();
		if (v.second.is<sol::table>())
		{
			sol::table elem = v.second.as<sol::table>();
			json_spirit::mObject obj;
			obj["dataName"] = elem["dataName"].get<std::string>();
			sol::object val = elem["dataValue"];
			json_spirit::mValue& jval = obj["dataValue"];
			if (val.is<int>())
				jval = val.as<int>();
			else if (val.is<double>())
				jval = val.as<double>();
			else if (val.is<bool>())
				jval = val.as<bool>();
			else if (val.is<std::string>())
				jval = val.as<std::string>();

			dataArray.push_back(obj);
		}
	}

	Equipment::Ptr wEquipment;
	EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
	if (equi != m_oldEquipments.end())
	{
		wEquipment = equi->second;
		wEquipment->writeData(dataArray, blocName, writeState, noUpdate);
	}

	return true;
}

bool MqttServer::writeData(std::string const& equipmentName, sol::table& table, bool noUpdate)
{
	return writeData(equipmentName, "", table, false, noUpdate);
}

sol::table MqttServer::enumerateEquipments(sol::this_state s)
{
	sol::state_view lua(s);

	auto eqpts = lua.create_table();
	for (auto e : m_oldEquipments)
	{
		eqpts.add(e.first);
	}

	return eqpts;
}

sol::table MqttServer::enumerateDataForEquipment(sol::this_state s, std::string const& equipment)
{
	sol::state_view lua(s);
	auto eqpt = lua.create_table();

	json_spirit::mObject dataObject;
	Equipment::Ptr wEquipment;
	std::string equipmentParameters = "";
	EquipmentMap::iterator equi = m_oldEquipments.find(equipment);
	if (equi != m_oldEquipments.end())
	{
		wEquipment = equi->second;
		wEquipment->discoverEquipment(dataObject);
		equipmentParameters = wEquipment->equipmentParameters();
	}
	else
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("discovered data: equipment name (%1%),not found")
			% equipment).str());
	}

	sol::table d = lua.create_table();
	jsonToLua(dataObject, lua, d);
	eqpt["data"] = d;
	eqpt["equipmentName"] = equipment;
	eqpt["equipmentParameters"] = equipmentParameters;

	return eqpt;
}

std::string MqttServer::prepareDate(const ModelConfig* model, const Equipment& eq, OPCInfo& opcInfo)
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

void MqttServer::replace(const ModelConfig* model, std::string& strToReplace, const Equipment& eq, OPCInfo& opcInfo)
{
	// find the fields in the map and replace it with OPC value
	for (auto di : dataToFieldMap)
	{
		std::string::size_type pos;
		if ((pos = strToReplace.find("$" + di.first)) != std::string::npos)
			replaceAll(strToReplace, "$" + di.first, getValue(model, eq, di.second.id, opcInfo).get_str());
	}
}

std::string MqttServer::getServerName()
{
	if (m_serverName.empty())
	{
		std::string serverName;
		ULONG	ulLength = MAX_COMPUTERNAME_LENGTH + 1;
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

std::string MqttServer::getServerVersion()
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

json_spirit::mValue MqttServer::getValue(const ModelConfig* model, const Equipment& eq, int position, OPCInfo& opcInfo)
{
	return getValue(model, eq, position, opcInfo, boost::regex(), std::string(), 0);
}

json_spirit::mValue MqttServer::getValue(const ModelConfig* model, const Equipment& eq, OPCInfo& opcInfo, TemplateElement const& element, bool name)
{
	std::string const& format = name ? element.nameFormat : element.format;
	std::vector<FieldElement> const& elements = name ? element.nameElements : element.fieldElements;

	if (name && elements.empty())
		return format;
	else if (elements.empty())
		return element.constantValue;
	else if (elements.size() == 1 && format == "%1%")
		return getValue(model, eq, elements[0].field, opcInfo, elements[0].pattern, elements[0].format, elements[0].count);
	else
	{
		boost::format fmt(format);
		for (auto& e : elements)
		{
			auto v = getValue(model, eq, e.field, opcInfo, e.pattern, e.format, e.count);
			switch (v.type())
			{
			case json_spirit::int_type:
				fmt % v.get_int();
				break;
			case json_spirit::bool_type:
				fmt % (v.get_bool() ? 1 : 0);
				break;
			case json_spirit::real_type:
				fmt % v.get_real();
				break;
			case json_spirit::str_type:
				fmt % v.get_str();
				break;
			default:
				fmt % "ERROR";
				break;
			}
		}
		return fmt.str();
	}
}

json_spirit::mValue MqttServer::getValue(const ModelConfig* model, const Equipment& eq, int position, OPCInfo& opcInfo, boost::regex const& re, std::string const& format, int count)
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
		case 11: // ObjectTypeName
			{
				auto ti = devioTypes.find(opcInfo.objectType);
				val = ti == devioTypes.end() ? "unknown" : ti->second;
				break;
			}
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
		case 19: // Now
		{
			FILETIME systime;
			::GetSystemTimeAsFileTime(&systime);
			val = filetimeToTimetMs(systime);
			break;
		}
		case 18: // NowISO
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
			val = opcInfo.blocName;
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
		case 30: // Alarm
			val = opcInfo.typeRecord == HISTO_RECORD_TYPE_ALARM;
			break;
		case 28: // Internal
			val = opcInfo.family == 254;
			break;
		case 29: // Family
			val = opcInfo.family;
			break;
		case 27: // AlarmFamily
			val = opcInfo.family == 253;
			break;
		case 31: // ObjectType
			val = opcInfo.objectType;
			break;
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

std::string MqttServer::mValueToString(const json_spirit::mValue& v)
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

unsigned __int64 MqttServer::filetimeToTimetMs(const FILETIME& ft)
{
	ULARGE_INTEGER ull;
	ull.LowPart = ft.dwLowDateTime;
	ull.HighPart = ft.dwHighDateTime;

	return ull.QuadPart / 10000ULL - 11644473600000ULL;
}

void MqttServer::publish(Message& message)
{
	std::string msgData = message.s_message;
	std::string topic = message.topic;

	std::stringstream qos;
	qos << message.qos;

	logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("publish : <msg-%1%><topic-%2%><qos-%3%>")
		% msgData
		% topic
		% qos.str()).str());

	try
	{
		mqtt::message_ptr pubmsg = mqtt::make_message(topic, msgData.data(), msgData.size());
		pubmsg->set_qos(message.qos);
		m_mqttClient->publish(pubmsg);
	}
	catch (const mqtt::exception& exc)
	{
		logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("publish : %1%")
			% (char*)exc.what()).str());
	}
}

int MqttServer::stopServer()
{
	for (auto eq : m_oldEquipments)
	{
		if (eq.first != m_server)
			eq.second->unregisterEquipment();
	}
	m_serverEquipment->unregisterEquipment();


	if (m_closingModel.get() != nullptr)
	{
		Sleep(3 * m_pushPeriod);
		Event::Ptr evnt(new EventWriteVar(m_closingModel, Equipment::Ptr()));
		MqttServer::global().queueDelayedPublish(evnt);
	}

	eventManager.stopEventProcessing();
	m_stopThreads = true;

	for (ThreadPool::iterator ii = m_threadPool.begin(); ii != m_threadPool.end(); ++ii)
		(*ii)->wait();

	if(m_mqttClient->is_connected())
		m_mqttClient->disconnect();

	if (m_logFile != 0)
	{
		fclose(m_logFile);
		m_logFile = 0;
	}

	return 0;
}

int MqttServer::removeVar(OPCINFOVAR& sInfoVar)
{
	std::string equipmentName, dataName, blocName;
	bool ignore = false;
	MqttServer::global().cleanPath(sInfoVar, equipmentName, dataName, blocName, ignore);

	Equipment::Ptr equipment;
	{
		ScopedLock sl(m_registerMutex);

		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName); // remove var - suppression d'équipement
		if (equi != m_oldEquipments.end())
		{
			equipment = equi->second;
			equipment->removeData(dataName, sInfoVar);
			if (equipment->empty())
			{
				equipment->unregisterEquipment();
				equi = m_oldEquipments.erase(equi);
			}
		}
		else
		{
			logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("removeVar : equipmentName not found %1%") % equipmentName).str());
		}
	}

	return 0;
}

int MqttServer::createVar(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
{
	std::string equipmentName, dataName, blocName;
	bool ignore = false;
	MqttServer::global().cleanPath(sInfoVar, equipmentName, dataName, blocName, ignore);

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

		if (equi->first != equipmentName)
		{
			// Mise à jour de l'équipement avec le mnémonique modifié (changement de casse)
			m_oldEquipments.erase(equi);
			auto r = m_oldEquipments.insert(std::make_pair(equipmentName, newEquipment));
			equi = r.first;
		}

		if (!m_serverEquipment && equipmentName == m_server)
			m_serverEquipment = newEquipment;
		}

	ulIndInfoVar = allocIndex(sInfoVar, ulIndInfoVar);
	newEquipment->addData(dataName, sInfoVar, ulIndInfoVar, ignore);

	writeVar(sInfoVar, ulIndInfoVar);

	return 0;
}

void MqttServer::pushData(Data* data, bool noEvents)
{
	m_initStructure.pFctEcrOPC(data, noEvents);
}

int MqttServer::endCreateVars()
{
	eventManager.pushEvent(new EventEndCreateVars);
	return 0;
}

void MqttServer::cleanPath(OPCINFOVAR& sInfoVar, std::string& equipmentName, std::string& dataName, std::string& blocName, bool& ignore)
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

Data::Ptr MqttServer::getData(ULONG index)
{
	Data::Ptr result;
	DataMap::iterator di = m_infovarMap.find(index);
	if (di != m_infovarMap.end())
		result = di->second;
	return result;
}

int MqttServer::writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice)
{
	Data::Ptr data = getData(ulIndice);
	if (data.get() == 0)
		return 1;
	data->writeVar(data, sInfoVar);

	return 0;
}

MqttServer::BlocContext* MqttServer::getBlocContext()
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

int MqttServer::writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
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
		blocContext->mid = messageId();
		blocContext->queue.clear();
	}

	return 0;
}

void MqttServer::registerData(Data::Ptr data)
{
	ScopedLock sl(m_varListMutex);

	m_infovarMap.insert(std::make_pair(data->index(), data));
}

void MqttServer::unregisterData(Data::Ptr data)
{
	ScopedLock sl(m_varListMutex);

	m_infovarMap.erase(data->index());
}

void MqttServer::registerNewEquipments()
{
	return;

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
			}
		}

		bool newThing = false;
		EquipmentMap::iterator ti;
		while ((ti = m_newEquipments.begin()) != m_newEquipments.end())
		{
			ti->second->registerData();
			ti->second->registerEquipment();

			newThing = true;
			m_oldEquipments.insert(*ti);
			m_newEquipments.erase(ti);
		}
	}

//	executeDelayedPublish();
}

ULONG MqttServer::allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
{
	std::string pathName = sInfoVar.aucChemin;
	pathName += ":";
	pathName += sInfoVar.aucNomVar;

	ScopedLock sl(m_varListMutex);

	ULONG index = ulIndInfoVar;
	IndexMap::iterator ii = m_indexMap.find(pathName);
	if (ii == m_indexMap.end())
		ii = m_indexMap.insert(std::make_pair(pathName, ulIndInfoVar)).first;
	if (ii->first != pathName)
	{
		index = ii->second;
		m_indexMap.erase(ii);
		ii = m_indexMap.insert(std::make_pair(pathName, index)).first;
	}
	if (ii->second == 0)
	{
		if (m_infovarMap.empty())
			index = 1;
		else
			index = m_infovarMap.rbegin()->first + 1;
		ii->second = index;
	}
	else
		index = ii->second;

	return index;
}

void MqttServer::queueDelayedPublish(Event::Ptr evnt)
{
	BlocContext* blocContext = getBlocContext();
	if (blocContext == nullptr || !blocContext->started)
	{
		ScopedLock sl(m_delayedWriteMutex);
		m_delayedPublish.push_back(evnt);
	}
	else
	{
		evnt->messageId(blocContext->mid);
		blocContext->queue.push_back(evnt);
	}
}

int MqttServer::asyncPush(AsyncJobList::iterator ii)
{
	OPCInfoListMap& opcInfoVarMap = ii->opcValueList;

	MqttServer::EventQueue& delayedPublish = ii->delayedPublish;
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

				ii->messages.push_back(Message());
				Message& msg = ii->messages.back();

				msg.s_message = json_spirit::write_string(i3.second, 0, eqtModel->precisionOfDoubles);
				msg.topic = i2.first;
				msg.qos = eqtModel->qos;
				//std::cout << i1.first << " " << i2.first << " " << i3.first << " " << json_spirit::write_string(i3.second) << std::endl;
			}
		}
	}

	return ret;
}

bool MqttServer::executeDelayedPublish(AsyncJobList& asyncJobList, bool sync)
{
	bool ret = false;
	{
		ScopedLock sl(m_delayedWriteMutex);
		while (!m_delayedPublish.empty())
		{
			asyncJobList.push_back(MqttServer::AsyncJob());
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
		ii->status = std::async(&MqttServer::asyncPush, this, ii);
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

void MqttServer::sendACK(const std::string& msg, int& msgid, int& qos)
{
	// Envoyer l'acquittement.
	try
	{
		std::string ackMsg = "Acknowledge " + msg;
		m_mqttClient->publish_acknowledge(msgid, qos);

		logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("%1%")
			% ackMsg).str());
	}
	catch (const mqtt::exception& exc)
	{
		logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("publish_acknowledge : %1%")
			% (char*)exc.what()).str());
	}
}

void MqttServer::replaceAll(std::string& str, const std::string& from, const std::string& to)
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

MqttServer::DataToFieldMap::const_iterator MqttServer::parseStringInterpolation(std::string& value, std::string& pattern, std::string& format, int& count, std::string const& field)
{
	if (value.empty() || value[0] != '$')
		return dataToFieldMap.end();

	boost::regex re;
	if (field.empty())
		re = "\\$([a-zA-Z]+)(?:(.)(.*?)\\2(.*?)\\2(g|[1-9][0-9]*)?)?";
	else
		re = "\\$(" + field + ")(?:(.)(.*?)\\2(.*?)\\2(g|[1-9][0-9]*)?)?";
	boost::smatch m;
	if (boost::regex_search(value, m, re))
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

		value = m.suffix();

		return foundItem;
	}

	return dataToFieldMap.end();
}

bool MqttServer::parseMessageTemplate(TemplateElement& messageTemplate, json_spirit::mValue& model)
{
	return parseMessageTemplate(messageTemplate, model, "");
}

static void parseString(TemplateElement& element, std::string& field, bool name)
{
	size_t pos = field.find('$');
	std::string& eltFormat = name ? element.nameFormat : element.format;
	std::vector<FieldElement>& elements = name ? element.nameElements : element.fieldElements;
	eltFormat = "";
	while (!field.empty() && pos != std::string::npos)
	{
		eltFormat += field.substr(0, pos);
		field.erase(0, pos);
		for (auto v : fieldToDataMap)
		{
			if (field.find("$" + v.second) == 0)
			{
				std::string pattern, format;
				int count;

				auto foundItem = MqttServer::parseStringInterpolation(field, pattern, format, count, v.second);
				if (foundItem == dataToFieldMap.end())
					continue;
				FieldElement fe;
				fe.field = foundItem->second.id;
				fe.type = foundItem->second.type;
				if (!name)
					element.key = element.key || foundItem->second.isKey;
				if (!pattern.empty())
				{
					fe.pattern = pattern;
					fe.format = format;
					fe.count = count;
				}
				elements.push_back(fe);
				std::ostringstream oss;
				oss << elements.size();
				eltFormat += "%" + oss.str() + "%";
				break;
			}
		}
		pos = field.find("$");
	}
	eltFormat += field;
}

bool MqttServer::parseMessageTemplate(TemplateElement& element, json_spirit::mValue& model, const std::string& name)
{
	std::string field;
	DataToFieldMap::const_iterator foundItem;

	element.type = model.type();
	element.key = false;
	std::string pattern, format;
	int count;

	if (!name.empty()
		&& name.find('$') != std::string::npos)
	{
		field = name;
		parseString(element, field, true);
	}
	else
		element.nameFormat = name;

	size_t pos;
	if (model.type() == json_spirit::obj_type)
		return parseMessageTemplate(element, model.get_obj());
	else if (model.type() == json_spirit::array_type)
		return parseMessageTemplate(element, model.get_array());
	else if (model.type() == json_spirit::str_type
		&& (field = model.get_str()).find('$') != std::string::npos)
	{
		parseString(element, field, false);
		return true;
	}
	else
	{
		element.constantValue = model;
		return true;
	}

	return false;
}

bool MqttServer::parseMessageTemplate(TemplateElement& element, json_spirit::mObject& model)
{
	for (json_spirit::mObject::iterator ii = model.begin(); ii != model.end(); ++ii)
	{
		element.content.push_back(TemplateElement());
		if (!parseMessageTemplate(element.content.back(), ii->second, ii->first))
			return false;
	}

	return true;
}

bool MqttServer::parseMessageTemplate(TemplateElement& element, json_spirit::mArray& model)
{
	for (json_spirit::mArray::iterator ii = model.begin(); ii != model.end(); ++ii)
	{
		element.content.push_back(TemplateElement());
		if (!parseMessageTemplate(element.content.back(), *ii, ""))
			return false;
	}

	return true;
}

ModelConfig::Ptr MqttServer::selectModel(const std::string &name, const std::string &equipementName, const std::string &parameters) const
{
	std::string filterValue;
	return selectModel(name, equipementName, parameters, filterValue);
}

ModelConfig::Ptr MqttServer::selectModel(const std::string &name, const std::string &equipementName, const std::string &parameters, std::string& filterValue) const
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
		{
			if (match.size() >= 2)
				filterValue = match.str(1);

			return m;
		}
	}

	return ModelConfig::Ptr();
}

std::string ModelConfig::getMessageSubKey(TemplateElement& element, const Equipment& eq, OPCInfo& infos)
{
	if (element.type == json_spirit::array_type)
		return std::string();

	std::string key = (boost::format("%1$016x") % infos.messageId).str();
	if (element.type != json_spirit::obj_type && element.fieldElements.size() != 0 && element.key)
	{
		json_spirit::mValue v = MqttServer::global().getValue(this, eq, infos, element, false);
		key += "/";
		key += MqttServer::mValueToString(v);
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
	std::string topic = topicFromData(eq, infos);
	MessageTriageSubMap& triageMap = messagePool[topic];

	std::string subKey = getMessageSubKey(m_messageTemplate, eq, infos);
	json_spirit::mValue& value = triageMap[subKey];

	return messageTriage(eq, value, m_messageTemplate, infos);
}

bool ModelConfig::messageTriage(const Equipment& eq, json_spirit::mObject& object, TemplateElement& element, OPCInfo& infos)
{
	for (TemplateElement& elem : element.content)
	{
		if (elem.nameElements.empty() && !messageTriage(eq, object[elem.nameFormat], elem, infos))
			return false;
		else if (elem.nameElements.size() != 0)
		{
			json_spirit::mValue v = MqttServer::global().getValue(this, eq, infos, elem, true);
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
/*
bool ModelConfig::canInsert(const Equipment& eq, TemplateElement& element, json_spirit::mValue& value, OPCInfo& infos)
{
	if (value.type() == json_spirit::obj_type)
	{
		json_spirit::mObject& obj = value.get_obj();
		json_spirit::mObject::iterator ii;
		if (element.nameField == 0 && (ii = obj.find(element.name)) == obj.end())
			return true;
		else if (element.nameField == 0 && (element.constantValue.type() != json_spirit::null_type || element.field!=0))
		{

		}
		else if (element.nameField != 0)
		{
			json_spirit::mValue v = MqttServer::global().getValue(this, eq, element.nameField, infos, element.pattern, element.format, element.count);
			std::string elemName = v.type() == json_spirit::str_type ? v.get_str() : json_spirit::write_string(v);
			if (obj.find(element.name) == obj.end())
				return true;
		}

//		return canInsert(equipmentName, element, obj, infos);
	}
	else if (value.type() == json_spirit::array_type)
		return true;

	return false;
}*/

bool ModelConfig::messageTriage(const Equipment& eq, json_spirit::mValue& value, TemplateElement& element, OPCInfo& infos)
{
	if (element.fieldElements.size() != 0 && value.type() == json_spirit::null_type)
		value = MqttServer::global().getValue(this, eq, infos, element, false);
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
	else if (element.fieldElements.empty())
		value = element.constantValue;

	return true;
}

void ModelConfig::setPublishTopic(const std::string &t)
{
	publishTopic = t;
	std::string topic = t;
	bool leadingSlash = false;
	if (!topic.empty() && topic.find('/') == 0)
	{
		topic.erase(0, 1);
		leadingSlash = true;
	}
	publishTopicIsFixed = true;
	while (!topic.empty())
	{
		std::string elem;
		size_t p = topic.find('/');
		if (p == std::string::npos)
			elem.swap(topic);
		else
		{
			elem = topic.substr(0, p);
			topic.erase(0, p + 1);
		}

		MqttServer::DataToFieldMap::const_iterator foundItem;
		std::string pattern, format;
		int count = 0;
		if ((foundItem = MqttServer::parseStringInterpolation(elem, pattern, format, count)) != dataToFieldMap.end())
			m_topicStructure.push_back(TopicElement(foundItem->second, leadingSlash, pattern, format, count));
		else if (!elem.empty())
			m_topicStructure.push_back(TopicElement(elem, leadingSlash));

		publishTopicIsFixed = publishTopicIsFixed && foundItem == dataToFieldMap.end();
	}
}

std::string ModelConfig::topicFromData(const Equipment& eq, OPCInfo& infos)
{
	if (publishTopicIsFixed)
		return publishTopic;

	std::string topic;

	for (TopicElement& tElem : m_topicStructure)
	{
		if ((topic.empty() && tElem.leadingSlash) || !topic.empty())
			topic += "/";

		if (tElem.id == 0 && tElem.type == json_spirit::null_type)
			topic += tElem.constant;
		else
		{
			json_spirit::mValue v = MqttServer::global().getValue(this, eq, tElem.id, infos, tElem.pattern, tElem.format, tElem.count);
			if (v.type() == json_spirit::bool_type && v.get_bool())
			{
				auto ii= fieldToDataMap.find(tElem.id);
				topic += ii != fieldToDataMap.end() ? ii->second : "true";
			}
			else if (v.type() == json_spirit::bool_type && !v.get_bool())
			{
				auto ii = fieldToDataMap.find(tElem.id);
				topic += ii != fieldToDataMap.end() ? ("Not" + ii->second) : "false";
			}
			else if (v.type() == json_spirit::int_type)
			{
				auto ii = fieldToDataMap.find(tElem.id);
				topic += (ii != fieldToDataMap.end() ? (ii->second + "_") : "") + MqttServer::mValueToString(v);
			}
			else
				topic += MqttServer::mValueToString(v);
		}
	}

	return topic;
}

unsigned __int64 OPCInfo::getTimestamp()
{
	if (timestamp == 0)
		timestamp = MqttServer::filetimeToTimetMs(fTime);
	return timestamp;
}

}}
