//-----------------------------------------------------------------------------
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

#ifndef _mevths_EventEndCreateVars_h
#define _mevths_EventEndCreateVars_h

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>

#include "Event.h"
#include "Data.h"

namespace DevIO {namespace EventHubServer {

	class EventEndCreateVars : public Event
	{
		public:
			EventEndCreateVars();
			virtual void clean();
			virtual void process();
	};

}}

#endif // _mevths_EventEndCreateVars_h

