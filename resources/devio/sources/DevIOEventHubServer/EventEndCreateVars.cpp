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

#include "EventEndCreateVars.h"
#include "EventHubServer.h"

namespace DevIO { namespace EventHubServer {

EventEndCreateVars::EventEndCreateVars()
{
}

void EventEndCreateVars::clean()
{
}

void EventEndCreateVars::process()
{
	EventHubServer::global().registerNewEquipments();
}

}}