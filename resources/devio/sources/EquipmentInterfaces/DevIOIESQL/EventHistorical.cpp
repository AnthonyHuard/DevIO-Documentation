//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017 					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
 #pragma warning( disable : 4786 4275 4251)
#endif


#include "DevioIdParameters.h"
#include "DevIOKitTrace.h"
#include "EventHistorical.h"
#include "ActionHistorical.h"
#include "Equipments.h"
#include "Interface.h"
namespace DevIO { namespace IESQL {


//-----------------------------------------------------------------------------
// class EventHistorical
//-----------------------------------------------------------------------------
 EventHistorical::EventHistorical(DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest)
	:m_historicalRequest( historicalRequest )
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nEventHistorical::EventHistorical" );
}

VOID EventHistorical::clean()
{
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nEventHistorical::clean" );
	m_historicalRequest->usState = DEVIO_EQUIPMENT_DISCONNECTION;
	DevIOGetTime( &m_historicalRequest->sTime );
}

void EventHistorical::process()
{
	EquipmentId equipmentId(m_historicalRequest->aucEquipmentAddress);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Processing EventConnect for Equipment(%s)")
		% equipmentId;


	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId);

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) Error" ) % equipmentId;
		return;
	}
		
		equipment->startAction( new ActionHistorical(*equipment, m_historicalRequest) );

}

}}