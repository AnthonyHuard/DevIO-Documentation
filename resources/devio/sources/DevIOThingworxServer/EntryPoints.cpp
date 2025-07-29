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

#include "ThingworxServer.h"

using namespace DevIO::Thingworx;

static std::shared_ptr<ThingworxServer> g_ThingworxServer;

INTERFSERVOPC int OPCInitServer(OPCINIT sInit)
{
	g_ThingworxServer = std::make_shared<ThingworxServer>();
	return g_ThingworxServer->initServer(sInit);
}

INTERFSERVOPC int OPCStartServer()
{
	return ThingworxServer::global().startServer();
}

INTERFSERVOPC int OPCStopServer()
{
	return ThingworxServer::global().stopServer();
}

INTERFSERVOPC int OPCRemoveVar(OPCINFOVAR sInfoVar)
{
	return ThingworxServer::global().removeVar(sInfoVar);
}

INTERFSERVOPC int OPCCreateVar(OPCINFOVAR sInfoVar, PULONG pulIndInfoVar)
{
	if (pulIndInfoVar == 0)
		return ThingworxServer::global().endCreateVars();
	return ThingworxServer::global().createVar(sInfoVar, *pulIndInfoVar);
}

INTERFSERVOPC int OPCWriteVar(OPCINFOVAR sInfoVar, ULONG ulIndice)
{
//	DATETIME before = twGetSystemTime(TRUE);
	DATETIME ts = ((*(DATETIME*)&sInfoVar.fTime) - 116444736000000000) / 10000; // t en 100-ns depuis 1/1/1601, ts en ms depuis 1/1/1970
//	std::ostringstream oss;
//	oss << "xxxWriteVar <" << sInfoVar.aucNomVar << "> : " << ts << " - " << before << " / " << (before - ts);
//	twLog(TW_ERROR, oss.str().c_str());

	return ThingworxServer::global().writeVar(sInfoVar, ulIndice);
}

INTERFSERVOPC int OPCWriteBloc(BOOL end, PCHAR pszEquipmentName, PCHAR pszBlocName)
{
	return ThingworxServer::global().writeBloc(end, pszEquipmentName, pszBlocName);
}