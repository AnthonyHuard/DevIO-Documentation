//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#pragma warning( disable: 4786 4275 4251 )

#include "EventTimer.h"
#include "Equipments.h"
#include "UtwXIP.hpp"

EventTimer::EventTimer( const std::string &channelAddress, const std::string &callAddress, ULONG s, UCHAR mid )
	: m_channelAddress( channelAddress )
	, m_callAddress( callAddress )
	, m_socket( s )
	, m_mid( mid )
{
}

void EventTimer::clean()
{
}

void EventTimer::process()
{
	EquipmentId equipmentId( m_channelAddress.c_str(), m_callAddress.c_str(), m_socket );
	EquipmentInListPtr equipment = UtwXIP::global()->equipments.find( equipmentId );
	if ( !equipment.get() )
	{
		equipmentId.socket = 0;
		equipment = UtwXIP::global()->equipments.find( equipmentId );
	}
	if ( !equipment.get() )
	{
		equipmentId.socket = m_socket;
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
		equipment->processEvent( *this );
	}
}
