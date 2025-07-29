#pragma once

#include <string>

#include <boost/regex.hpp>

namespace DevIO { namespace SiaServer {

	struct TemplateElement {
		TemplateElement() : field(0), type(0), key(false), nameField(0), count(0) {}
		std::string name;
		USHORT type;
		int field;
		std::vector<TemplateElement> content;
		bool key;
		int nameField;
		boost::regex pattern;
		std::string format;
		int count;
	};

}}