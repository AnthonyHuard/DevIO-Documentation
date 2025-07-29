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
#include "LuaServer.h"

namespace DevIO { namespace LuaServer {

EventWriteVar::EventWriteVar(std::vector<ScriptConfig::Ptr> scripts, Data::Ptr prop, OPCINFOVAR& sInfoVar, const boost::shared_array<BYTE> &m)
	: m_value(sInfoVar.Valeur)
	, m_time(sInfoVar.fTime)
	, m_state(sInfoVar.usEtat)
	, m_arrayMemory(m)
	, m_data(prop)
	, m_scripts(scripts)
{
}

void EventWriteVar::clean()
{
}

void EventWriteVar::process()
{
	if (m_data.get() != nullptr)
		m_data->set(m_value, m_time, m_state, m_arrayMemory);
}
}}