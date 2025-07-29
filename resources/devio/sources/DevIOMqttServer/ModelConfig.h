#pragma once

#include "TemplateElement.h"
#include "TopicStructure.h"

#include <memory>
#include <string>
#include <map>
#include <unordered_set>

#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

#include <boost/regex.hpp>

namespace DevIO { namespace MqttServer {

struct OPCInfo;
struct ModelConfig
{
	typedef std::shared_ptr<ModelConfig> Ptr;

	ModelConfig() : publishTopicIsFixed(true), precisionOfDoubles(0), ignoreOnError(false) {}

	void setPublishTopic(const std::string &t);
	bool isPublishTopicFixed() const { return publishTopicIsFixed; }

	typedef std::map<std::string, json_spirit::mValue> MessageTriageSubMap;
	typedef std::map<std::string, MessageTriageSubMap> MessageTriageMap;
	typedef std::map<ModelConfig::Ptr, MessageTriageMap> MessageTriageByModelMap;

	bool messageTriage(const Equipment& eq, MessageTriageMap& messagePool, OPCInfo& infos);
	bool messageTriage(const Equipment& eq, json_spirit::mObject& value, TemplateElement& element, OPCInfo& infos);
	bool messageTriage(const Equipment& eq, json_spirit::mArray& value, TemplateElement& element, OPCInfo& infos);
	bool messageTriage(const Equipment& eq, json_spirit::mValue& value, TemplateElement& element, OPCInfo& infos);

	bool canInsert(const Equipment& eq, TemplateElement& element, json_spirit::mValue& value, OPCInfo& infos);

	std::string topicFromData(const Equipment& eq, OPCInfo& infos);
	std::string getMessageSubKey(TemplateElement& element, const Equipment& eq, OPCInfo& infos);

	//bool ignoredWrite(const std::string& n) const { return ignoredSetWrite.find(n) != ignoredSetWrite.end(); }
	//bool ignoredRead(const std::string& n) const { return ignoredSetRead.find(n) != ignoredSetRead.end(); }

	std::string name;
	std::string dateFormat;
	std::string msSeparator;
	std::string publishTopic;
	bool publishTopicIsFixed;
	std::unordered_set<std::string> equipments;
	json_spirit::mObject m_model;
	json_spirit::mArray m_modelArray;
	//IgnoredSet ignoredSetWrite;
	//IgnoredSet ignoredSetRead;
	int qos;
	bool ignoreOnError;
	TemplateElement m_messageTemplate;
	TopicStructure m_topicStructure;
	unsigned int precisionOfDoubles;

	std::string filterKey;
	std::string filterValue;
	boost::regex reKeyValue;
};

} }