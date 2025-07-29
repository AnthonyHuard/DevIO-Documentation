/***E0***********************************************************************
*																			*
*	TECHNILOG																*
*																			*
****E1***********************************************************************
*																			*
*	Nom du Module					: XXXX									*
*	Nom du fichier					: X.c									*
*	Numero de version				: 0.00									*
*	Date de derniere modification	: XX/XX/20XX							*
*																			*
****E2***********************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
****E3***********************************************************************
* | Date         | Ver.Rev | Auteur | Origine                             |	*
* |--------------|---------|--------|-------------------------------------|	*
* | XX/XX/20XX   |   0.00  |  CT    | Creation                            |	*
* |              |         |        |                                     |	*
****E4***********************************************************************
*																			*
*	Liste des fonctions du fichier :										*
*																			*
*																			*
*																			*
*																			*
*****E5*********************************************************************/

#pragma warning( disable: 4786 4503 )

#define _WIN32_WINNT 0x0400

/****************************************************************************
	Liste des includes
****************************************************************************/

// includes Windows
#include <windows.h>
#include <stdio.h>
#include <io.h>
#include <time.h>
#include <objbase.h>
#include <sys/timeb.h>
#include <sys/stat.h>

#include <sstream>
#include <fstream>
#include <iostream>
#include <iomanip> 
#include <list>
#include <set>
#include <map>
#include <queue>
#include <algorithm>

#include <jni.h>

#include <boost/format.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <boost/property_tree/ptree.hpp>
#include <boost/shared_ptr.hpp>
#include <boost/shared_array.hpp>

#include "avro/ValidSchema.hh"
#include "avro/Compiler.hh"
#include "avro/Encoder.hh"
#include "avro/Generic.hh"
#include "avro/Specific.hh"

#define _DEVIO_ARCHIVES_DB_
// includes des produits
#include "DevIOCreateThread.h"

extern "C" {
#include "servren.h"	// APIRIC liens fonctions apiric
#include "serv.h"		// APIRIC services
}

#include "DevIO.h"

// include propres au projet
#include "DevioArchivesKafka.h"

#define LOG_ERROR	"ERROR"
#define LOG_WARN	"WARN "
#define LOG_INFO	"INFO "
#define LOG_DEBUG	"DEBUG"

std::string GetTimeText(time_t ulTime)
{
	std::ostringstream oss;
	struct tm* psTime = localtime(&ulTime);

	if (!psTime)
		return "";

	oss << psTime->tm_year + 1900
		<< std::setw(2) << std::setfill('0') << psTime->tm_mon + 1
		<< std::setw(2) << std::setfill('0') << psTime->tm_mday
		<< std::setw(2) << std::setfill('0') << psTime->tm_hour
		<< std::setw(2) << std::setfill('0') << psTime->tm_min
		<< std::setw(2) << std::setfill('0') << psTime->tm_sec;

	return oss.str();
}

bool OpenOrCreateFile(IN const std::string& filePath, OUT std::fstream& file, int mode = std::fstream::in | std::fstream::out | std::fstream::app)
{
	if (filePath.length() == 0)
		return false;

	file.open(filePath.c_str(), mode);

	if (file.good() && file.is_open())
		return true;

	return false;
}

bool ExpandPath(std::string& input)
{
	bool expanded = false;
	std::string::size_type pos;
	while ((pos = input.find("%PATH_BIN%")) != std::string::npos)
	{
		input.replace(pos, 10, g_PathBin);
		expanded = true;
	}
	while ((pos = input.find("%PATH_BASE%")) != std::string::npos)
	{
		input.replace(pos, 11, g_PathDbBin);
		expanded = true;
	}
	return expanded;
}

bool AddLineToLogFile(char* cat, int len)
{
	time_t ulTime = 0;
	time(&ulTime);
	struct tm *psTime = localtime(&ulTime);

	if (len)
	{
		if (!g_logFile.is_open())
			return false;

		g_logFile
			<< std::setw(4) << std::setfill('0') << psTime->tm_year + 1900 << "-"
			<< std::setw(2) << std::setfill('0') << psTime->tm_mon + 1 << "-"
			<< std::setw(2) << std::setfill('0') << psTime->tm_mday << " "
			<< std::setw(2) << std::setfill('0') << psTime->tm_hour << ":"
			<< std::setw(2) << std::setfill('0') << psTime->tm_min << ":"
			<< std::setw(2) << std::setfill('0') << psTime->tm_sec << " "
			<< cat << " "
			<< achLogMsg
			<< "\n";
		g_logFile.flush();
		return true;
	}

	return false;
}

bool ParseMachines(MachineGroup &mg, const boost::property_tree::ptree& pt)
{
	for (boost::property_tree::ptree::value_type const& v: pt)
	{
		if (v.first == "Machine")
		{
			std::string machineName = v.second.get("<xmlattr>.name", "");
			if (machineName == "")
				return false;

			if (!mg.addMachine(machineName))
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: duplicated Machine <%s> for <%s>", machineName.c_str(), mg.name().c_str()));
				return false;
			}

			if (!g_Machines.insert(std::make_pair(machineName, Machine(machineName, mg.name()))).second)
				return false;
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str()));
			return false;
		}
	}

	return true;
}

bool ParseMappings(MachineGroup &mg, const boost::property_tree::ptree& pt)
{
	for (boost::property_tree::ptree::value_type const& v: pt)
	{
		if (v.first == "Mapping")
		{
			std::string mDevIO = v.second.get("<xmlattr>.DevIO", "");
			int mAvro = v.second.get("<xmlattr>.Avro", -1);

			if (mDevIO == "" || mAvro == -1)
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: invalid Mapping format (got <%s>=<%d>)", mDevIO.c_str(), mAvro));
				return false;
			}

			if (!mg.addMapping(mDevIO, mAvro))
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: duplicated Mapping for <%s>", mg.name().c_str()));
				return false;
			}

			if (mDevIO == "timestamp")
				mg.mappingHasTimestamp(true);
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str()));
			return false;
		}
	}

	return true;
}

