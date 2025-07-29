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
   #pragma warning( disable : 4275 4786 4251 4503 )
#endif

#include "EventReadHistorical.h"
#include "Interface.h"
#include "ActionReadHistorical.h"
#include "DevIOKitTrace.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace SevbusIE {


EventReadHistorical::EventReadHistorical(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	: m_historicalRequest( historicalRequest )
{
}

void EventReadHistorical::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

void EventReadHistorical::process()
{
	EquipmentId equipmentId(
		m_historicalRequest->sHeader.aucChannelInterface,
		m_historicalRequest->sHeader.aucChannelAddress,
		m_historicalRequest->aucEquipmentAddress );

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}

	if (equipment->noCommunication())
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\n Equipment(%s) connected with no communication. Ignoring event" ) % equipmentId;
		return;
	}

	equipment->startAction( new ActionReadHistorical(*equipment, m_historicalRequest) );
}

void EventReadHistorical::setState(USHORT usState)
{
	m_historicalRequest->usState = usState;
	m_historicalRequest->sTime = DevIOTime::now();
}


} }
