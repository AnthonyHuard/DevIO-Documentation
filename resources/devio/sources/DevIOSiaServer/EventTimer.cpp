//-----------------------------------------------------------------------------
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

#ifdef _MSC_VER
#pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "SiaServer.h"
#include "EventTimer.h"

namespace DevIO { namespace SiaServer {

EventTimer::EventTimer(const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent(timerEvent)
{
}

void EventTimer::process()
{
	SiaServer::global().processEvent(*this);
}
}}