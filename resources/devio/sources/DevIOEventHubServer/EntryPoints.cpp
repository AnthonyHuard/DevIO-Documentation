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

#include "EventHubServer.h"
#include <boost/shared_ptr.hpp>

using namespace DevIO::EventHubServer;

static boost::shared_ptr<EventHubServer> g_EventHubServer;

INTERFSERVOPC int OPCInitServer(OPCINIT sInit)
{
	g_EventHubServer.reset(new EventHubServer);
	return g_EventHubServer->initServer(sInit);
}

INTERFSERVOPC int OPCStartServer()
{
	return EventHubServer::global().startServer();
}

INTERFSERVOPC int OPCStopServer()
{
	return EventHubServer::global().stopServer();
}

INTERFSERVOPC int OPCRemoveVar(OPCINFOVAR sInfoVar)
{
	return EventHubServer::global().removeVar(sInfoVar);
}

INTERFSERVOPC int OPCCreateVar(OPCINFOVAR sInfoVar, PULONG pulIndInfoVar)
{
	if (pulIndInfoVar == 0)
		return EventHubServer::global().endCreateVars();
	return EventHubServer::global().createVar(sInfoVar, *pulIndInfoVar);
}

INTERFSERVOPC int OPCWriteVar(OPCINFOVAR sInfoVar, ULONG ulIndice)
{
	return EventHubServer::global().writeVar(sInfoVar, ulIndice);
}

INTERFSERVOPC int OPCWriteBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	return EventHubServer::global().writeBloc(end, pszEquipmentName, pszBlocName);
}