bool ParsePropertyList(PropertyList& pl, const boost::property_tree::ptree& pt)
{
	for (boost::property_tree::ptree::value_type const& v: pt)
	{
		if (v.first == "Property")
		{
			std::string name = v.second.get("<xmlattr>.name", "");
			std::string value = v.second.get("<xmlattr>.value", "");
			if (name == "" || value == "")
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: invalid Property format (in KafkaProperties or TopicProperties) (got <%s>=<%s>)", name.c_str(), value.c_str()));
				return false;
			}
			pl.push_back(Property(name, value));
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str()));
			return false;
		}
	}
	return true;
}

bool ParseGate(MachineGroup &mg, const boost::property_tree::ptree& pt)
{
	if (!mg.gateName().empty())
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: gate already set for machine group <%s> : ", mg.name().c_str()));
		return false;
	}

	mg.gateName(pt.get("<xmlattr>.DevIO", ""));
	if (mg.gateName() == "")
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: Gate must have a DevIO property in MachineGroup <%s>", mg.name().c_str()));
		return false;
	}

	std::string polarity = pt.get("<xmlattr>.polarity", "true");
	if (polarity != "true" && polarity != "false")
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: invalid polarity format (got <%s>)", polarity.c_str()));
		return false;
	}
	else
		mg.gatePolarity(polarity == "true");

	for (boost::property_tree::ptree::value_type const& v: pt)
	{
		if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str()));
			return false;
		}
	}
	return true;
}

bool ParseMachineGroup(MachineGroup &mg, const boost::property_tree::ptree& pt, bool single = false)
{
	std::string name = pt.get("<xmlattr>.name", "");
	if (name == "")
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: MachineGroup or Machine needs a name"));
		return false;
	}

	mg.name(name + "_group");

	mg.topicName(pt.get("<xmlattr>.topic", ""));
	if (mg.topicName() == "")
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: no topic declared for <%s>", name.c_str()));
		return false;
	}

	mg.avroFormat(pt.get("<xmlattr>.avroFormat", "binary"));
	if (mg.avroFormat() != "binary" && mg.avroFormat() != "json" && mg.avroFormat() != "pretty")
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: invalid Avro format for <%s> (got <%s>)", name.c_str(), mg.avroFormat().c_str()));
		return false;
	}

	std::string useKey = pt.get("<xmlattr>.useKey", "true");
	if (useKey != "true" && useKey != "false")
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: invalid useKey format for <%s> (got <%s>)", name.c_str(), useKey.c_str()));
		return false;
	}
	else
		mg.useKey(useKey == "true");

	std::string avroSchema = pt.get("<xmlattr>.avroSchema", "");
	if (avroSchema != "")
	{
		if (!g_PathAvro.empty())
			avroSchema = g_PathAvro + "\\" + avroSchema;
		std::ifstream ifs(avroSchema);
		if (ifs)
		{
			ifs.seekg(0, std::ios::end);
			avroSchema.reserve((size_t)ifs.tellg());
			ifs.seekg(0, std::ios::beg);

			avroSchema.assign((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());

			mg.avroSchemaText(avroSchema);
		}
		else
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unable to open Avro schema <%s> for MachineGroup <%s>", avroSchema.c_str(), mg.name().c_str()));
			return false;
		}
	}

	for (boost::property_tree::ptree::value_type const& v: pt)
	{
		if (v.first == "AvroSchema")
		{
			mg.avroSchemaText(v.second.data());
		}
		else if (!single && v.first == "Machines")
		{
			if (!ParseMachines(mg, v.second))
				return false;
		}
		else if (v.first == "Mappings")
		{
			if (!ParseMappings(mg, v.second))
				return false;
		}
		else if (v.first == "TopicProperties")
		{
			if (!ParsePropertyList(mg.topicProperties(), v.second))
				return false;
		}
		else if (v.first == "Gate")
		{
			if (!ParseGate(mg, v.second))
				return false;
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str()));
			return false;
		}
	}

	if (mg.avroSchemaText().empty())
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "No schema configured for <%s>", name.c_str()));
		return false;
	}

	if (single)
	{
		if (!mg.addMachine(name))
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unable to register Machine <%s> in MachineGroup <%s>", name.c_str(), mg.name().c_str()));
			return false;
		}

		if (!g_Machines.insert(std::make_pair(name, Machine(name, mg.name()))).second)
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unable to register Machine <%s> (duplicated ?)", name.c_str()));
			return false;
		}
	}

	if (mg.mappingCount() == 0)
	{
		avro::GenericDatum datum(mg.getSchema());
		int nbFields(0);

		if (datum.type() != avro::AVRO_RECORD)
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: invalid Avro schema for <%s>", mg.name().c_str()));
			return false;
		}

		avro::GenericRecord& record = datum.value<avro::GenericRecord>();
		nbFields = record.fieldCount();

		for (int i = 0; i < nbFields; i++) {
			std::string name = record.schema()->nameAt(i);

			if (!mg.addMapping(name, i))
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: duplicated entry in Avro schema for <%s>", mg.name().c_str()));
				return false;
			}
			if (name == "timestamp")
				mg.mappingHasTimestamp(true);
		}
	}

	return true;
}

bool ParseBrokerList(const boost::property_tree::ptree& pt)
{
	for (boost::property_tree::ptree::value_type const& v: pt)
	{
		if (v.first == "Broker")
		{
			std::string broker = v.second.get("<xmlattr>.name", "");
			if (broker == "")
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: Broker needs a name"));
				return false;
			}
			if (!g_KafkaManager.addBroker(broker))
				return false;
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str()));
			return false;
		}
	}
	return true;
}

bool ParseJavaParams(const boost::property_tree::ptree& pt)
{
	for (boost::property_tree::ptree::value_type const& v: pt)
	{
		if (v.first == "Option")
		{
			std::string option = v.second.get("<xmlattr>.value", "");
			if (option == "")
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: Java Option without a value"));
				return false;
			}
			if (!g_KafkaManager.addJavaOption(option))
				return false;
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str()));
			return false;
		}
	}
	return true;
}

