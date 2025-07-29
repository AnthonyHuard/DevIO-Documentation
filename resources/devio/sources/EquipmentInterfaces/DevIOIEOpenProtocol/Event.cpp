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
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "Event.h"
#include "Interface.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace IEOpenProtocol {

void EventQuit::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nProcessing EventQuit");
	Interface::global().eventManager.quit();
}

} }
