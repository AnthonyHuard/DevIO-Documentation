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

#include "EventDisconnect.h"
#include "Equipment.h"
#include "ActionDisconnect.h"

#include "UtwXIP.hpp"

EventDisconnect::EventDisconnect(AutoRequest<DEVIOIEDLLCNX> request, HANDLE e, PUSHORT pError)
:	m_request( request )
,	m_event(e)
,	m_pError(pError)
{
}

void EventDisconnect::clean()
{
}

void EventDisconnect::process()
{
	EquipmentId id( (char*)m_request->psEqCnx->sEquipment[0].aucAddress, (char*)m_request->psEqCnx->sEquipment[0].aucEquipmentCallAddress, m_request->ulSocket );

	EquipmentAutoErasePtr equipment = UtwXIP::global()->equipments.find( id );
	if ( !equipment )
	{
		*m_pError = DEVIO_NO_OK;
		SetEvent( m_event );
		return;
	}

	equipment->startAction( new ActionDisconnect( *equipment, m_request, m_event, m_pError ) );
}
