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

#include "EventWriteVar.h"
#include "IoTHubServer.h"

namespace DevIO { namespace IoTHubServer {

EventWriteVar::EventWriteVar(ModelConfig::Ptr model, Data::Ptr prop, OPCINFOVAR& sInfoVar, const boost::shared_array<BYTE> &m)
	: m_value(sInfoVar.Valeur)
	, m_time(sInfoVar.fTime)
	, m_state(sInfoVar.usEtat)
	, m_arrayMemory(m)
	, m_data(prop)
	, m_model(model)
	, m_typeRecord(sInfoVar.usTypeRecord)
	, m_histoValue(sInfoVar.bHistoValue)
	, m_isHisto(sInfoVar.bHisto)
	, m_messageId(0)
{
}

EventWriteVar::EventWriteVar(ModelConfig::Ptr model, Equipment::Ptr e)
	: m_model(model)
	, m_equipment(e)
	, m_state(DEVIO_OK)
	, m_typeRecord(HISTO_RECORD_TYPE_MAX)
	, m_histoValue(FALSE)
	, m_messageId(0)
{
	memset(&m_value, 0, sizeof m_value);
	GetSystemTimeAsFileTime(&m_time);
}

void EventWriteVar::clean()
{
}

void EventWriteVar::process()
{
	if (m_data.get() != nullptr)
		m_data->set(m_value, m_time, m_state, m_arrayMemory, m_typeRecord, m_histoValue, m_isHisto);
}

}}