bool ParseConfigFile(const std::string &pathXmlFile)
{
	std::ifstream xmlFile(pathXmlFile);
	if (!xmlFile)
		return false;

	boost::property_tree::ptree pt;
	boost::property_tree::read_xml(xmlFile, pt);

	std::string version = pt.get("DevIOArchivesKafka.<xmlattr>.version", "");
	if (version != "2")
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: invalid version (got <%s>, should be <2>) - please upgrade DevIOArchivesKafka.xml according to Model_DevIOArchivesKafka.xml", version.c_str()));
		return false;
	}

	std::string doLog = pt.get("DevIOArchivesKafka.<xmlattr>.doLog", "false");
	if (doLog != "true" && doLog != "false")
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: invalid doLog format (got <%s>)", doLog.c_str()));
		return false;
	}
	else
		g_KafkaManager.doLog(doLog == "true");

	std::string kafkaLog = pt.get("DevIOArchivesKafka.<xmlattr>.kafkaLog", "ERROR");
	g_KafkaManager.kafkaLog(kafkaLog);

	g_PathAvro = pt.get("DevIOArchivesKafka.<xmlattr>.avroPath", "ERROR");
	ExpandPath(g_PathAvro);

	for (boost::property_tree::ptree::value_type const& v: pt.get_child("DevIOArchivesKafka"))
	{
		if (v.first == "MachineGroup")
		{
			MachineGroup mg;
			if (!ParseMachineGroup(mg, v.second))
				return false;

			if (!g_KafkaManager.machineGroups().insert(std::make_pair(mg.name(), mg)).second)
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unable to register MachineGroup <%s> (duplicated ?)", mg.name().c_str()));
				return false;
			}
		}
		else if (v.first == "Machine")
		{
			MachineGroup mg;
			if (!ParseMachineGroup(mg, v.second, true))
				return false;

			if (!g_KafkaManager.machineGroups().insert(std::make_pair(mg.name(), mg)).second)
			{
				std::string name = mg.name();
				size_t p = name.find("_group");
				if (p != std::string::npos)
					name.erase(p);
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unable to register Machine <%s> (duplicated ?)", name.c_str()));
				return false;
			}
		}
		else if (v.first == "Brokers")
		{
			if (!ParseBrokerList(v.second))
				return false;
		}
		else if (v.first == "Java")
		{
			if (!ParseJavaParams(v.second))
				return false;
		}
		else if (v.first == "KafkaProperties")
		{
			if (!ParsePropertyList(g_KafkaManager.globalProperties(), v.second))
				return false;
		}
		else if (v.first == "<xmlcomment>" || v.first == "<xmlattr>")
			;
		else
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to parse config file: unexpected XML node <%s>", v.first.c_str()));
			return false;
		}
	}

	return true;
}

Value::Value(const Value &r)
{
	devioTime = r.devioTime;
	devioValue = r.devioValue;
	devioType = r.devioType;
	if (devioType == DEVIO_DATA_ARRAY || devioType == DEVIO_DATA_STRING)
	{
		arrayMemory.reset(new BYTE[r.devioValue.sBuffer.usLengthMax]);
		devioValue.sBuffer.pvData = arrayMemory.get();
		memcpy(devioValue.sBuffer.pvData, r.devioValue.sBuffer.pvData, r.devioValue.sBuffer.usLengthMax);
	}
}

Value::Value(USHORT usType, const _DEVIO_VALUE& v, const _DEVIO_TIME& t)
{
	devioTime = t;
	devioValue = v;
	devioType = usType;
	if (devioType == DEVIO_DATA_ARRAY || devioType == DEVIO_DATA_STRING)
	{
		arrayMemory.reset(new BYTE[v.sBuffer.usLengthMax]);
		devioValue.sBuffer.pvData = arrayMemory.get();
		memcpy(devioValue.sBuffer.pvData, v.sBuffer.pvData, v.sBuffer.usLengthMax);
	}
}
/*
bool MachineGroup::init(KafkaManager& km, JVMInitializer& jvm, jclass kafkaClass)
{
	std::string errstring;

	JavaPtr<jstring> fileString = jvm.makePtr(jvm.env->NewStringUTF(g_PathLogFile.c_str()));
	JavaPtr<jstring> level = jvm.makePtr(jvm.env->NewStringUTF(g_KafkaManager.kafkaLog().c_str()));
	static jmethodID ctorID = jvm.env->GetMethodID(kafkaClass, "<init>", "(Ljava/lang/String;Ljava/lang/String;)V");
	m_producer = jvm.makePtr(jvm.env->NewObject(kafkaClass, ctorID, fileString.get(), level.get()));
	JavaPtr<jthrowable> ex = jvm.makePtr(jvm.env->ExceptionOccurred());
	if (ex.get())
	{
		jvm.env->ExceptionClear();
		JavaPtr<jclass> exClass = jvm.makePtr(jvm.env->GetObjectClass(ex.get()));
		jmethodID getMessageId = jvm.env->GetMethodID(exClass.get(), "toString", "()Ljava/lang/String;");
		JavaPtr<jstring> message = jvm.makePtr((jstring)jvm.env->CallObjectMethod(ex.get(), getMessageId));
		const char *mstr = jvm.env->GetStringUTFChars(message.get(), NULL);
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to construct producer for machine group <%s> : %s", m_name.c_str(), mstr));
		return false;
	}

	return km.init(jvm, m_producer, m_name);
}

bool MachineGroup::close(KafkaManager& km, JVMInitializer& jvm, jclass kafkaClass)
{
	km.close(jvm, m_producer, m_name);
	m_producer.reset();

	return true;
}
*/

bool KafkaManager::init(JVMInitializer& jvm, JavaPtr<jobject> &producer, const std::string& mName) // A appeler dans le thread JVM
{
	std::string brokers, errstring;

	JavaPtr<jstring> nullString = jvm.makePtr(jvm.env->NewStringUTF(""));
	JavaPtr<jobjectArray> props = jvm.makePtr(jvm.env->NewObjectArray(m_globalProps.size(), jvm.env->FindClass("java/lang/String"), nullString.get()));

	for (const BrokerList::value_type& b: m_brokerList)
	{
		brokers = brokers + "," + b;
	}
	if (brokers.length() > 0)
		brokers.erase(0, 1);

	jint idx = 0;
	for (PropertyList::value_type& v: m_globalProps)
	{
		JavaPtr<jstring> optionString = jvm.makePtr(jvm.env->NewStringUTF((v.name + "=" + v.value).c_str()));
		jvm.env->SetObjectArrayElement(props.get(), idx++, optionString.get());
	}

	JavaPtr<jstring> brokersString = jvm.makePtr(jvm.env->NewStringUTF(brokers.c_str()));
	static jmethodID initID = jvm.env->GetMethodID(m_kafkaClass, "init", "(Ljava/lang/String;[Ljava/lang/String;)I");
	int result = jvm.env->CallIntMethod(producer.get(), initID, brokersString.get(), props.get());
	JavaPtr<jthrowable> ex = jvm.makePtr(jvm.env->ExceptionOccurred());
	if (ex.get())
	{
		jvm.env->ExceptionClear();
		JavaPtr<jclass> exClass = jvm.makePtr(jvm.env->GetObjectClass(ex.get()));
		jmethodID getMessageId = jvm.env->GetMethodID(exClass.get(), "toString", "()Ljava/lang/String;");
		JavaPtr<jstring> message = jvm.makePtr((jstring)jvm.env->CallObjectMethod(ex.get(), getMessageId));
		const char *mstr = jvm.env->GetStringUTFChars(message.get(), NULL);
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to initialize producer for machine group <%s> : %s", mName.c_str(), mstr));
		return false;
	}

	return result == 0;
}


