#pragma once

#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

#include <boost/regex.hpp>

namespace DevIO { namespace IoTHubServer {

	struct TemplateElement {
		TemplateElement() : field(0), type(json_spirit::null_type), key(false), nameField(0), count(0) {}
		std::string name;
		json_spirit::Value_type type;
		int field;
		std::vector<TemplateElement> content;
		json_spirit::mValue constantValue;
		bool key;
		int nameField;
		boost::regex pattern;
		std::string format;
		int count;
	};
}}