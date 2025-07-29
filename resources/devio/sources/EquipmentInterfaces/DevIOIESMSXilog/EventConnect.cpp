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
   #pragma warning( disable : 4786 4275 4251)
#endif


#include "EventConnect.h"
#include "interface.h"
#include "ActionConnect.h"
#include "ActionDisconnect.h"
#include "DevIOKitTrace.h"
#include <time.h>
#include <sstream>

namespace DevIO { namespace IESMS {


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
		m_connectRequest->sHeader.aucChannelAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress,
		m_connectRequest->sHeader.aucChannelInterface,
 		m_connectRequest->sEquipment[0].aucAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventConnect for XILOG Equipment(%s)")
		% equipmentId;

	std::string typeEquip, param=(PCSTR)m_connectRequest->sEquipment[0].aucParameters;
	
	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId);

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment XILOG (%s) Error" ) % equipmentId;
		return;
	}

	equipment->setEquipmentParameters(m_connectRequest.data());

	if( equipment->getAddress() == "?" || equipment->getAddress() == "??" ) //MODEL Equipement
		return;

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
		m_connectRequest->sHeader.aucChannelAddress,
		m_connectRequest->sEquipment[0].aucEquipmentCallAddress,
		m_connectRequest->sHeader.aucChannelInterface,
 		m_connectRequest->sEquipment[0].aucAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventDisconnect for XILOG Equipment(%s)")
		% equipmentId;

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment XILOG (%s) already disconnected" ) % equipmentId;
		clean();
		return;
	}

	equipment->wantToStop();
	equipment->startAction( new ActionDisconnect(*equipment, m_connectRequest) );
}


} }
