#pragma once

#include <memory>
#include <map>
#include <unordered_set>

#include <json_spirit_reader_template.h>
#include <json_spirit_writer_template.h>

#include <boost/regex.hpp>

// LUA
#include <lua.hpp>
#include <sol/sol.hpp>

namespace DevIO {	namespace LuaServer {

	struct OPCInfo;
	struct Variable {
		typedef std::shared_ptr<Variable> Ptr;
		Variable(const std::string& e, const std::string& d, const std::string& a, const std::string& ro, const std::string& rv, const std::string& go, const std::string& gv, const std::string& s)
			: equipmentName(e), dataName(d), alias(a), roleOption(ro), roleValue(rv), groupOption(go), groupValue(gv), state(s) {}
		std::string equipmentName;
		std::string dataName;
		std::string alias;
		std::string roleOption;
		boost::regex roleValue;
		std::string groupOption;
		std::string groupValue;
		std::string state;
	};
	typedef std::vector<Variable::Ptr> Variables;

	struct ScriptConfig
	{
		typedef std::shared_ptr<ScriptConfig> Ptr;

		ScriptConfig() {}

		enum Mode { Unknown, One, All };
		Mode mode;
		sol::state lua;
		sol::load_result luaScript;
		Variables variables;
	};
}}