//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "LuaServer.h"

extern "C" {
#define HSYSSEM HANDLE
#include <devio_srv.h>
}

#include "EventEndCreateVars.h"
#include "EventWriteVar.h"

namespace DevIO { namespace LuaServer {
LuaServer * LuaServer::pServer = 0;
DWORD LuaServer::m_allocBlocContext = TLS_OUT_OF_INDEXES;

LuaServer::LuaServer()
	: m_stopThreads(false)
	, m_lastWriteTime(0)
	, m_logFile(0)
	, m_logFileCount(0)
	, m_logBufferSize(0x100000)
	, m_logBufferFlush(true)
	, m_hasPublishingManager(true)
	, m_pushPeriod(45)
	, m_server("DevIOLuaServer")
	, m_logLevel(0)
{
	time(&m_logTime);
}

struct DevIOInterface {
	static int writeData(lua_State* L) {
		return writeBlocOrData(L, false);
	}
	static int writeBlocOrData(lua_State* L, bool bloc)
	{
		int argIndex = 1;

		std::string equipmentName;
		if (lua_isstring(L, argIndex))
			equipmentName = lua_tostring(L, argIndex);
		
		argIndex += 1;

		std::string blocName;
		if (bloc)
		{
			if (lua_isstring(L, argIndex))
				blocName = lua_tostring(L, argIndex);
			argIndex += 1;
		}

		LuaServer::WriteValues dataArray;
		if (lua_istable(L, argIndex))
		{
			lua_pushnil(L);  /* first key */
			while (lua_next(L, argIndex) != 0)
			{
				json_spirit::mValue dataValue;
				std::string dataName;
				lua_getfield(L, -1, "dataName");
				if (lua_isstring(L, -1))
				{
					dataName = lua_tostring(L, -1);
					lua_pop(L, 1);
					lua_getfield(L, -1, "dataValue");
					switch (lua_type(L, -1))
					{
					case LUA_TNUMBER:
						if (lua_isinteger(L, -1))
							dataValue = lua_tointeger(L, -1);
						else
							dataValue = lua_tonumber(L, -1);
						break;
					case LUA_TBOOLEAN:
						dataValue = lua_toboolean(L, -1) == 0 ? false : true;
						break;
					case LUA_TSTRING:
						dataValue = lua_tostring(L, -1);
						break;
					case LUA_TNIL:
					case LUA_TTABLE:
					case LUA_TFUNCTION:
					case LUA_TUSERDATA:
					case LUA_TTHREAD:
					case LUA_TLIGHTUSERDATA:
						break;
					}
					lua_pop(L, 1);
					dataArray.push_back(std::make_pair(dataName, dataValue));
				}
				/* removes 'value'; keeps 'key' for next iteration */
				lua_pop(L, 1);
			}
		}
		argIndex += 1;

		bool writeState = false;
		if (bloc)
		{
			if (lua_isboolean(L, argIndex))
				writeState = lua_toboolean(L, argIndex) != 0;
			argIndex += 1;
		}

		bool update = false;
		if (lua_isboolean(L, argIndex))
			update = lua_toboolean(L, argIndex) != 0;
		argIndex += 1;

		if (equipmentName.empty())
		{
			LuaServer::global().log_function("writeData : equipment name value not found");
			return OPC_OK;
		}

		if (bloc && blocName.empty())
		{
			LuaServer::global().log_function("writeData : bloc name value not found");
			return OPC_OK;
		}

		
		LuaServer::global().writeData(equipmentName, blocName, dataArray, writeState, !update);
		return OPC_OK;
	}
	static int writeBloc(lua_State* L) {
		return writeBlocOrData(L, true);
	}