bool KafkaManager::close(JVMInitializer& jvm, JavaPtr<jobject> &producer) // A appeler dans le thread JVM
{
	static jmethodID closeID = jvm.env->GetMethodID(m_kafkaClass, "close", "()V");
	jvm.env->CallVoidMethod(producer.get(), closeID);

	return true;
}


bool KafkaManager::init(JVMInitializer& jvm) // A appeler dans le thread JVM
{
	std::string errstring;

	JavaPtr<jstring> fileString = jvm.makePtr(jvm.env->NewStringUTF(g_PathLogFile.c_str()));
	JavaPtr<jstring> level = jvm.makePtr(jvm.env->NewStringUTF(g_KafkaManager.kafkaLog().c_str()));
	static jmethodID ctorID = jvm.env->GetMethodID(m_kafkaClass, "<init>", "(Ljava/lang/String;Ljava/lang/String;)V");
	m_producer = jvm.makePtr(jvm.env->NewObject(m_kafkaClass, ctorID, fileString.get(), level.get()));
	JavaPtr<jthrowable> ex = jvm.makePtr(jvm.env->ExceptionOccurred());
	if (ex.get())
	{
		jvm.env->ExceptionClear();
		JavaPtr<jclass> exClass = jvm.makePtr(jvm.env->GetObjectClass(ex.get()));
		jmethodID getMessageId = jvm.env->GetMethodID(exClass.get(), "toString", "()Ljava/lang/String;");
		JavaPtr<jstring> message = jvm.makePtr((jstring)jvm.env->CallObjectMethod(ex.get(), getMessageId));
		const char *mstr = jvm.env->GetStringUTFChars(message.get(), NULL);
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to construct producer : %s", mstr));
		return false;
	}

	for (MachineGroups::value_type &v: m_machineGroups)
	{
		bool i = init(jvm, m_producer, v.second.name());
//		bool i = v.second.init(*this, jvm, m_kafkaClass);
		if (!i)
			return false;
	}

	return true;
}


bool KafkaManager::close(JVMInitializer& jvm) // A appeler dans le thread JVM
{

	close(jvm, m_producer);
	m_producer.reset();

	return true;
}

void KafkaManager::send(JVMInitializer& jvm, const std::string& mName, const std::string& topic, const std::vector<uint8_t> &bytes)
{
	JavaPtr<jbyteArray> data = jvm.makePtr(jvm.env->NewByteArray(bytes.size()));
	jvm.env->SetByteArrayRegion(data.get(), 0, bytes.size(), (jbyte *)bytes.data());
	JavaPtr<jstring> topicString = jvm.makePtr(jvm.env->NewStringUTF(topic.c_str()));

	static jmethodID send1ID = jvm.env->GetMethodID(m_kafkaClass, "send", "(Ljava/lang/String;[B)I");
	jvm.env->CallVoidMethod(m_producer.get(), send1ID, topicString.get(), data.get());
	JavaPtr<jthrowable> ex = jvm.makePtr(jvm.env->ExceptionOccurred());
	if (ex.get())
	{
		jvm.env->ExceptionClear();
		JavaPtr<jclass> exClass = jvm.makePtr(jvm.env->GetObjectClass(ex.get()));
		jmethodID getMessageId = jvm.env->GetMethodID(exClass.get(), "toString", "()Ljava/lang/String;");
		JavaPtr<jstring> message = jvm.makePtr((jstring)jvm.env->CallObjectMethod(ex.get(), getMessageId));
		const char *mstr = jvm.env->GetStringUTFChars(message.get(), NULL);
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to send message for machine %s : %s", mName.c_str(), mstr));
	}
}

void KafkaManager::send(JVMInitializer& jvm, const std::string& mName, const std::string& topic, const std::string& key, const std::vector<uint8_t> &bytes)
{
	JavaPtr<jbyteArray> data = jvm.makePtr(jvm.env->NewByteArray(bytes.size()));
	jvm.env->SetByteArrayRegion(data.get(), 0, bytes.size(), (jbyte *)bytes.data());
	JavaPtr<jstring> topicString = jvm.makePtr(jvm.env->NewStringUTF(topic.c_str()));
	JavaPtr<jstring> keyString = jvm.makePtr(jvm.env->NewStringUTF(key.c_str()));

	static jmethodID send2ID = jvm.env->GetMethodID(m_kafkaClass, "send", "(Ljava/lang/String;Ljava/lang/String;[B)I");
	jvm.env->CallVoidMethod(m_producer.get(), send2ID, topicString.get(), keyString.get(), data.get());
	JavaPtr<jthrowable> ex = jvm.makePtr(jvm.env->ExceptionOccurred());
	if (ex.get())
	{
		jvm.env->ExceptionClear();
		JavaPtr<jclass> exClass = jvm.makePtr(jvm.env->GetObjectClass(ex.get()));
		jmethodID getMessageId = jvm.env->GetMethodID(exClass.get(), "getMessage", "()Ljava/lang/String;");
		JavaPtr<jstring> message = jvm.makePtr((jstring)jvm.env->CallObjectMethod(ex.get(), getMessageId));
		const char *mstr = jvm.env->GetStringUTFChars(message.get(), NULL);
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to send message for machine %s : %s", mName.c_str(), mstr));
}
}


