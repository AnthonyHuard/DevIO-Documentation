//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "Interface.h"
#include "EventConnect.h"
#include "ActionConnect.h"
#include "ActionDisconnect.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace IESQL {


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
	EquipmentId equipmentId(m_connectRequest->sEquipment[0].aucAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventConnect for Equipment(%s)")
		% equipmentId;


	EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId);

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) Error" ) % equipmentId;
		return;
	}

	if(	equipment->setEquipmentParameters(m_connectRequest.data()) )
	{

		if( equipment->getAddress() == "??" || equipment->getAddress() == "?" ) //MODEL Equipement
			return;

		equipment->startAction( new ActionConnect(*equipment, m_connectRequest) );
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
	EquipmentId equipmentId(m_connectRequest->sEquipment[0].aucAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventConnect for Equipment(%s)")
		% equipmentId;


	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId);

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) Error" ) % equipmentId;
		return;
	}

	equipment->startAction( new ActionDisconnect(*equipment, m_connectRequest) );
}

}}
