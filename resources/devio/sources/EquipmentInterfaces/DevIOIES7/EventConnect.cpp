//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "EventConnect.h"
#include "Interface.h"

namespace DevIO { namespace S7IE {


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

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Processing EventConnect for Equipment(%s)")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) Error" ) % equipmentId;
		return;
	}

	if(	equipment->setEquipmentParameters(m_connectRequest.data()) )
		equipment->connect(m_connectRequest.data());
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment Parameters Error for Equipment(%s)")
		% equipmentId;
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

	equipment->disconnect();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

}}