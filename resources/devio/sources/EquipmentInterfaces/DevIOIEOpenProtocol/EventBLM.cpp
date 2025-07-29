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
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "EventBLM.h"
#include "Interface.h"
#include "Equipments.h"


#include <DevIOKitTrace.h>

namespace DevIO { namespace IEOpenProtocol {

EventBLM::EventBLM(EquipmentId const& id, int d, bool c)
	: kind(Connection)
	, connected( c )
	, equipmentId(id)
	, torqueValue(0.)
	, angleValue(0.)
	, deviceId(d)
{
}

EventBLM::EventBLM(EquipmentId const& id, int d, unsigned int ti, float t, float a)
	: kind(Streaming)
	, connected(true)
	, equipmentId(id)
	, timeValue(ti)
	, torqueValue(t)
	, angleValue(a)
	, deviceId(d)
{
}

void EventBLM::process()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nEquipment (%s) Processing EventBLM (%s%s)")
		% equipmentId
		% (kind == Streaming ? "Streaming" : "Connection: ")
		% (kind == Streaming ? "" : connected ? "true" : "false")
		;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\nEquipment (%s) not connected (EventBLM)" ) % equipmentId;
		return;
	}
		
	equipment->processEvent( *this, false );
}

void EventBLM::trace()
{
}

}}
