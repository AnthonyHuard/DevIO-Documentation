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

#include "EventWriteVar.h"
#include "Property.h"
#include "ThingworxServer.h"

#include <twOSPort.h>
#include <twApi.h>

namespace DevIO { namespace Thingworx {

EventWriteVar::EventWriteVar(Property::Ptr prop, OPCINFOVAR& sInfoVar, const std::shared_ptr<BYTE[]> &m)
	: m_value(sInfoVar.Valeur), m_time(sInfoVar.fTime), m_state(sInfoVar.usEtat)
	, m_arrayMemory(m)
	, m_property(prop)
{
}

EventWriteVar::EventWriteVar(Property::Ptr prop, jsoncons::json& obj)
	: m_property(prop)
{
	jsoncons::json_options options;
	options.precision(8);
	obj.dump(m_jsonValue, options);
}

void EventWriteVar::clean()
{
}

void EventWriteVar::process()
{
	if (m_jsonValue.empty())
		m_property->set(m_value, m_time, m_state, m_arrayMemory);
	else
		m_property->set(m_jsonValue, TW_JSON);
}

void EventWriteVar::process(jsoncons::json& obj)
{
	jsoncons::json value;
	if (Property::dataRead(value, m_property->iFormat, m_value))
		if (!m_property->alias().empty())
			obj[m_property->alias()] = value;
}

} }