	static int enumerateEquipmentForRole(lua_State* L) {

		int argIndex = 1;
		std::string groupOption;
		if (lua_isstring(L, argIndex))
			groupOption = lua_tostring(L, argIndex);
		argIndex += 1;

		std::string groupValue;
		if (lua_isstring(L, argIndex))
			groupValue = lua_tostring(L, argIndex);
		argIndex += 1;

		std::string roleOption;
		if (lua_isstring(L, argIndex))
			roleOption = lua_tostring(L, argIndex);
		argIndex += 1;

		std::string roleValue;
		if (lua_isstring(L, argIndex))
			roleValue = lua_tostring(L, argIndex);
		argIndex += 1;
		
		if (groupOption.empty() || groupValue.empty())
		{
			LuaServer::global().log_function("enumerateEquipmentForRole : group option or value not found");
			return OPC_OK;
		}

		if (roleOption.empty() || roleValue.empty())
		{
			LuaServer::global().log_function("enumerateEquipmentForRole : role option or value not found");
			return OPC_OK;
		}

		std::string equipmentName;
		LuaServer::global().enumerateEquipmentForRole(groupOption, groupValue, roleOption, roleValue, equipmentName);
		if (!equipmentName.empty())
		{
			lua_pushstring(L, equipmentName.c_str());
			lua_setglobal(L, "equipment");
		}
		
		return OPC_OK;
	}
};

void jsonPushString(lua_State* L, const char* s) { lua_pushstring(L, s); }
void jsonPushInteger(lua_State* L, int i) { lua_pushinteger(L, i); }

template<class T>
bool jsonToLua(json_spirit::mValue const& val, lua_State* lua, T index, void(*push)(lua_State*L, T i));

bool jsonToLua(json_spirit::mObject const& obj, lua_State* lua)
{
	for (auto v : obj)
	{
		if (!jsonToLua(v.second, lua, v.first.c_str(), &jsonPushString))
			return false;
	}
	return true;
}

bool jsonToLua(json_spirit::mArray const& arr, lua_State* lua)
{
	int i = 0;
	for (auto v : arr)
	{
		if (!jsonToLua(v, lua, ++i, &jsonPushInteger))
			return false;
	}
	return true;
}

template<class T>
bool jsonToLua(json_spirit::mValue const& val, lua_State* lua, T index, void(*pushIndex)(lua_State*L, T i))
{
	switch (val.type())
	{
	case json_spirit::obj_type:
	{
		lua_createtable(lua, 0, (int)val.get_obj().size());
		pushIndex(lua, index);
		lua_pushvalue(lua, -2);
		lua_settable(lua, -4);
		jsonToLua(val.get_obj(), lua);
		lua_pop(lua, 1);
		break;
	}
	case json_spirit::array_type:
	{
		lua_createtable(lua, (int)val.get_array().size(), 0);
		pushIndex(lua, index);
		lua_pushvalue(lua, -2);
		lua_settable(lua, -4);
		jsonToLua(val.get_array(), lua);
		lua_pop(lua, 1);
		break;
	}
	case json_spirit::str_type:
		pushIndex(lua, index);
		lua_pushstring(lua, val.get_str().c_str());
		lua_settable(lua, -3);
		break;
	case json_spirit::int_type:
		pushIndex(lua, index);
		lua_pushinteger(lua, val.get_int64());
		lua_settable(lua, -3);
		break;
	case json_spirit::real_type:
		pushIndex(lua, index);
		lua_pushnumber(lua, val.get_real());
		lua_settable(lua, -3);
		break;
	case json_spirit::bool_type:
		pushIndex(lua, index);
		lua_pushboolean(lua, val.get_bool() ? 1 : 0);
		lua_settable(lua, -3);
		break;
	case json_spirit::null_type:
		return false;
		break;
	}
	return true;
}

bool LuaServer::writeData(std::string const& equipmentName, std::string const& blocName, WriteValues& table, bool writeState, bool noUpdate)
{
	json_spirit::mArray dataArray;
	for (auto v : table)
	{
		json_spirit::mObject obj;
		obj["dataName"] = v.first;
		obj["dataValue"] = v.second;
		dataArray.push_back(obj);
	}

	Equipment::Ptr wEquipment;
	EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
	if (equi == m_oldEquipments.end())
	{
		log_function((boost::format("writeData : equipment name %1% not found") % equipmentName).str());
		return false;
	}

	wEquipment = equi->second;
	wEquipment->writeData(dataArray, blocName, writeState, noUpdate);
	return true;
}

void LuaServer::enumerateEquipmentForRole(std::string const& groupOption, std::string const& groupValue, std::string const& roleOption, std::string const& roleValue, std::string& equipmentName)
{
	auto match = std::find_if(m_oldEquipments.begin(), m_oldEquipments.end(), [&](const std::pair<std::string, Equipment::Ptr>& e)
	{
		std::string parameters = e.second->parameters();
		if (parameters.empty())
			return false;

		DevIOParameterDescription luaParametersDescription[] = { { 0,groupOption.c_str() },{ 1,roleOption.c_str() } };
		DevIOParameters luaParameters(sizeof(luaParametersDescription) / sizeof(luaParametersDescription[0]), luaParametersDescription);
		std::string gn = "";
		luaParameters[0].in((PCSTR)parameters.c_str()).getValue(gn);
		if (gn.empty())
			return false;

		std::string rv = "";
		luaParameters[1].in((PCSTR)parameters.c_str()).getValue(rv);
		if (rv.empty())
			return false;

		boost::regex equipmentRoleValue(roleValue);
		boost::regex equipmentGroupValue(groupValue);
		return(boost::regex_match(rv, equipmentRoleValue) && boost::regex_match(gn, equipmentGroupValue));
	});

	if (match != m_oldEquipments.end())
	{
		std::pair<std::string, Equipment::Ptr> e = *match;
		equipmentName = e.first;
	}
}

bool LuaServer::enumerateEquipmentForRole(DevIOParameters& luaParameters, std::string const& roleValue, std::string& groupValue, std::string& equipmentName)
{
	auto match = std::find_if(m_oldEquipments.begin(), m_oldEquipments.end(), [&](const std::pair<std::string, Equipment::Ptr>& e)
	{
		std::string parameters = e.second->parameters();
		if (parameters.empty())
			return false;

		std::string rv = "";
		luaParameters[1].in((PCSTR)parameters.c_str()).getValue(rv);
		if (rv.empty())
			return false;

		boost::regex equipmentRoleValue(roleValue);
		return boost::regex_match(rv, equipmentRoleValue);
	});
	if (match == m_oldEquipments.end())
		return false;

	std::pair<std::string, Equipment::Ptr> e = *match;
	equipmentName = e.first;
	luaParameters[0].in((PCSTR)e.second->parameters().c_str()).getValue(groupValue);
	if (groupValue.empty())
		return false;

	return true;
}

void LuaServer::luaPrint(std::string const& str)
{
	LuaServer::global().log_function((boost::format("LUA print : %1%") % str).str());
}

void LuaServer::log_function(const std::string& message)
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

