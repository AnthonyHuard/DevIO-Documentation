#pragma once

#include "TemplateElement.h"

#include <memory>
#include <string>
#include <map>
#include <unordered_set>
// BOOST
#include <boost/regex.hpp>
// LUA
#include <lua.hpp>
#include <sol/sol.hpp>

namespace DevIO { namespace SiaServer {

	struct OPCInfo;
	struct ModelConfig
	{
		typedef std::shared_ptr<ModelConfig> Ptr;
		ModelConfig() : precisionOfDoubles(0){}

		std::string name;
		std::string option;
		std::string dateFormat;
		std::unordered_set<std::string> equipments;	
		unsigned int precisionOfDoubles;	
		sol::state lua;
		sol::load_result luaScript;
	};
} }