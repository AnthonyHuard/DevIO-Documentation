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

#pragma warning(disable: 4945)

#include "Equipment.h"
#include "EventWriteVar.h"
#include "EventHubServer.h"

namespace DevIO { namespace EventHubServer {

Equipment::Equipment(const std::string& n, OPCINFOVAR& infoVar)
	: m_name(n)
	, m_parameters((PSZ)infoVar.aucEquipmentParameters)
	, m_address((PSZ)infoVar.aucEquipmentAddress)
{
}

void Equipment::addData(const std::string& dataName, OPCINFOVAR& sInfoVar, ULONG ulIndice, bool ignore)
{
	Data::Ptr& d = m_dataList[dataName];
	if (d.get() == 0)
	{
		d.reset(new Data(sInfoVar, ulIndice, ignore));
		EventHubServer::global().registerData(d);
		d->setEquipment(shared_from_this());
	}
}

void Equipment::removeData(const std::string& dataName, OPCINFOVAR& sInfoVar)
{
	DataList::iterator ii = m_dataList.find(dataName);
	if (ii == m_dataList.end())
		return;

	Data::Ptr& d = m_dataList[dataName];
	EventHubServer::global().unRegisterData(d);
	m_dataList.erase(dataName);
}

void Equipment::registerData()
{
	for (DataList::iterator ii = m_dataList.begin(); ii != m_dataList.end(); ++ii)
	{
		ii->second->registerData();
	}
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
		}
	}

	if (writeState)
	{
		std::string dataName = blocName + ":" /* "REMOTE" */ "_State";
	
		DataList::iterator ii = m_dataList.find(dataName);
		if (ii != m_dataList.end())
			ii->second->dataWrite("1", noUpdate);
	}
}

void Equipment::registerEquipment()
{
	m_registerModel = EventHubServer::global().selectModel("registerEqt", m_name, m_parameters);
	m_unregisterModel = EventHubServer::global().selectModel("unregisterEqt", m_name, m_parameters);
	m_dataModel = EventHubServer::global().selectModel("data", m_name, m_parameters);

	m_storage = EventHubServer::global().selectStorage(m_name);
}

void Equipment::sendRegisterMessage()
{
	if (m_registerModel.get() == nullptr)
		return;
	Event::Ptr evnt(new EventWriteVar(m_registerModel, shared_from_this()));
	EventHubServer::global().queueDelayedPublish(evnt);
}

void Equipment::unregisterEquipment()
{
	if (m_unregisterModel.get() == nullptr)
		return;
	Event::Ptr evnt(new EventWriteVar(m_unregisterModel, shared_from_this()));
	EventHubServer::global().queueDelayedPublish(evnt);
}

void Equipment::registerEventProcessorHost(EventProcessorHost^ eventHubProcessorHost)
{
	m_eventProcessorHost = eventHubProcessorHost;
}

void Equipment::unregisterEventProcessorHost()
{
	if (static_cast<EventProcessorHost^>(m_eventProcessorHost) == nullptr)
		return;

	EventHubServer::global().logMessage((boost::format("unregisterEventProcessorHost : unregister EventProcessorHost for equippment %1% ")
		% m_name).str());
	m_eventProcessorHost->UnregisterEventProcessorAsync();
}
}}