	LuaServer::global().logFunction((char*)msg.str().c_str());
}

void LuaServer::logFunction(const char * message)
{
	if (m_stopThreads)
		return;

	if (m_logFile == 0 || m_logMessageCount > 65536)
	{
		if (m_logFile != 0) fclose(m_logFile);
		std::ostringstream oss;
		oss << m_logDirectory << "\\DevIOLuaServer_" << m_logTime << "_" << m_logFileCount << ".log";

		m_logFileCount += 1;
		m_logMessageCount = 0;
		m_logFile = fopen(oss.str().c_str(), "w");
		if (m_logBuffer.get() == 0)
			m_logBuffer.reset(new char[m_logBufferSize]);
		setvbuf(m_logFile, m_logBuffer.get(), _IOFBF, m_logBufferSize);
	}
	if (m_logFile != 0)
	{
		fprintf(m_logFile, "%s\n", message);
		if (m_logBufferFlush)
			fflush(m_logFile);
		m_logMessageCount += 1;
	}
}

time_t LuaServer::fileWriteTime(HANDLE hConfigFile)
{
	FILETIME lastWriteTime;
	time_t ftime_t = time(NULL);
	try{
		::GetFileTime(hConfigFile, NULL, NULL, &lastWriteTime);
		ftime_t = filetimeToTimetMs(lastWriteTime);
	}
	catch (std::exception const& e)
	{
		log_function((boost::format("fileWriteTime error : %1%") % e.what()).str());
	}

	return ftime_t;
}
bool LuaServer::parseConfigFile(const std::string& file, bool fileUpdate)
{
	std::ifstream xmlFile(file);
	if (!xmlFile)
		return false;

	boost::property_tree::ptree pt;
	boost::property_tree::read_xml(xmlFile, pt);

	boost::regex numeric("[0-9]+");
	std::string period = pt.get("Scripts.<xmlattr>.period", "45");
	if (period != "" && boost::regex_match(period, numeric))
		m_pushPeriod = atoi(period.c_str());
	else
	{
		log_function("parseConfigFile : invalid period value");
		return false;
	}

	std::string logBufferFlush = pt.get("Scripts.<xmlattr>.logFlush", "false");
	if (_stricmp(logBufferFlush.c_str(), "true") == 0)
		m_logBufferFlush = true;

	m_server = pt.get("Scripts.<xmlattr>.server", "DevIOLuaServer");

	if (fileUpdate)
		clearDataScripts();

	try
	{
		BOOST_FOREACH(boost::property_tree::ptree::value_type const& e, pt.get_child("Scripts"))
		{
			if (e.first == "Script")
			{
				if (!fileUpdate) {
					if (!parseScript(e.second)) return false;
				}	
				else if (!parseScriptUpdate(e.second))
				{
					log_function("parseConfigFile : the configuration file update was failed");
					return false;
				}
			}
		}
	}
	catch (sol::error& e)
	{
		log_function((boost::format("parseConfigFile : LUA script error -> %1%") % e.what()).str());
	}
	catch (std::exception const& e)
	{
		log_function((boost::format("parseConfigFile : error -> %1%") % e.what()).str());
	}

	if (fileUpdate) { log_function("parseConfigFile : the configuration file update was successful"); }
	return true;
}

bool LuaServer::parseScript(const boost::property_tree::ptree& e)
{
	try
	{
		ScriptConfig::Ptr newScript = std::make_shared<ScriptConfig>();
		Variables newVariables;

		for (auto const& m : e)
		{
			if (m.first == "Condition")
			{
				std::string mode = m.second.get("<xmlattr>.mode", "");
				ScriptConfig::Mode s_mode;
				if (mode == "One")
					s_mode = ScriptConfig::One;
				else if (mode == "All")
					s_mode = ScriptConfig::All;
				newScript->mode = s_mode;

				for (auto const& n : m.second)
				{
					if (n.first == "Var")
					{
						std::string equipmentName = n.second.get("<xmlattr>.equipmentName", "");
						std::string dataName = n.second.get("<xmlattr>.dataName", "");
						std::string alias = n.second.get("<xmlattr>.alias", "");
						std::string roleOption = n.second.get("<xmlattr>.roleOption", "");
						std::string roleValue = n.second.get("<xmlattr>.roleValue", "");
						std::string groupOption = n.second.get("<xmlattr>.groupOption", "");
						std::string state = n.second.get("<xmlattr>.state", "");
						Variable::Ptr var = std::make_shared<Variable>(equipmentName, dataName, alias, roleOption, roleValue, groupOption, "", state);
						newVariables.push_back(var);
						variables().push_back(var);
					}
				}
			}
			else if (m.first == "Text")
			{
				sol::state& lua = newScript->lua;
				lua.open_libraries(sol::lib::base, sol::lib::table, sol::lib::math, sol::lib::bit32, sol::lib::io, sol::lib::os, sol::lib::string, sol::lib::utf8, sol::lib::package);

				auto globals = lua.create_table();
				lua["globals"] = globals;
				lua["print"] = &LuaServer::luaPrint;
				lua["out"] = &LuaServer::luaPrint;
				lua.new_usertype<DevIOInterface>("DevIO",
					"writeData", &DevIOInterface::writeData,
					"writeBloc", &DevIOInterface::writeBloc,
					"enumerateEquipmentForRole", &DevIOInterface::enumerateEquipmentForRole);
				// load script without execute
				newScript->luaScript = lua.load(m.second.data());
				if (!newScript->luaScript.valid()) {
					sol::error err = newScript->luaScript;
					log_function((boost::format("parseScript : LUA script error -> %1%") % err.what()).str());
					return false;
				}
			}
		}

		newScript->variables = newVariables;
		scripts().push_back(newScript);
	}
	catch (sol::error& e)
	{
		log_function((boost::format("parseScript : LUA script error -> %1%") % e.what()).str());
		return false;
	}
	catch (std::exception const& e)
	{
		log_function((boost::format("parseScript : error -> %1%") % e.what()).str());
		return false;
	}

	return true;
}

bool LuaServer::parseScriptUpdate(const boost::property_tree::ptree& e)
{
	try
	{
		ScriptConfig::Ptr newScript = std::make_shared<ScriptConfig>();
		Variables newVariables;
	
		for (auto const& m : e)
		{
			if (m.first == "Condition")
			{
				std::string mode = m.second.get("<xmlattr>.mode", "");
				ScriptConfig::Mode s_mode;
				if (mode == "One")
					s_mode = ScriptConfig::One;
				else if (mode == "All")
					s_mode = ScriptConfig::All;
				newScript->mode = s_mode;

				for (auto const& n : m.second)
				{
					if (n.first == "Var")
					{
						std::string equipmentName = n.second.get("<xmlattr>.equipmentName", "");
						std::string dataName = n.second.get("<xmlattr>.dataName", "");
						std::string alias = n.second.get("<xmlattr>.alias", "");
						std::string roleOption = n.second.get("<xmlattr>.roleOption", "");
						std::string roleValue = n.second.get("<xmlattr>.roleValue", "");
						std::string groupOption = n.second.get("<xmlattr>.groupOption", "");
						std::string state = n.second.get("<xmlattr>.state", "");
						std::string groupValue = "";
						if (equipmentName.empty() && !roleOption.empty() && !roleValue.empty())
						{
							DevIOParameterDescription luaParametersDescription[] = { { 0,groupOption.c_str() },{ 1,roleOption.c_str() } };
							DevIOParameters luaParameters(sizeof(luaParametersDescription) / sizeof(luaParametersDescription[0]), luaParametersDescription);
							if (!enumerateEquipmentForRole(luaParameters, roleValue, groupValue, equipmentName))
							{
								log_function((boost::format("parseScriptUpdate : equipment name or group value not found for %1%") % dataName).str());
								return false;
							}	
						}

						Variable::Ptr var = std::make_shared<Variable>(equipmentName, dataName, alias, roleOption, roleValue, groupOption, groupValue, state);
						newVariables.push_back(var);
					}
				}
			}
			else if (m.first == "Text")
			{
				sol::state& lua = newScript->lua;
				lua.open_libraries(sol::lib::base, sol::lib::table, sol::lib::math, sol::lib::bit32, sol::lib::io, sol::lib::os, sol::lib::string, sol::lib::utf8, sol::lib::package);

				lua["print"] = &LuaServer::luaPrint;
				lua["out"] = &LuaServer::luaPrint;
				lua.new_usertype<DevIOInterface>("DevIO",
					"writeData", &DevIOInterface::writeData,
					"writeBloc", &DevIOInterface::writeBloc,
					"enumerateEquipmentForRole", &DevIOInterface::enumerateEquipmentForRole);
				// load script without execute
				newScript->luaScript = lua.load(m.second.data());
				if (!newScript->luaScript.valid()) {
					sol::error err = newScript->luaScript;
					log_function((boost::format("parseScriptUpdate : LUA script error -> %1%") % err.what()).str());
					return false;
				}
			}
		}

		newScript->variables = newVariables;
		for (Variables::iterator it = newVariables.begin(); it!= newVariables.end(); ++it)
		{
			Variable::Ptr var = *it;
			std::vector<std::string> equipmentsName;
			if (var->equipmentName.empty())
				enumerateEquipmentForData(equipmentsName, var->dataName);
			else
				equipmentsName.push_back(var->equipmentName);

			for (auto it = equipmentsName.begin(); it != equipmentsName.end(); ++it)
			{
				Equipment::Ptr wEquipment;
				EquipmentMap::iterator equi = m_oldEquipments.find(*it);
				if (equi == m_oldEquipments.end())
				{
					log_function((boost::format("parseScriptUpdate : equipment name %1% not found") % var->equipmentName).str());
					return false;
				}

				wEquipment = equi->second;
				Data::Ptr data = wEquipment->getData(var->dataName);
				if (data.get() == 0)
				{
					log_function((boost::format("parseScriptUpdate : dataName %1% not found in %2%") % var->dataName % var->equipmentName).str());
					return false;
				}

				data->getScripts().push_back(newScript);
				data->ignored() = false;
			}	

			variables().push_back(var);
		}
	}
	catch (sol::error& e)
	{
		log_function((boost::format("parseScriptUpdate : LUA script error -> %1%") % e.what()).str());
		return false;
	}
	catch (std::exception const& e)
	{
		log_function((boost::format("parseScriptUpdate : error -> %1%") % e.what()).str());
		return false;
	}

	return true;
}

void LuaServer::clearDataScripts()
{
	Variables::iterator it = variables().begin();
	while (it != variables().end())
	{
		Variable::Ptr var = *it;
		std::vector<std::string> equipmentsName;
		if (var->equipmentName.empty())
			enumerateEquipmentForData(equipmentsName, var->dataName);
		else
			equipmentsName.push_back(var->equipmentName);

		for (auto it1 = equipmentsName.begin(); it1 != equipmentsName.end(); ++it1)
		{
			Equipment::Ptr wEquipment;
			EquipmentMap::iterator equi = m_oldEquipments.find(*it1);
			if (equi == m_oldEquipments.end())
			{
				log_function((boost::format("clearDataScripts : equipment name %1% not found") % var->equipmentName).str());
				continue;
			}

			wEquipment = equi->second;
			Data::Ptr data = wEquipment->getData(var->dataName);
			if (data.get() == 0)
			{
				log_function((boost::format("clearDataScripts : dataName %1% not found in %2%") % var->dataName % var->equipmentName).str());
				continue;
			}

			data->getScripts().clear();
			data->ignored() = true;
		}

		it = variables().erase(it);
	}
}

void LuaServer::enumerateEquipmentForData(std::vector<std::string>& equipmenstName, const std::string& dataName)
{
	auto it = m_infovarMap.begin();
	while (it != m_infovarMap.end())
	{
		it = std::find_if(it, m_infovarMap.end(), [&](const std::pair<ULONG, Data::Ptr>& d) {
			boost::regex name(d.second->dataName());
			return boost::regex_match(dataName, name);
		});

		if (it == m_infovarMap.end())
			break;

		const std::pair<ULONG, Data::Ptr> d = *it;
		equipmenstName.push_back(d.second->equipmentName());
		++it;
	}
}

void LuaServer::registerNewEquipments()
{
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
			}
		}

		bool newThing = false;
		EquipmentMap::iterator ti;
		while ((ti = m_newEquipments.begin()) != m_newEquipments.end())
		{
			ti->second->registerData();
			newThing = true;
			m_oldEquipments.insert(*ti);
			m_newEquipments.erase(ti);
		}
	}
}

