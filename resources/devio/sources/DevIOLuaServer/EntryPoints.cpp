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

#include "LuaServer.h"

#include <boost/shared_ptr.hpp>

using namespace DevIO::LuaServer;

static boost::shared_ptr<LuaServer> g_LuaServer;

INTERFSERVOPC int OPCInitServer(OPCINIT sInit)
{
	g_LuaServer.reset(new LuaServer);
	return g_LuaServer->initServer(sInit);
}

INTERFSERVOPC int OPCStartServer()
{
	return LuaServer::global().startServer();
}

INTERFSERVOPC int OPCStopServer()
{
	return LuaServer::global().stopServer();
}

INTERFSERVOPC int OPCRemoveVar(OPCINFOVAR sInfoVar)
{
	return LuaServer::global().removeVar(sInfoVar);
}

INTERFSERVOPC int OPCCreateVar(OPCINFOVAR sInfoVar, PULONG pulIndInfoVar)
{
	if (pulIndInfoVar == 0)
		return LuaServer::global().endCreateVars();
	return LuaServer::global().createVar(sInfoVar, *pulIndInfoVar);
}

INTERFSERVOPC int OPCWriteVar(OPCINFOVAR sInfoVar, ULONG ulIndice)
{
	return LuaServer::global().writeVar(sInfoVar, ulIndice);
}

INTERFSERVOPC int OPCWriteBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	return LuaServer::global().writeBloc(end, pszEquipmentName, pszBlocName);
}