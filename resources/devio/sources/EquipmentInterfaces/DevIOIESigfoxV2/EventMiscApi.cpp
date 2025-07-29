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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "EventMiscApi.h"
#include "Interface.h"
#include "ActionMiscApi.h"

namespace DevIO { namespace SigFoxIE {


//-----------------------------------------------------------------------------
// class EventCallBack
//-----------------------------------------------------------------------------
EventMiscApi::EventMiscApi()
{
}

void EventMiscApi::process()
{
	EquipmentId equipmentId("MISC API");
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventMiscApi");
	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );
	equipment->startAction( new ActionMiscApi(*equipment) );
}
} }