void LuaServer::registerData(Data::Ptr data)
{
	ScopedLock sl(m_varListMutex);
	m_infovarMap.insert(std::make_pair(data->index(), data));
}

ULONG LuaServer::allocIndex(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
{
	std::string pathName = sInfoVar.aucChemin;
	pathName += ":";
	pathName += sInfoVar.aucNomVar;

	ScopedLock sl(m_varListMutex);

	ULONG index;
	IndexMap::iterator ii = m_indexMap.find(pathName);
	if (ulIndInfoVar != 0)
	{
		index = ulIndInfoVar;
		m_indexMap[pathName] = index;
	}
	else if (ii == m_indexMap.end())
	{
		if (m_infovarMap.empty())
			index = 1;
		else
			index = m_infovarMap.rbegin()->first + 1;
		m_indexMap[pathName] = index;
	}
	else
		index = ii->second;

	return index;
}

void LuaServer::pushData(Data* data, bool noEvents)
{
	m_initStructure.pFctEcrOPC(data, noEvents);
}

int LuaServer::endCreateVars()
{
	eventManager.pushEvent(new EventEndCreateVars);
	return OPC_OK;
}

void LuaServer::cleanPath(OPCINFOVAR& sInfoVar, std::string& equipmentName, std::string& dataName, std::string& blocName)
{
	std::string pathName = sInfoVar.aucChemin;
	pathName += ":";
	pathName += sInfoVar.aucNomVar;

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

#undef CLEAN_PATH

	pos = 0;
	std::string::size_type first = std::string::npos;
	if ((pos = pathName.find(':', pos)) != std::string::npos)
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
		if ((pos = pathName.find(':')) != std::string::npos)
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

void LuaServer::queueDelayed(Event::Ptr evnt)
{
	BlocContext* blocContext = getBlocContext();
	if (blocContext == nullptr || !blocContext->started)
	{
		ScopedLock sl(m_delayedWriteMutex);
		m_delayedPublish.push_back(evnt);
	}
	else
		blocContext->queue.push_back(evnt);
}

int LuaServer::initServer(OPCINIT& sInit)
{
	//Sleep(30000);
	pServer = this;
	m_initStructure = sInit;
	m_pathBase = std::string(m_initStructure.achPathBase) + "\\";
	m_pathBin = std::string(m_initStructure.achPathBin) + "\\";
	m_logDirectory = m_pathBin + "..\\log";
	time(&m_logTime);

	m_pathConfigFile = m_pathBase + "DevIOLuaServer.xml";
	struct stat fs;
	if (stat(m_pathConfigFile.c_str(), &fs) != 0)
		m_pathConfigFile = m_pathBin + "DevIOLuaServer.xml";

	if (!parseConfigFile(m_pathConfigFile))
		return OPC_ERR_LOAD;
	
	m_hConfigFile = CreateFile(std::wstring(m_pathConfigFile.begin(), m_pathConfigFile.end()).c_str(), 
		GENERIC_READ | GENERIC_WRITE, 
		FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL, 0);

	boost::shared_ptr<DevIO::kit::Thread> thread(new DevIO::kit::Thread);
	thread->start(this, &LuaServer::pushAllDatas);
	m_threadPool.push_back(thread);

	thread.reset(new DevIO::kit::Thread);
	thread->start(this, &LuaServer::checkConfigFileUpdate);
	m_threadPool.push_back(thread);

	eventManager.startEventProcessing();

	log_function((boost::format("Config file : %1%") % m_pathConfigFile).str());
	log_function((boost::format("server : %1%") % m_server).str());
	return OPC_OK;
}

int LuaServer::startServer()
{
	return OPC_OK;
}

int LuaServer::stopServer()
{
	eventManager.stopEventProcessing();
	m_stopThreads = true;

	for (ThreadPool::iterator ii = m_threadPool.begin(); ii != m_threadPool.end(); ++ii)
		(*ii)->wait();

	if (m_logFile != 0)
	{
		fclose(m_logFile);
		m_logFile = 0;
	}

	return OPC_OK;
}

int LuaServer::removeVar(OPCINFOVAR& sInfoVar)
{
	std::string equipmentName, dataName, blocName;
	LuaServer::global().cleanPath(sInfoVar, equipmentName, dataName, blocName);

	Equipment::Ptr equipment;
	{
		ScopedLock sl(m_registerMutex);

		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName); // remove var - suppression d'équipement
		if (equi != m_oldEquipments.end())
		{
			equipment = equi->second;
			equipment->removeData(dataName, sInfoVar);
			if (equipment->noData())
				equi = m_oldEquipments.erase(equi);
		}
		else if ((equi = m_newEquipments.find(equipmentName)) != m_newEquipments.end()) // remove var - update d'équipement
		{
			equipment = equi->second;
			equipment->removeData(dataName, sInfoVar);
			if (equipment->noData())
				equi = m_newEquipments.erase(equi);
		}
		else
		{
			log_function((boost::format("removeVar : equipmentName not found %1%") % equipmentName).str());
		}
	}

	return OPC_OK;
}

int LuaServer::createVar(OPCINFOVAR& sInfoVar, ULONG& ulIndInfoVar)
{
	std::string equipmentName, dataName, blocName;
	std::vector<std::shared_ptr<ScriptConfig>> dataScripts;
	bool ignore = true;
	LuaServer::global().cleanPath(sInfoVar, equipmentName, dataName, blocName);

	Equipment::Ptr newEquipment;
	{
		ScopedLock sl(m_registerMutex);

		EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
		if (equi != m_oldEquipments.end())
		{
			newEquipment = equi->second;
			m_oldEquipments.erase(equi);
			m_newEquipments.insert(std::make_pair(equipmentName, newEquipment));
		}
		else if ((equi = m_newEquipments.find(equipmentName)) != m_newEquipments.end())
		{
			newEquipment = equi->second;
		}
		else
		{
			newEquipment.reset(new Equipment(equipmentName, sInfoVar));
			m_newEquipments.insert(std::make_pair(equipmentName, newEquipment));
		}
	}
	
	ignoreData(newEquipment->parameters(), equipmentName, dataName, ignore);
	if (!ignore) { enumerateScriptsOfData(dataScripts, equipmentName, dataName); }
	ulIndInfoVar = allocIndex(sInfoVar, ulIndInfoVar);
	newEquipment->addData(dataScripts, dataName, sInfoVar, ulIndInfoVar, ignore);
	return OPC_OK;
}

void LuaServer::ignoreData(const std::string& parameters, std::string& equipmentName, const std::string& dataName, bool& ignore)
{
	// Ignorer toutes les données qui n'existent pas dans le fichier de configuration.
	std::string groupValue = "";
	auto match = std::find_if(variables().begin(), variables().end(), [&](std::shared_ptr<Variable>& v) {
		boost::regex name(v->dataName);
		if (!boost::regex_match(dataName, name))
			return false;

		if (!v->equipmentName.empty())
		{
			boost::regex eqName(v->equipmentName);
			return boost::regex_match(equipmentName, eqName);
		}

		if (!v->roleValue.empty() && !v->roleOption.empty() && !v->groupOption.empty())
		{
			DevIOParameterDescription luaParametersDescription[] = { { 0,v->groupOption.c_str() },{ 1,v->roleOption.c_str() } };
			DevIOParameters luaParameters(sizeof(luaParametersDescription) / sizeof(luaParametersDescription[0]), luaParametersDescription);
			if (parameters.empty())
				return false;

			std::string roleValue = "";
			luaParameters[1].in((PCSTR)parameters.c_str()).getValue(roleValue);
			if (roleValue.empty())
				return false;

			if (!boost::regex_match(roleValue, v->roleValue))
				return false;

			luaParameters[0].in((PCSTR)parameters.c_str()).getValue(groupValue);
			if (groupValue.empty())
				return false;
		}

		return true;
	});

	if (match == variables().end())
		return;

	if (!groupValue.empty()) {
		std::shared_ptr<Variable>& v = *match;
		v->equipmentName = equipmentName;
		v->groupValue = groupValue;
	}

	ignore = false;	
}

void LuaServer::enumerateScriptsOfData(std::vector<std::shared_ptr<ScriptConfig>>& dataScripts, const std::string& equipmentName, const std::string& dataName)
{
	for (auto it = scripts().begin(); it != scripts().end(); ++it)
	{
		std::shared_ptr<ScriptConfig> script = *it;
		auto match = std::find_if(script->variables.begin(), script->variables.end(), [&](std::shared_ptr<Variable>& v) {
			boost::regex name(v->dataName);
			boost::regex eqName(v->equipmentName);

			if(v->equipmentName.empty())
				return boost::regex_match(dataName, name);
			else 
				return (boost::regex_match(dataName, name) && boost::regex_match(equipmentName, eqName));
		});

		if (match == script->variables.end())
			continue;
		
		dataScripts.push_back(script);
	}
}

Data::Ptr LuaServer::getData(ULONG index)
{
	Data::Ptr result;
	DataMap::iterator di = m_infovarMap.find(index);
	if (di != m_infovarMap.end())
		result = di->second;
	return result;
}

int LuaServer::writeVar(OPCINFOVAR& sInfoVar, ULONG ulIndice)
{
	Data::Ptr data = getData(ulIndice);
	if (data.get() == 0)
		return 1;
	data->writeVar(data, sInfoVar);
	return OPC_OK;
}

LuaServer::BlocContext* LuaServer::getBlocContext()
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

int LuaServer::writeBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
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
			EventQueue tmp;
			tmp.swap(blocContext->queue);
			ScopedLock sl(m_delayedWriteMutex);
			m_delayedPublish.insert(m_delayedPublish.end(), tmp.begin(), tmp.end());
		}
	}

	if (end == FALSE)
	{
		blocContext->started = true;
		blocContext->equipmentName = pszEquipmentName != NULL ? pszEquipmentName : "";
		blocContext->blocName = pszBlocName != NULL ? pszBlocName : "";
		blocContext->queue.clear();
	}

	return OPC_OK;
}

