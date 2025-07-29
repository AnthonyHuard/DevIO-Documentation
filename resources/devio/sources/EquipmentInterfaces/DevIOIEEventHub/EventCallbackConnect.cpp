//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "EventCallbackConnect.h"

namespace DevIO { namespace EventHubIE{
// class EventCallbackConnect
EventCallbackConnect::EventCallbackConnect(Equipment & equipment, bool codeResult)
	: m_equipment(equipment)
	, m_codeResult(codeResult)
{
}

void EventCallbackConnect::clean()
{
}

void EventCallbackConnect::process()
{
	m_equipment.processEvent(*this);
}
}}