void Machine::setValue(const std::string& n, const Value& v)
{
	try {
		KafkaManager::MachineGroups::iterator gi = g_KafkaManager.machineGroups().find(m_group);
		if (gi == g_KafkaManager.machineGroups().end())
			return;

		if (gi->second.gateName() == n)
		{
			if (m_sendEnabled && v.devioType == DEVIO_DATA_BOOL && (gi->second.gatePolarity() ? v.devioValue.b == 0 : v.devioValue.b != 0))
			{
				m_sendEnabled = false;
				m_oneToSend = true; // On doit transmettre le front descendant
			}
			else if (!m_sendEnabled && v.devioType == DEVIO_DATA_BOOL && (gi->second.gatePolarity() ? v.devioValue.b != 0 : v.devioValue.b == 0))
				m_sendEnabled = true;
		}

		bool send = false;
		bool already = false;
		if (!(already = !m_newValues.insert(n).second))
		{
			m_values[n] = v;
			if (m_newValues.size() == gi->second.mappingCount())
				send = true;
		}
		else
			send = already;

		if (send && (m_oneToSend || m_sendEnabled))
		{
			try {
				KafkaManager::EventType ev;
				ev.first = m_name;
				ev.second = gi->second.encode(*this);

				g_KafkaManager.sendEvent(ev);

				if (m_oneToSend && (gi->second.gatePolarity() ? m_values[gi->second.gateName()].devioValue.b == 0 : m_values[gi->second.gateName()].devioValue.b != 0))
					m_oneToSend = false;

				m_newValues.clear();
				if (already)
				{
					m_values[n] = v;
					m_newValues.insert(n);
				}
			}
			catch (avro::Exception& e)
			{
				AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Error encoding value <%s><%s> : %s", m_name.c_str(), n.c_str(), e.what()));
			}
		}
	}
	catch (...)
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "<%s><%s> : unexpected exception", m_name.c_str(), n.c_str()));
	}
}


#define FOR_EACH_INTEGER_DEVIO_TYPE( doMacro ) \
	doMacro( DEVIO_DATA_BYTE,	by,	BYTE ) \
	doMacro( DEVIO_DATA_UCHAR,	uc,	UCHAR ) \
	doMacro( DEVIO_DATA_CHAR,	c,	CHAR ) \
	doMacro( DEVIO_DATA_USHORT,	us,	USHORT ) \
	doMacro( DEVIO_DATA_SHORT,	s,	SHORT ) \
	doMacro( DEVIO_DATA_UINT,	ui,	UINT ) \
	doMacro( DEVIO_DATA_INT,	i,	INT ) \
	doMacro( DEVIO_DATA_ULONG,	ul,	ULONG ) \
	doMacro( DEVIO_DATA_LONG,	l,	LONG )

#define FOR_EACH_REAL_DEVIO_TYPE( doMacro ) \
	doMacro( DEVIO_DATA_FLOAT,	f,	FLOAT ) \
	doMacro( DEVIO_DATA_DOUBLE,	d,	DOUBLE )

#define FOR_EACH_NUMERIC_DEVIO_TYPE( doMacro ) \
	FOR_EACH_INTEGER_DEVIO_TYPE( doMacro ) \
	FOR_EACH_REAL_DEVIO_TYPE( doMacro )

#define FOR_EACH_SCALAR_DEVIO_TYPE( doMacro ) \
	doMacro( DEVIO_DATA_BOOL,	b,	BOOL ) \
	FOR_EACH_NUMERIC_DEVIO_TYPE( doMacro )

typedef std::pair<USHORT, _DEVIO_VALUE> AutoValue;

template <class Numeric>
USHORT assignNumericFromValue(const AutoValue & lhs, Numeric & rhs)
{
#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = static_cast<Numeric>(lhs.second.unionField); return DEVIO_OK;

	switch (lhs.first)
	{
	case DEVIO_DATA_BOOL: rhs = static_cast<Numeric>(lhs.second.b ? 1 : 0); return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_FROM_DEVIO_VALUE)
	}

#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

template <>
USHORT assignNumericFromValue(const AutoValue & lhs, bool & rhs)
{
#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = (lhs.second.unionField == 0 ? false : true); return DEVIO_OK;

	switch (lhs.first)
	{
	case DEVIO_DATA_BOOL: rhs = lhs.second.b ? true : false; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_FROM_DEVIO_VALUE)
	}

#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

USHORT operator>>(const AutoValue & lhs, std::vector<AutoValue> & rhs)
{
	rhs.clear();

	size_t s = DevIoGetSizeType(lhs.second.sBuffer.usObjectType);
	for (size_t i = 0; i < lhs.second.sBuffer.usLength / s; ++i)
	{
		_DEVIO_VALUE dv;
		memset(&dv, 0, sizeof dv);
		memcpy(&dv, reinterpret_cast<char *>(lhs.second.sBuffer.pvData) + (i * s), s);

		AutoValue v(lhs.second.sBuffer.usObjectType, dv);
		rhs.push_back(v);
	}

	return DEVIO_OK;
}

USHORT operator>>(const AutoValue & lhs, bool & rhs)
{
#define ASSIGN_FROM_DEVIO_VALUE( typeChoice, unionField, Type ) \
		case typeChoice: rhs = lhs.second.unionField ? true : false; return DEVIO_OK;

	switch (lhs.first)
	{
	case DEVIO_DATA_BOOL: rhs = lhs.second.b ? true : false; return DEVIO_OK;

		FOR_EACH_NUMERIC_DEVIO_TYPE(ASSIGN_FROM_DEVIO_VALUE)
	}

#undef ASSIGN_FROM_DEVIO_VALUE

	return DEVIO_BAD_CONFIG;
}

