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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "EventHistorical.h"
#include "Interface.h"
#include "ActionHistorical.h"

namespace DevIO { namespace MCXIE
{

EventHistorical::EventHistorical(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: m_historicalRequest( historicalRequest )
{
}

void EventHistorical::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

void EventHistorical::process()
{
	EquipmentId equipmentId(m_historicalRequest->aucEquipmentAddress);

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}

	equipment->startAction( new ActionHistorical(*equipment, m_historicalRequest) );
}

void EventHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
}


} }
