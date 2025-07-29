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

#include "Equipment.h"
#include "LuaServer.h"
#include "EventWriteVar.h"

namespace DevIO { namespace LuaServer {

Equipment::Equipment(const std::string& n, OPCINFOVAR& infoVar)
	: m_name(n)
	, m_parameters((PSZ)infoVar.aucEquipmentParameters)
	, m_address((PSZ)infoVar.aucEquipmentAddress)
{
}

void Equipment::addData(std::vector<std::shared_ptr<ScriptConfig>> scripts, const std::string& dataName, OPCINFOVAR& sInfoVar, ULONG ulIndice, bool ignore)
{
	Data::Ptr d(new Data(sInfoVar, ulIndice, ignore));
	LuaServer::global().registerData(d);
	m_dataList[dataName] = d;
	d->setEquipment(shared_from_this());
	d->setScripts(scripts);
}

void Equipment::removeData(const std::string& dataName, OPCINFOVAR& sInfoVar)
{
	DataList::iterator ii = m_dataList.find(dataName);
	if (ii == m_dataList.end())
		return;

	Data::Ptr& d = m_dataList[dataName];
	m_dataList.erase(dataName);
}

void Equipment::registerData()
{
	for (DataList::iterator ii = m_dataList.begin(); ii != m_dataList.end(); ++ii)
	{
		ii->second->registerData();
	}
}

Data::Ptr Equipment::getData(const std::string& dataName)
{
	Data::Ptr data;
	auto match = std::find_if(m_dataList.begin(), m_dataList.end(), [&](std::pair<std::string, Data::Ptr>const& d) {
		boost::regex name(d.first);
		return boost::regex_match(dataName, name);
	});

	if (match != m_dataList.end())
	{
		std::pair<std::string, Data::Ptr> d = *match;
		data = d.second;
	}

	return data;
}

void Equipment::writeData(json_spirit::mArray& dataArray, const std::string& blocName, bool writeState, bool noUpdate)
{
	for (auto entry : dataArray)
	{
		if (entry.type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObject = entry.get_obj();
			// get dataName & dataValue
			json_spirit::mObject::iterator it = dataObject.begin();
			std::string dataName, dataValue;
			for (auto it : dataObject)
			{
				if ((it.second.type() == json_spirit::Value_type::str_type) && it.first == "dataName")
					dataName = it.second.get_str();
				else if (it.first == "dataValue")
				{
					if (it.second.type() == json_spirit::str_type)
						dataValue = it.second.get_str();
					else
						dataValue = json_spirit::write_string(it.second);
				}
			}

			DataList::iterator ii = m_dataList.find(dataName);
			if (ii != m_dataList.end())
				ii->second->dataWrite(dataValue, noUpdate);
			else
				LuaServer::global().log_function((boost::format("Equipment::writeData(%1%) : data not found %2%")
					% m_name % dataName).str());
		}
	}

	if (writeState)
	{
		std::string dataName = blocName + ":_State";
		LuaServer::global().log_function((boost::format("Equipment::write State(%1%) : %2%")
			% m_name % dataName).str());

		DataList::iterator ii = m_dataList.find(dataName);
		if (ii != m_dataList.end())
			ii->second->dataWrite("1", noUpdate);
		else
			LuaServer::global().log_function((boost::format("Equipment::writeData(%1%) : data not found %2%")
				% m_name % dataName).str());
	}
}

}}