DWORD LuaServer::pushAllDatas(LPVOID unused)
{
	bool stopThread = false;
	while (!stopThread)
	{
		AsyncJobList asyncJobList;
		if (m_stopThreads)
			stopThread = true;
		else
		{
			bool dataChnaged = true;
			if (m_hasPublishingManager)
			{
				dataChnaged = executeDelayedScripts(asyncJobList, true);
			}

			if (dataChnaged) //execute the scripts
			{
				executeScripts(asyncJobList);
			}

			stopThread = m_stopThreads && !dataChnaged;
		}

		Sleep(m_pushPeriod);
	}

	return OPC_OK;
}

DWORD LuaServer::checkConfigFileUpdate(LPVOID unused)
{
	HANDLE hFileDir = CreateFile(
		std::wstring(m_pathBin.begin(), m_pathBin.end()).c_str(),
		FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE,
		NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, NULL);
	if (hFileDir == INVALID_HANDLE_VALUE)
	{
		log_function("checkConfigFileUpdate error : CreateFile failed!");
		return OPC_ERR_LOAD;
	}

	union {
		FILE_NOTIFY_INFORMATION iformation;
		char d[sizeof(FILE_NOTIFY_INFORMATION) + MAX_PATH];
	} fnInformation;

	DWORD bytesReturned = 0;
	OVERLAPPED overlapped = {0};
	overlapped.hEvent = CreateEvent(0, FALSE, FALSE, 0);

	while (!m_stopThreads)
	{
		try
		{
			ResetEvent(overlapped.hEvent);
			fnInformation.iformation = { 0 };
			ReadDirectoryChangesW(hFileDir,
				&fnInformation.iformation, sizeof(fnInformation), FALSE,
				FILE_NOTIFY_CHANGE_LAST_WRITE,
				&bytesReturned, &overlapped, NULL);

			GetOverlappedResult(hFileDir, &overlapped, &bytesReturned, TRUE);
			if (fnInformation.iformation.Action != FILE_ACTION_MODIFIED)
				continue;
			
			std::wstring wFileName(fnInformation.iformation.FileName, fnInformation.iformation.FileNameLength / sizeof(wchar_t));
			std::string fileName(wFileName.begin(), wFileName.end());
			if (strcmp(fileName.c_str(), "DevIOLuaServer.xml") != 0)
				continue;

			time_t lastWriteTime = fileWriteTime(m_hConfigFile);
			if (difftime(lastWriteTime, m_lastWriteTime) > 0)
			{
				m_lastWriteTime = lastWriteTime;
				parseConfigFile(m_pathConfigFile, true);
			}
		}
		catch (std::exception const& e)
		{
			log_function((boost::format("checkConfigFileUpdate error : %1%") % e.what()).str());
		}
	}
	return OPC_OK;
}

