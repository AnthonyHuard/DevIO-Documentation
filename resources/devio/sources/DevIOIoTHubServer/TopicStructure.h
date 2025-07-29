#pragma once

#include <vector>

#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

namespace DevIO { namespace IoTHubServer {

	struct FieldDesc {
		FieldDesc() : id(0), type(json_spirit::null_type), isKey(false) {}
		FieldDesc(int i, json_spirit::Value_type t, bool k) : id(i), type(t), isKey(k) {}

		int id;
		json_spirit::Value_type type;
		bool isKey;
	};

	struct TopicElement : public FieldDesc {
		TopicElement(FieldDesc fd, bool ls, std::string const& p, std::string const& f, int c) : FieldDesc(fd), leadingSlash(ls), pattern(p), format(f), count(c) {}
		TopicElement(const std::string& c, bool ls) : constant(c), leadingSlash(ls), count(0) {}

		std::string constant;
		bool leadingSlash;
		boost::regex pattern;
		std::string format;
		int count;
	};
	typedef std::vector<TopicElement> TopicStructure;

}}
