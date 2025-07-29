//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------


#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "ActionDisconnect.h"
#include "EventTimerEquipment.h"
#include "Equipments.h"
#include "DevIOKitTrace.h"


namespace DevIO { namespace IESMS {

EventTimerEquipment::EventTimerEquipment( const EquipmentId & aId, const DevIOTimerEvent & timerEvent, EventKind kind)
	: DevIOTimerEvent( timerEvent )
	, id( aId )
	, m_kind(kind)
{
}

void EventTimerEquipment::process()
{

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventTimerEquipment for Equipment(%s): kind %u") % id % m_kind;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( reinterpret_cast<const unsigned char *>(id.equipmentAddress.c_str()) );

	if ( equipment )
	{
		equipment->processEvent( *this );
	}
}		

} }
