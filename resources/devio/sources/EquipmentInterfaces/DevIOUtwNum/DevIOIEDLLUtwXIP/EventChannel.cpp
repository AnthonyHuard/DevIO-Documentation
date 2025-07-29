//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning( disable: 4786 4275 4251 )

#include "EventChannel.h"
#include "Equipments.h"
#include "UtwXIP.hpp"

EventChannel::EventChannel(const char *s, unsigned long l, PDEVIO_SRV_SEND e)
	: m_source( s )
	, m_eventData( e )
	, m_length( l )
{
}

EventChannel::~EventChannel()
{
	if (m_eventData != 0)
		DevIOMemFree( (PCHAR)m_eventData );
}

void EventChannel::clean()
{
}

void EventChannel::process()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\n EventChannel::process" );
	EquipmentId equipmentId( (const char *)m_eventData->aucChannelAddress, (char *)m_eventData->aucEquipmentCallAddress, m_eventData->ulControlFlag );
	EquipmentInListPtr equipment = UtwXIP::global()->equipments.find( equipmentId );
	if ( !equipment.get() )
	{
		equipmentId.socket = 0;
		equipment = UtwXIP::global()->equipments.find( equipmentId );
	}
	if ( !equipment.get() )
	{
		equipmentId.socket = m_eventData->ulControlFlag;
		equipmentId.callAddress = "";
		equipment = UtwXIP::global()->equipments.find( equipmentId );
	}
	if ( !equipment.get() )
	{
		equipmentId.socket = 0;
		equipment = UtwXIP::global()->equipments.find( equipmentId );
	}
	if ( equipment.get() )
	{
		DevIOScreenMsg( DEVIO_SCR_BLACK, "\n EventChannel::process -> processEvent" );
		equipment->processEvent( *this );
	}
}
