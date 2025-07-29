//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 )
#endif

#include "EventConnect.h"
#include "Equipment.h"
#include "ActionConnect.h"

#include "UtwXIP.hpp"

EventConnect::EventConnect(AutoRequest<DEVIOIEDLLCNX> request, HANDLE e, PUSHORT pError)
:	m_request( request )
,	m_event(e)
,	m_pError(pError)
{
}

void EventConnect::clean()
{
}

void EventConnect::process()
{
	EquipmentId id( (char*)m_request->psEqCnx->sHeader.aucChannelAddress, (char*)m_request->psEqCnx->sEquipment[0].aucEquipmentCallAddress, m_request->ulSocket );
	EquipmentInListPtr equipment = UtwXIP::global()->equipments.findOrCreate( id );
	equipment->startAction( new ActionConnect( *equipment, m_request, m_event, m_pError ) );
}
