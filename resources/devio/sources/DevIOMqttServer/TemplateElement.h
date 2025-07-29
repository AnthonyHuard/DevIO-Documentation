#pragma once

#include <string>

#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

#include <boost/regex.hpp>

namespace DevIO { namespace MqttServer {

	struct FieldElement {
		FieldElement() : field(0), type(json_spirit::null_type), count(0) {}
		int field;
		json_spirit::Value_type type;
		boost::regex pattern;
		std::string format;
		int count;

	};
	struct TemplateElement {
		TemplateElement() : key(false), type(json_spirit::null_type) {}
		std::string formatName();
		std::string formatValue();

		json_spirit::Value_type type;
		std::vector<TemplateElement> content;
		json_spirit::mValue constantValue;
		bool key;
		std::string format;
		std::string nameFormat;
		std::vector<FieldElement> nameElements;
		std::vector<FieldElement> fieldElements;
	};

}}