void LuaServer::executeScript(ScriptConfig::Ptr scriptConfig, OPCInfoList opcInfo)
{
	try 
	{
		sol::state& lua = scriptConfig->lua;
		ScriptConfig::Mode mode = scriptConfig->mode;
		if (mode == ScriptConfig::All && opcInfo.size() != scriptConfig->variables.size())
			return;

		std::string equipmentName;
		std::pair<Equipment::Ptr, OPCInfo> opcInformation;
		for (auto it = scriptConfig->variables.begin(); it != scriptConfig->variables.end(); ++it)
		{
			std::shared_ptr<Variable> v = *it;
			boost::regex name(v->dataName);
			auto match = std::find_if(opcInfo.begin(), opcInfo.end(), [&](std::pair<Equipment::Ptr, OPCInfo>& i) {	
				std::string dataName = i.second.name;
				return boost::regex_match(dataName, name);
			});

			if (match != opcInfo.end())
			{
				opcInformation = *match;
				if (v->equipmentName.empty())
					equipmentName = opcInformation.first->name();
			}	
			else
			{
				if (v->equipmentName.empty())
					equipmentName = opcInfo.begin()->first->name();
				
				json_spirit::mValue value;
				Equipment::Ptr wEquipment;
				EquipmentMap::iterator equi = m_oldEquipments.find(equipmentName);
				if (equi == m_oldEquipments.end())
				{
					log_function((boost::format("executeScript : equipment name %1% not found") % equipmentName).str());
					return;
				}

				wEquipment = equi->second;
				Data::Ptr data = wEquipment->getData(v->dataName);
				if (data.get() == 0)
				{
					log_function((boost::format("executeScript : dataName %1% not found in %2%") % v->dataName % equipmentName).str());
					break;
				}

				if (!Data::dataRead(value, data->iFormat, data->Valeur))
					break;

				std::pair<Equipment::Ptr, OPCInfo> oldeOpcInfo(std::make_pair(data->equipment().lock(), OPCInfo(data, value, data->usEtat, data->fTime)));
				opcInformation = oldeOpcInfo;
			}

			boost::regex state(v->state);
			if (boost::regex_match("OnlyOK", state) && opcInformation.second.state != OPCDEVIO_QUALITY_GOOD)
				continue;

			json_spirit::mObject dataObject;
			dataObject["value"] = opcInformation.second.sValue;
			dataObject["name"] = opcInformation.second.name;
			dataObject["timestamp"] = opcInformation.second.getTimestamp();
			dataObject["equipmentName"] = (v->equipmentName.empty() ? equipmentName : v->equipmentName);
			dataObject["state"] = opcInformation.second.state;
			dataObject["groupValue"] = v->groupValue;
			dataObject["groupOption"] = v->groupOption;
			dataObject["roleOption"] = v->roleOption;

			std::string alias = v->alias;
			lua_createtable(lua, 0, 0);
			jsonToLua(dataObject, lua);
			lua_setglobal(lua, alias.c_str());
		}
		
		// execute script
		auto result = scriptConfig->luaScript();
		if (!result.valid())
		{
			sol::error err = result;
			log_function((boost::format("executeScript : LUA runtime error -> %1%") % err.what()).str());
		}
	}
	catch (sol::error& e)
	{
		log_function((boost::format("executeScript : %1%") % e.what()).str());
	}
}