USHORT operator>>(const AutoValue & lhs, char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const AutoValue & lhs, signed char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const AutoValue & lhs, unsigned char & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const AutoValue & lhs, short & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const AutoValue & lhs, unsigned short & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const AutoValue & lhs, int & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const AutoValue & lhs, unsigned int & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const AutoValue & lhs, long & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const AutoValue & lhs, unsigned long & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const AutoValue & lhs, float & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

USHORT operator>>(const AutoValue & lhs, double & rhs)
{
	return assignNumericFromValue(lhs, rhs);
}

template <class Numeric>
USHORT assignNumericVectorFromValue(const AutoValue & lhs, std::vector<Numeric>& rhs)
{
	if (lhs.first != DEVIO_DATA_ARRAY && rhs.size() != 1)
		return DEVIO_BAD_CONFIG;

	if (lhs.first != DEVIO_DATA_ARRAY)
	{
		Numeric element;
		USHORT ret = assignNumericFromValue(lhs, element);
		rhs.push_back(element);
		return ret;
	}

	if (lhs.second.sBuffer.pvData == 0 && lhs.second.sBuffer.usLength != 0)
		return DEVIO_BAD_CONFIG;

	std::vector<AutoValue> data;
	USHORT status = lhs >> data;
	if (status != DEVIO_OK)
		return status;

	for (size_t i = 0; i < data.size(); ++i)
	{
		Numeric element;
		status = data[i] >> element;
		if (status != DEVIO_OK)
			return status;

		rhs.push_back(element);
	}

	return DEVIO_OK;
}


boost::shared_ptr<avro::OutputStream> MachineGroup::encode(Machine& m)
{
	boost::shared_ptr<avro::OutputStream> out;
	avro::GenericDatum datum(m_schema);
	if (datum.type() != avro::AVRO_RECORD)
		return out; // Incorrect schema !!!
	avro::GenericRecord& record = datum.value<avro::GenericRecord>();
	out = avro::memoryOutputStream();
	avro::EncoderPtr e;
	if (m_avroFormat == "json")
		e = avro::jsonEncoder(m_schema);
	else if (m_avroFormat == "pretty")
		e = avro::jsonPrettyEncoder(m_schema);
	else
		e = avro::binaryEncoder();
	e->init(*out);
	for (Mappings::value_type& v: m_mappings)
	{
		boost::shared_ptr<avro::GenericDatum> gd;
		if (v.first == "timestamp")
		{
			struct timeb sFTime;

			ftime(&sFTime);
			uint64_t timestamp = sFTime.time * 1000 + sFTime.millitm;

			gd.reset(new avro::GenericDatum((int64_t)timestamp));
		}
		else
		{
			Value& value = m.getValue(v.first);
			if (value.devioType & DEVIO_DATA_TYPE_2_DOUBLE)
				gd.reset(new avro::GenericDatum(value.devioValue.d));
			else
			{
				switch (value.devioType)
				{
				case DEVIO_DATA_BOOL:
					gd.reset(new avro::GenericDatum(value.devioValue.b == 0 ? false : true));
					break;
				case DEVIO_DATA_BYTE:
					gd.reset(new avro::GenericDatum(value.devioValue.by));
					break;
				case DEVIO_DATA_UCHAR:
					gd.reset(new avro::GenericDatum(value.devioValue.uc));
					break;
				case DEVIO_DATA_CHAR:
					gd.reset(new avro::GenericDatum(value.devioValue.c));
					break;
				case DEVIO_DATA_USHORT:
					gd.reset(new avro::GenericDatum(value.devioValue.us));
					break;
				case DEVIO_DATA_SHORT:
					gd.reset(new avro::GenericDatum(value.devioValue.s));
					break;
				case DEVIO_DATA_UINT:
					gd.reset(new avro::GenericDatum((int32_t)value.devioValue.ui));
					break;
				case DEVIO_DATA_INT:
					gd.reset(new avro::GenericDatum(value.devioValue.i));
					break;
				case DEVIO_DATA_ULONG:
					gd.reset(new avro::GenericDatum((int32_t)value.devioValue.ul));
					break;
				case DEVIO_DATA_LONG:
					gd.reset(new avro::GenericDatum(value.devioValue.l));
					break;
				case DEVIO_DATA_FLOAT:
					gd.reset(new avro::GenericDatum(value.devioValue.f));
					break;
				case DEVIO_DATA_DOUBLE:
					gd.reset(new avro::GenericDatum(value.devioValue.d));
					break;
				case DEVIO_DATA_STRING:
				{
					std::string data;
					if (value.devioValue.sBuffer.usObjectType == DEVIO_DATA_USHORT)
					{
						if (value.devioValue.sBuffer.pvData != 0 && value.devioValue.sBuffer.usLength != 0)
						{
							std::auto_ptr<char> in_buffer(new char[value.devioValue.sBuffer.usLengthMax + 2]);
							memset(in_buffer.get(), 0, value.devioValue.sBuffer.usLengthMax + 2);
							memcpy(in_buffer.get(), value.devioValue.sBuffer.pvData, value.devioValue.sBuffer.usLength);
							std::auto_ptr<char> out_buffer(new char[value.devioValue.sBuffer.usLengthMax]);
							size_t lg = wcstombs(out_buffer.get(), reinterpret_cast<const wchar_t *>(in_buffer.get()), value.devioValue.sBuffer.usLengthMax);
							if (lg != (size_t)-1)
								data.assign(out_buffer.get(), lg);
							else
								break;
						}
					}
					if (value.devioValue.sBuffer.usObjectType == DEVIO_DATA_BYTE || value.devioValue.sBuffer.usObjectType == DEVIO_DATA_UCHAR || value.devioValue.sBuffer.usObjectType == DEVIO_DATA_CHAR)
					{
						data.assign(reinterpret_cast<const char * const>(value.devioValue.sBuffer.pvData), value.devioValue.sBuffer.usLength);
					}
					gd.reset(new avro::GenericDatum(data));
					break;
				}

				case DEVIO_DATA_ARRAY:
				{
					avro::GenericArray& array = record.fieldAt(v.second).value<avro::GenericArray>();
					avro::GenericArray::Value& values = array.value();
					switch (value.devioValue.sBuffer.usObjectType)
					{
					case DEVIO_DATA_BOOL:
					{
						std::vector<bool> data;
						assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, value.devioValue), data);
						for (bool v: data)
						{
							values.push_back(v);
						}
						break;
					}
					case DEVIO_DATA_BYTE:
					case DEVIO_DATA_UCHAR:
					case DEVIO_DATA_CHAR:
					{
						std::vector<BYTE> data;
						assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, value.devioValue), data);
						for (BYTE v: data)
						{
							values.push_back(v);
						}
						break;
					}
					case DEVIO_DATA_USHORT:
					case DEVIO_DATA_SHORT:
					case DEVIO_DATA_UINT:
					case DEVIO_DATA_INT:
					case DEVIO_DATA_ULONG:
					case DEVIO_DATA_LONG:
					{
						std::vector<int32_t> data;
						assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, value.devioValue), data);
						for (int32_t v: data)
						{
							values.push_back(v);
						}
						break;
					}
					case DEVIO_DATA_FLOAT:
					{
						std::vector<float> data;
						assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, value.devioValue), data);
						for (float v: data)
						{
							values.push_back(v);
						}
						break;
					}
					case DEVIO_DATA_DOUBLE:
					{
						std::vector<double> data;
						assignNumericVectorFromValue(AutoValue(DEVIO_DATA_ARRAY, value.devioValue), data);
						for (double v: data)
						{
							values.push_back(v);
						}
						break;
					}
					}
					break;
				}
				default:
					break;
				}
			}
		}

		if (gd.get() == 0)
			continue;
		record.setFieldAt(v.second, *gd);
	}
	avro::encode(*e, datum);
	e->flush();

	return out;
}

