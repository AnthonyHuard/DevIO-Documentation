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
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "EventConnect.h"
#include "Interface.h"
#include "ActionConnect.h"
#include "ActionDisconnect.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace CognexIE {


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
			m_connectRequest->sHeader.aucChannelInterface,
			m_connectRequest->sHeader.aucChannelAddress,
			m_connectRequest->sEquipment[0].aucAddress,
			m_connectRequest->sEquipment[0].aucEquipmentCallAddress);

	if ((Interface::global().checkCallAddress() || m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX) &&
			m_connectRequest->sEquipment[0].aucEquipmentCallAddress[0] == '\0')
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) doesn't have a call address")
			% equipmentId;

		return;
	}


	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventConnect for Equipment(%s)")
			% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );

	if(equipment->setEquipmentParameters(m_connectRequest) )
		equipment->startAction( new ActionConnect(*equipment, m_connectRequest) );
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment Parameters Error for Equipment(%s) <%s>")
		% equipmentId
		% (PSTR)m_connectRequest->sEquipment[0].aucParameters;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	}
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
			m_connectRequest->sHeader.aucChannelInterface,
			m_connectRequest->sHeader.aucChannelAddress,
			m_connectRequest->sEquipment[0].aucAddress,
			m_connectRequest->sEquipment[0].aucEquipmentCallAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventDisconnect for Equipment(%s)")
			% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n Equipment(%s) already disconnected" )
			% equipmentId;
		clean();
		return;
	}

	equipment->startAction( new ActionDisconnect(*equipment, m_connectRequest) );
}
} }
