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

#ifndef _tw_EventEndCreateVars_h
#define _tw_EventEndCreateVars_h

#include <winsock2.h>

#define SERVOPC_EXPORTS
#include <DevioOPCServer.h>

#include "Event.h"
#include "Property.h"

namespace DevIO { namespace Thingworx {

class EventEndCreateVars : public Event
{
public:
	EventEndCreateVars();
	virtual void clean();
	virtual void process();

private:
	Property::Ptr m_property;
	ULONG m_index;
};

} }

#endif // _tw_EventEndCreateVars_h