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

#include "IoTHubServer.h"
#include <boost/shared_ptr.hpp>

using namespace DevIO::IoTHubServer;

static boost::shared_ptr<IoTHubServer> g_IoTHubServer;

INTERFSERVOPC int OPCInitServer(OPCINIT sInit)
{
	g_IoTHubServer.reset(new IoTHubServer);
	return g_IoTHubServer->initServer(sInit);
}

INTERFSERVOPC int OPCStartServer()
{
	return IoTHubServer::global().startServer();
}

INTERFSERVOPC int OPCStopServer()
{
	return IoTHubServer::global().stopServer();
}

INTERFSERVOPC int OPCRemoveVar(OPCINFOVAR sInfoVar)
{
	return IoTHubServer::global().removeVar(sInfoVar);
}

INTERFSERVOPC int OPCCreateVar(OPCINFOVAR sInfoVar, PULONG pulIndInfoVar)
{
	if (pulIndInfoVar == 0)
		return IoTHubServer::global().endCreateVars();
	return IoTHubServer::global().createVar(sInfoVar, *pulIndInfoVar);
}

INTERFSERVOPC int OPCWriteVar(OPCINFOVAR sInfoVar, ULONG ulIndice)
{
	return IoTHubServer::global().writeVar(sInfoVar, ulIndice);
}

INTERFSERVOPC int OPCWriteBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	return IoTHubServer::global().writeBloc(end, pszEquipmentName, pszBlocName);
}