void LuaServer::executeScripts(AsyncJobList& asyncJobList)
{
	for (AsyncJob& i1 : asyncJobList)
	{
		for (auto& i2 : i1.opcValueList)
		{
			if (!i2.first)
				break;

			if (i2.first->variables.empty())
				break;

			executeScript(i2.first, i2.second);
		}
	}
}

int LuaServer::asyncPush(AsyncJobList::iterator ii)
{
	OPCInfoListMap& opcInfoVarMap = ii->opcValueList;

	LuaServer::EventQueue& delayedPublish = ii->delayedPublish;
	int ret = delayedPublish.size();
	while (!delayedPublish.empty())
	{
		Event::Ptr evnt = delayedPublish.front();
		evnt->process();

		EventWriteVar* ewv = dynamic_cast<EventWriteVar*>(evnt.get());
		if (ewv)
		{
			Data::Ptr data = ewv->data();
			std::vector<std::shared_ptr<ScriptConfig>> scripts = ewv->scripts();
			if (scripts.empty())
				continue;

			if (data.get() == nullptr)
			{
				for (auto it = scripts.begin(); it != scripts.end(); ++it)
					opcInfoVarMap[*it].push_back(std::make_pair(ewv->equipment(), OPCInfo()));
			}
			else
			{
				json_spirit::mValue value;
				if (!Data::dataRead(value, data->iFormat, ewv->value()))
				{
					delayedPublish.pop_front();
					continue;
				}

				for (auto it = scripts.begin(); it != scripts.end(); ++it)
					opcInfoVarMap[*it].push_back(std::make_pair(data->equipment().lock(), OPCInfo(data, value, ewv->state(), ewv->time())));
			}
		}
		delayedPublish.pop_front();
	}
	return ret;
}

