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
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "ActionTimer.h"
#include "SiaServer.h"

namespace DevIO { namespace SiaServer {

ActionTimer::ActionTimer(ULONG wait)
	: Action()
	, m_wait(wait)
{
}

void ActionTimer::clean()
{
	Action::clean();
	SiaServer::global().stopTimer();
}

Action::Result ActionTimer::start()
{
	SiaServer::global().startTimer(m_wait);
	return StillActive;
}

Action::Result ActionTimer::processEvent(const EventTimer & event)
{
	SiaServer::global().stopTimer();
	return Completed;
}
}}


