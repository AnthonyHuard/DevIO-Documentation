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

#include "SiaServer.h"

#include <boost/shared_ptr.hpp>

using namespace DevIO::SiaServer;

static boost::shared_ptr<SiaServer> g_SiaServer;

INTERFSERVOPC int OPCInitServer(OPCINIT sInit)
{
	g_SiaServer.reset(new SiaServer);
	return g_SiaServer->initServer(sInit);
}

INTERFSERVOPC int OPCStartServer()
{
	return SiaServer::global().startServer();
}

INTERFSERVOPC int OPCStopServer()
{
	return SiaServer::global().stopServer();
}

INTERFSERVOPC int OPCRemoveVar(OPCINFOVAR sInfoVar)
{
	return SiaServer::global().removeVar(sInfoVar);
}

INTERFSERVOPC int OPCCreateVar(OPCINFOVAR sInfoVar, PULONG pulIndInfoVar)
{
	if (pulIndInfoVar == 0)
		return SiaServer::global().endCreateVars();
	return SiaServer::global().createVar(sInfoVar, *pulIndInfoVar);
}

INTERFSERVOPC int OPCWriteVar(OPCINFOVAR sInfoVar, ULONG ulIndice)
{
	return SiaServer::global().writeVar(sInfoVar, ulIndice);
}

INTERFSERVOPC int OPCWriteBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	return SiaServer::global().writeBloc(end, pszEquipmentName, pszBlocName);
}