bool LuaServer::executeDelayedScripts(AsyncJobList& asyncJobList, bool sync)
{
	bool ret = false;
	{
		ScopedLock sl(m_delayedWriteMutex);
		while (!m_delayedPublish.empty())
		{
			asyncJobList.push_back(LuaServer::AsyncJob());
			EventQueue& delayedPublish = asyncJobList.back().delayedPublish;
			if (m_delayedPublish.size() < 2000)
				delayedPublish.swap(m_delayedPublish);
			else
			{
				EventQueue::iterator ii = m_delayedPublish.begin();
				std::advance(ii, 2000);
				delayedPublish.splice(delayedPublish.end(), m_delayedPublish, m_delayedPublish.begin(), ii);
			}
		}
	}
	for (AsyncJobList::iterator ii = asyncJobList.begin(); ii != asyncJobList.end(); ++ii)
	{
		ii->status = std::async(&LuaServer::asyncPush, this, ii);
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

	return OPC_OK;
}

unsigned __int64 LuaServer::filetimeToTimetMs(const FILETIME& ft)
{
	ULARGE_INTEGER ull;
	ull.LowPart = ft.dwLowDateTime;
	ull.HighPart = ft.dwHighDateTime;

	return ull.QuadPart / 10000ULL - 11644473600000ULL;
}

unsigned __int64 OPCInfo::getTimestamp()
{
	if (timestamp == 0)
		timestamp = LuaServer::filetimeToTimetMs(fTime);
	return timestamp;
}
}}