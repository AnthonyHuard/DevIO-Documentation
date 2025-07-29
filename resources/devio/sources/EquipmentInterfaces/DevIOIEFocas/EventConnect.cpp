//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventConnect.h"
#include "interface.h"
#include "ActionConnect.h"
#include "ActionDisconnect.h"
#include <DevIOKitTrace.h>

namespace DevIO { namespace Focas {


//-----------------------------------------------------------------------------
// class EventConnectDisconnect
//-----------------------------------------------------------------------------
EventConnectDisconnect::EventConnectDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: m_connectRequest( connectRequest )
{
}

void EventConnectDisconnect::clean()
{
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}


//-----------------------------------------------------------------------------
// class EventConnect
//-----------------------------------------------------------------------------
EventConnect::EventConnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: EventConnectDisconnect(connectRequest)
{
}

void EventConnect::process()
{
	EquipmentId equipmentId(
		m_connectRequest->sEquipment[0].aucAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventConnect for Equipment(%s)")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );

	equipment->startAction( new ActionConnect(*equipment, m_connectRequest) );
}


//-----------------------------------------------------------------------------
// class EventDisconnect
//-----------------------------------------------------------------------------
EventDisconnect::EventDisconnect(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: EventConnectDisconnect(connectRequest)
{
}

void EventDisconnect::process()
{
	EquipmentId equipmentId(
		m_connectRequest->sEquipment[0].aucAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress
		);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventDisconnect for Equipment(%s)")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) already disconnected" ) % equipmentId;
		clean();
		return;
	}

	equipment->wantToStop();
	equipment->startAction( new ActionDisconnect(*equipment, m_connectRequest) );
}


} }