USHORT KafkaManager::startPollThread()
{
	if (m_running)
		return DEVIO_ALREADY;

	m_initCode = DEVIO_OK;
	m_eventInit = CreateEvent(0, TRUE, FALSE, 0);

	m_threadHnd = DevIOCreateThread(0, 0, (LPTHREAD_START_ROUTINE)&KafkaManager::pollThread, this, 0, &m_threadId);
	m_running = true;

	WaitForSingleObject(m_eventInit, INFINITE);
	if (m_initCode != DEVIO_OK)
		WaitForSingleObject(m_threadHnd, INFINITE);

	CloseHandle(m_eventInit);

	return m_initCode;
}

void KafkaManager::stopPollThread()
{
	if (!m_running || m_stopping)
		return;

	m_stopping = true;
	WaitForSingleObject(m_threadHnd, INFINITE);

	m_running = false;
	m_stopping = false;
}

DWORD WINAPI KafkaManager::pollThread(PVOID p)
{
	return static_cast<KafkaManager*>(p)->pollThread();
}

void MachineGroup::send(KafkaManager& km, JVMInitializer& jvm, const std::string& n, boost::shared_ptr<avro::OutputStream>& os)
{
	try {
		std::auto_ptr<avro::InputStream> is = avro::memoryInputStream(*os);
		std::auto_ptr<avro::StreamReader> rdr(new avro::StreamReader(*is));
		std::vector<uint8_t> bytes;
		bytes.reserve((size_t)os->byteCount());
		while (rdr->hasMore())
			bytes.push_back(rdr->read());

		if (g_KafkaManager.doLog())
			AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Sending message to <%s>", m_topicName.c_str()));

		if (!useKey())
		{
			km.send(jvm, n, m_topicName, bytes);
		}
		else
		{
			km.send(jvm, n, m_topicName, n, bytes);
		}
	}
	catch (...)
	{

	}
}

JVMInitializer::JVMInitializer(KafkaManager::OptionList &o)
	: cnt(0)
	, jvm(0)
	, env(0)
{
	bool hasXrs = false;
	for (KafkaManager::OptionList::value_type const& v: o)
	{
		if (v == "-Xrs")
			hasXrs = true;
	}

	std::vector<JavaVMOption> options(o.size() + (hasXrs ? 0 : 1));
	unsigned int i = 0;
	KafkaManager::OptionList::iterator ii = o.begin();
	for (; i < o.size(); ++i, ++ii)
	{
		AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Option %d : <%s>", i, ii->c_str()));

		bool expanded = ExpandPath(*ii);
		if (expanded)
			AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Option %d : ==> <%s>", i, ii->c_str()));
		options[i].optionString = const_cast<char*>(ii->c_str());
	}
	if (!hasXrs)
	{
		options[i].optionString = "-Xrs";
		AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Option %d : <-Xrs>", i));
		++i;
	}

	JavaVMInitArgs vmArgs;
	vmArgs.version = JNI_VERSION_1_8;
	vmArgs.nOptions = options.size();
	vmArgs.options = options.data();
	vmArgs.ignoreUnrecognized = false;

	m_rc = JNI_CreateJavaVM(&jvm, (void**)&env, &vmArgs);
}

JVMInitializer::~JVMInitializer()
{
	if (jvm)
		jvm->DestroyJavaVM();
}

template< class T>
JavaPtr<T> JVMInitializer::makePtr(T o) {
	// std::cout << "makePtr #" << cnt << std::endl;
	return JavaPtr<T>(o, env, cnt++);
}


DWORD KafkaManager::pollThread()
{
	JVMInitializer jvm(m_javaOptions);
	if (jvm.m_rc != JNI_OK)
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to initialize JVM : %d", jvm.m_rc));
		m_initCode = DEVIO_SYSTEM_ERROR;
		SetEvent(m_eventInit);
		g_KafkaManager.close(jvm);
		return 1;
	}


	m_kafkaClass = jvm.env->FindClass("DevIOKafkaClient");

	if (m_kafkaClass == nullptr)
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to find Java class DevIOKafkaClient in current classpath"));
		m_initCode = DEVIO_NOT_FOUND;
		SetEvent(m_eventInit);
		g_KafkaManager.close(jvm);
		return -1;
	}

	if (!g_KafkaManager.init(jvm))
	{
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Failed to initialize producer objects"));
		m_initCode = DEVIO_NO_OK;
		SetEvent(m_eventInit);
		g_KafkaManager.close(jvm);
		return -1;
	}

	m_initCode = DEVIO_OK;
	SetEvent(m_eventInit);
	while (!m_stopping)
	{
		DWORD ret = WaitForSingleObject(m_eventSemaphore, 1000);
		if (ret == WAIT_OBJECT_0)
		{
			EventType ev;
			{
				KafkaScopedLock sl(m_eventMutex);

				ev = m_eventQueue.front();
				m_eventQueue.pop();
			}

			Machines::iterator mi = g_Machines.find(ev.first);
			if (mi != g_Machines.end())
			{
				MachineGroups::iterator gi = m_machineGroups.find(mi->second.group());
				if (gi != m_machineGroups.end())
				{
					gi->second.send(g_KafkaManager, jvm, ev.first, ev.second);
				}
			}
		}
	}

	g_KafkaManager.close(jvm);

	return 0;
}

