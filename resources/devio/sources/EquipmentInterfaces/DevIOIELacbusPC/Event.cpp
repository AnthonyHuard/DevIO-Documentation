//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Event.h"
#include "Interface.h"

namespace DevIO { namespace LacbusPCIE {

void EventQuit::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventQuit");
	EventManager * evtManager = (EventManager*) m_Data;
	evtManager->quit();
}

} }
