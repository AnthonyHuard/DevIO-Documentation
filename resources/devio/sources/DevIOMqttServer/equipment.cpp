//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "Equipment.h"
#include "MqttServer.h"
#include "EventWriteVar.h"

namespace DevIO { namespace MqttServer {

Equipment::Equipment(const std::string& n, OPCINFOVAR& infoVar)
	: m_name(n)
	, m_parameters((PSZ)infoVar.aucEquipmentParameters)
	, m_address((PSZ)infoVar.aucEquipmentAddress)
{
}

void Equipment::addData(const std::string& dataName, OPCINFOVAR& sInfoVar, ULONG ulIndice, bool ignore)
{
	DataList::iterator di = m_dataList.find(dataName);
	if (di == m_dataList.end())
		di = m_dataList.insert(std::make_pair(dataName, Data::Ptr())).first;
	if (di->second.get() == 0)
		di->second.reset(new Data(sInfoVar, ulIndice, ignore));
	if (di->first != dataName)
	{
		// Changement de casse
		m_dataList.erase(di);
		auto r = m_dataList.insert(std::make_pair(dataName, new Data(sInfoVar, ulIndice, ignore)));
		di = r.first;
	}
	MqttServer::global().registerData(di->second);
	di->second->setEquipment(shared_from_this());
}

void Equipment::removeData(const std::string& dataName, OPCINFOVAR& sInfoVar)
{
	MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("removeData : remove data %1% from equipment %2%")
		% dataName
		% m_name).str());

	DataList::iterator ii = m_dataList.find(dataName);
	if (ii == m_dataList.end())
		return;

	Data::Ptr& d = m_dataList[dataName];
	MqttServer::global().unregisterData(d);
	m_dataList.erase(dataName);
}

void Equipment::registerData()
{
	for (DataList::iterator ii = m_dataList.begin(); ii != m_dataList.end(); ++ii)
	{
		ii->second->registerData();
	}
}

void Equipment::dataIgnoredRW(const std::string& model)
{
	//for (DataList::iterator ii = m_dataList.begin(); ii != m_dataList.end(); ++ii)
	//{
	//	ii->second->isIgnoredFromRead(MqttServer::global().equipmentModel(model).ignoredRead(ii->first));
	//	ii->second->isIgnoredFromWrite(MqttServer::global().equipmentModel(model).ignoredWrite(ii->first));
	//}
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
				MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("Equipment::writeData(%1%) : data not found %2%")
					% m_name % dataName).str());
		}
	}

	if (writeState)
	{
		std::string dataName = blocName + ":_State";
		MqttServer::global().logMessage(MQTTASYNC_TRACE_LEVELS(MQTTSERVER_TRACE), (boost::format("Equipment::write State(%1%) : %2%")
			% m_name % dataName).str());

		DataList::iterator ii = m_dataList.find(dataName);
		if (ii != m_dataList.end())
			ii->second->dataWrite("1", noUpdate);
		else
			MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("Equipment::writeData(%1%) : data not found %2%")
				% m_name % dataName).str());
	}
}

void Equipment::discoverEquipment(json_spirit::mObject& discoverObject)
{
	discoverData(discoverObject, false, "", "");
}

void Equipment::discoverData(json_spirit::mObject& discoverObject, bool read, const std::string& blocName, const std::string& dataName)
{
	if (m_dataList.empty())
	{
		MqttServer::global().logMessage(MQTTASYNC_TRACE_ERROR, (boost::format("Equipment::discoverData(%1%) : no data found")
			% m_name).str());
		return;
	}

	std::map<std::string, json_spirit::mArray> discoverdata;
	for (DataList::iterator ii = m_dataList.begin(); ii != m_dataList.end(); ++ii)
	{
		// the block name or data name is required for a read action
		if (read && !dataName.empty() && ii->second->dataName() != dataName)
			continue;

		if (read && ii->second->blocName() != blocName)
			continue;

		ii->second->writeDiscoverArray(discoverdata);
	}

	for (auto it = discoverdata.begin(); it != discoverdata.end(); it++)
	{
		discoverObject[it->first] = it->second;
	}
}

void Equipment::registerEquipment()
{
	m_registerModel = MqttServer::global().selectModel("registerEqt", m_name, m_parameters);
	m_unregisterModel = MqttServer::global().selectModel("unregisterEqt", m_name, m_parameters);
	m_dataModel = MqttServer::global().selectModel("data", m_name, m_parameters);

	if (m_registerModel.get() == nullptr)
		return;
	Event::Ptr evnt(new EventWriteVar(m_registerModel, shared_from_this()));
	MqttServer::global().queueDelayedPublish(evnt);
}

void Equipment::unregisterEquipment()
{
	if (m_unregisterModel.get() == nullptr)
		return;
	Event::Ptr evnt(new EventWriteVar(m_unregisterModel, shared_from_this()));
	MqttServer::global().queueDelayedPublish(evnt);
}

} }