void KafkaManager::sendEvent(const EventType& e)
{
	KafkaScopedLock sl(m_eventMutex);
	m_eventQueue.push(e);
	ReleaseSemaphore(m_eventSemaphore, 1, 0);
}

extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBOpen(PSZ pszDevIOPathFileBin, PSZ pszDevIOPathFileDvo, PSZ pcArguments)
{
	//Sleep(30000);

	USHORT		usError = DEVIO_OK;
	time_t	lTime = 0;
	std::stringstream oss;
	HANDLE  hDevIOThread = 0;
	DWORD	dwDevIOThreadID = 0;

	time(&lTime);

	g_PathBin = pszDevIOPathFileBin;
	g_PathDbBin = pszDevIOPathFileDvo;

	size_t found = g_PathBin.rfind('\\');
	if (found == g_PathBin.length() - 1)
		g_PathBin.erase(found);
	found = g_PathDbBin.rfind('\\');
	if (found == g_PathDbBin.length() - 1)
		g_PathDbBin.erase(found);

	std::string xmlDirPath = g_PathDbBin;
	oss << g_PathDbBin << "\\" << NAME_ARCHIVE << ".xml";
	g_PathXMLFile = oss.str();

	struct stat fs;
	if (stat(g_PathXMLFile.c_str(), &fs) != 0)
	{
		oss.str("");
		xmlDirPath = g_PathBin;
		oss << g_PathBin << "\\" << NAME_ARCHIVE << ".xml";
		g_PathXMLFile = oss.str();
	}

	found = xmlDirPath.rfind('\\');
	if (found == std::string::npos)
		return DEVIO_NO_OK;

	g_PathLogDirectory = xmlDirPath.substr(0, found);

	oss.str("");
	oss << g_PathLogDirectory << "\\log\\" << NAME_ARCHIVE << GetTimeText(lTime) << ".log";

	g_PathLogFile = oss.str();

	if (!OpenOrCreateFile(g_PathLogFile, g_logFile))
		return DEVIO_NO_OK;

	AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Log File Created"));

	try {
		if (!ParseConfigFile(g_PathXMLFile))
		{
			AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Read Parameters from <%s> Error", g_PathXMLFile.c_str()));
			return DEVIO_NO_OK;
		}
	}
	catch (avro::Exception& e) {
		AddLineToLogFile(LOG_ERROR, _snprintf(achLogMsg, LEN_LOG_MSG, "Read Parameters from <%s> Error (%s)", g_PathXMLFile.c_str(), e.what()));
		return DEVIO_NO_OK;
	}

	found = g_PathDbBin.rfind('\\');
	if (found == g_PathDbBin.length() - 1)
	{
		g_PathDbBin.erase(found);
	}

	usError = g_KafkaManager.startPollThread();

	return (usError);
}



/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBClose(VOID)
{
	USHORT		usError = DEVIO_OK;
	g_bclose = TRUE;

	g_KafkaManager.stopPollThread();

	return usError;
}


/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRecord(_DEVIO_HISTORICAL_ATTRIBUTS sHistorical,
	_DEVIO_TIME sDevioTime,
	ULONG ulHandle,
	PSZ pszName,
	PSZ pszDescription,
	_DEVIO_VALUE sPhysicalValue,
	USHORT	usState,
	USHORT usType,
	PSZ pszOthersParameters,
	USHORT usTypeRecord)
{
	if (pszDescription == 0 || strcmp(pszDescription, "REAL_TIME") != 0)
		return DEVIO_OK;

	std::string name = pszName;

	if (g_KafkaManager.doLog())
		AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Variable %s", pszName));

	size_t found1 = name.find(NAME_SEP);
	size_t found2 = std::string::npos;
	if (found1 != std::string::npos)
		found2 = name.rfind(NAME_SEP);

	if (found1 == std::string::npos) // Equipment or Channel
		return DEVIO_OK;

	std::string equipName = name.substr(0, found1);
	std::string dataName = name.substr(found2 + 1);

	Machines::iterator mi;
	if ((mi = g_Machines.find(equipName)) == g_Machines.end()) // Equipment not configured
	{
		if (g_KafkaManager.doLog())
			AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Equipment %s not configured", equipName.c_str()));
		return DEVIO_OK;
	}

	KafkaManager::MachineGroups::iterator gi;
	if ((gi = g_KafkaManager.machineGroups().find(mi->second.group())) == g_KafkaManager.machineGroups().end())
		return DEVIO_NO_OK; // Inconsistency between machines and machine groups. Should not happen

	MachineGroup::Mappings::iterator mmi;
	if ((mmi = gi->second.findMapping(dataName)) == gi->second.mappingEnd())
	{
		if (g_KafkaManager.doLog())
			AddLineToLogFile(LOG_INFO, _snprintf(achLogMsg, LEN_LOG_MSG, "Data %s not configured", dataName.c_str()));
		return DEVIO_OK; // Data not present in Avro Schema
	}

	mi->second.setValue(dataName, Value(usType, sPhysicalValue, sDevioTime));

	USHORT	usError = DEVIO_OK;
	return DEVIO_OK;
}

/***F0***********************************************************************
*																			*
*	Nom Module/Sous Module : XXXX											*
*	Nom Fonction           : X												*
*																			*
*****************************************************************************
*																			*
*	Description :															*
*																			*
*																			*
*																			*
*																			*
*	Valeurs de retour :														*
*																			*
*																			*
*																			*
*																			*
*	Parametres d'appel :													*
*																			*
*																			*
*																			*
*																			*
****F1***********************************************************************
*																			*
*	Pseudo code de la fonction :											*
*																			*
*																			*
*																			*
*																			*
****F2**********************************************************************/
extern "C" DEVIO_ARCHIVES_DB USHORT DevIOArchivesDBRealTime(_DEVIO_TIME sDevioTime,
	ULONG ulHandle,
	PSZ pszName,
	PSZ pszDescription,
	_DEVIO_VALUE sValue,
	USHORT	usState,
	USHORT usType,
	PSZ pszOthersParameters)
{
	USHORT					usError = DEVIO_OK;
	return (usError);
}
