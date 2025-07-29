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
   #pragma warning( disable : 4275 4786 4503 4251 )
#endif

#include "TBoxIE/EventConnect.h"
#include "TBoxIE/interface.h"
#include "TBoxIE/ActionConnect.h"
#include "TBoxIE/ActionDisconnect.h"

#include "DevIOKitTrace.h"

namespace DevIO { namespace TBoxIE {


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
// class EventSlaveCnx
//-----------------------------------------------------------------------------
EventSlaveCnx::EventSlaveCnx(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: EventConnectDisconnect(connectRequest)
{
}

void EventSlaveCnx::process()
{

	EquipmentId equipmentId1(m_connectRequest->sEquipment[0].aucAddress, 
							m_connectRequest->sEquipment[0].aucEquipmentCallAddress );

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventSlaveCnx for Equipment(%s)")
		% equipmentId1;

	

	
	EquipmentId equipmentId(
		m_connectRequest->sHeader.aucChannelAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress );


	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment Slave(%s) Not Found" ) % equipmentId;
		clean();
		return;
	}
	equipment->startAction( new ActionSlaveCnx(*equipment, m_connectRequest) );
}
//-----------------------------------------------------------------------------
// class EventSlaveCnx
//-----------------------------------------------------------------------------
EventSlaveDcnx::EventSlaveDcnx(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: EventConnectDisconnect(connectRequest)
{
}

void EventSlaveDcnx::process()
{

	EquipmentId equipmentId1(m_connectRequest->sEquipment[0].aucAddress, 
							m_connectRequest->sEquipment[0].aucEquipmentCallAddress );

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventSlaveDcnx for Equipment(%s)")
		% equipmentId1;

	
	EquipmentId equipmentId(
		m_connectRequest->sHeader.aucChannelAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress );


	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment Slave(%s) Not Found" ) % equipmentId;
		clean();
		return;
	}
	equipment->startAction( new ActionSlaveDcnx(*equipment, m_connectRequest) );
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
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress );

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
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress );

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventDisconnect for Equipment(%s)")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) already disconnected" ) % equipmentId;
		clean();
		return;
	}

	equipment->startAction( new ActionDisconnect(*equipment, m_connectRequest) );
}


} }
