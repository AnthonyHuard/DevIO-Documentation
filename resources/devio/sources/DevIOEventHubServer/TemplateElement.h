#pragma once

#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

namespace DevIO { namespace EventHubServer {

	struct TemplateElement {
		TemplateElement() : field(0), type(json_spirit::null_type), key(false), nameField(0) {}
		std::string name;
		json_spirit::Value_type type;
		int field;
		std::vector<TemplateElement> content;
		json_spirit::mValue constantValue;
		bool key;
		int nameField;
	};

} }