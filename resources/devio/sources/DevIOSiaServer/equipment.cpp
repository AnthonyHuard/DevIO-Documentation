//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "Equipment.h"
#include "SiaServer.h"
#include "EventWriteVar.h"

namespace DevIO { namespace SiaServer {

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
		d.reset(new Data(sInfoVar, ulIndice, ignore));
	SiaServer::global().registerData(d);
	d->setEquipment(shared_from_this());
	d->registerData();
}

void Equipment::removeData(const std::string& dataName, OPCINFOVAR& sInfoVar)
{
	DataList::iterator ii = m_dataList.find(dataName);
	if (ii == m_dataList.end())
		return;

	m_dataList.erase(dataName);
}

void Equipment::registerData()
{
	for (DataList::iterator ii = m_dataList.begin(); ii != m_dataList.end(); ++ii)
	{
		ii->second->registerData();
	}
}

void Equipment::registerEquipment()
{
	m_dataModel = SiaServer::global().selectModel("data", m_name);
}

void Equipment::unregisterEquipment()
{
}
}}
