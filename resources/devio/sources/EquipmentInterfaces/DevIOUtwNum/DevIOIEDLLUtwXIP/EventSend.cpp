//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 )
#endif

#include "EventSend.h"
#include "ActionSend.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"

#include "UtwXIP.hpp"

EventSend::EventSend(AutoRequest<DEVIOIEDLLSENDRECEIVE> request)
:	m_request( request )
{
}

void EventSend::clean()
{
}

void EventSend::process()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n EventSend::process" );
	EquipmentId equipmentId((char *)m_request->aucChannelAddress, (char *)m_request->aucEquipmentCallAddress, m_request->ulControlFlag);
	EquipmentAutoErasePtr equipment = UtwXIP::global()->equipments.find(equipmentId);

	if (equipment)
		equipment->startAction( new ActionSend( *equipment, m_request ) );
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) not connected")
			% equipmentId;
	}
}

void EventQuit::process()
{
}
