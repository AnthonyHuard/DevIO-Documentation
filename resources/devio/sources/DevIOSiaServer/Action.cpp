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
#pragma warning( disable : 4786 4275 4503 )
#endif

#include "Action.h"
#include "Equipment.h"

namespace DevIO { namespace SiaServer {
// class Action
Action::Action()
{
}

Action::~Action()
{
}

Action::Result Action::doStart()
{
	return start();
}

void Action::cleanRecursively()
{
	clean();
}
}}