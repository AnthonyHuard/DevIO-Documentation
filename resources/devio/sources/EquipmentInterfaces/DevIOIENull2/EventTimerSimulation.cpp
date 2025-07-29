//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "EventTimerSimulation.h"
#include "ActionDisconnect.h"
#include "Interface.h"
#include "DevIOKitTrace.h"


namespace DevIO { namespace IENull {

EventTimerSimulation::EventTimerSimulation( const EquipmentId & aId, size_t simId, const DevIOTimerEvent & timerEvent)
	: DevIOTimerEvent( timerEvent )
	, id( aId )
	, simulationId( simId )
{
}

void EventTimerSimulation::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTimerSimulation for Equipment(%s)") % id ;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( id );

	if ( equipment )
	{
		equipment->processEvent( *this );			
	}
}

} }
