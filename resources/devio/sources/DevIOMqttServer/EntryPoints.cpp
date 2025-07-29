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

#include "MqttServer.h"

#include <boost/shared_ptr.hpp>

using namespace DevIO::MqttServer;

static boost::shared_ptr<MqttServer> g_MqttServer;

INTERFSERVOPC int OPCInitServer(OPCINIT sInit)
{
	g_MqttServer.reset(new MqttServer);
	return g_MqttServer->initServer(sInit);
}

INTERFSERVOPC int OPCStartServer()
{
	return MqttServer::global().startServer();
}

INTERFSERVOPC int OPCStopServer()
{
	return MqttServer::global().stopServer();
}

INTERFSERVOPC int OPCRemoveVar(OPCINFOVAR sInfoVar)
{
	return MqttServer::global().removeVar(sInfoVar);
}

INTERFSERVOPC int OPCCreateVar(OPCINFOVAR sInfoVar, PULONG pulIndInfoVar)
{
	if (pulIndInfoVar == 0)
		return MqttServer::global().endCreateVars();
	return MqttServer::global().createVar(sInfoVar, *pulIndInfoVar);
}

INTERFSERVOPC int OPCWriteVar(OPCINFOVAR sInfoVar, ULONG ulIndice)
{
	return MqttServer::global().writeVar(sInfoVar, ulIndice);
}

INTERFSERVOPC int OPCWriteBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	return MqttServer::global().writeBloc(end, pszEquipmentName, pszBlocName);
}