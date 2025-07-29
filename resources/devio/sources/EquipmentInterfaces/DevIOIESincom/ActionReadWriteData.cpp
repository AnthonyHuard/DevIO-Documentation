//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "ActionReadWriteData.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIoKitTime.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace Sincom {

ActionReadWriteData::ActionReadWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionRpc( equipment )
	, m_readWriteRequest( readWriteRequest )
{
}

void ActionReadWriteData::clean()
{
	Action::clean();

	setAllDataState( m_equipment.connected() ? DEVIO_NO_OK : DEVIO_EQUIPMENT_DISCONNECTION );
}

bool ActionReadWriteData::setup()
{
	return true;
}

void ActionReadWriteData::setAllDataState(USHORT usState)
{
	DevIOTime now = DevIOTime::now();

	for ( USHORT usDataIndex = 0; usDataIndex < m_readWriteRequest->usNumberOfData; usDataIndex++ )
	{
		m_readWriteRequest->sObject[usDataIndex].usState = usState;
		m_readWriteRequest->sObject[usDataIndex].sTime = now;
	}
}

Action::Result ActionReadWriteData::processEvent(const EventTimerEquipment & event)
{
	reportDisconnect();

	setAllDataState( DEVIO_MAX_ECHANGES );

	return Failed;
}

void ActionReadWriteData::reportDisconnect()
{
	DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) disconnected" ) % m_equipment.id;

	m_equipment.wantToStop();

	DevIOReqUnsollicitedCall(	(PSZ)Interface::global().serverName().c_str(),
								DEVIO_RID_UNSOLLICITED_DISCONNECTION, 
								"",
								"",
								(PSZ)m_equipment.id.equipmentAddress.c_str(),
								"" );
	setAllDataState( DEVIO_NO_OK );
}

} }
