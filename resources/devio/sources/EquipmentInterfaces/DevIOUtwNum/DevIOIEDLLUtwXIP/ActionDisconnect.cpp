//-----------------------------------------------------------------------------
//                                                                            |
//								  TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "ActionDisconnect.h"
#include "Equipment.h"
#include "UtwXIP.hpp"
#include "DevIOKitTrace.h"


// class ActionDisconnect
ActionDisconnect::ActionDisconnect(Equipment & equipment, AutoRequest<DEVIOIEDLLCNX> request, HANDLE e, PUSHORT pError)
	: Action( equipment )
	, m_request( request )
	, m_event( e )
	, m_pError( pError )
{
}

std::string ActionDisconnect::traceName() const
{
	return "disconnecting equipment";
}

void ActionDisconnect::clean()
{
	Action::clean();

	*m_pError = DEVIO_NO_OK;
	SetEvent( m_event );
}

Action::Result ActionDisconnect::start()
{
	DEVIO_SRV_EQUIPMENT &equip = m_request->psEqCnx->sEquipment[0];
	DEVIO_SRV_HEADER &header = m_request->psEqCnx->sHeader;

	MessageMap::iterator mi = m_equipment.messages.begin();
	while ( mi != m_equipment.messages.end() )
	{
		if ( mi->second.request )
			mi->second.request->usPDULen = 0;
		UtwXIP::global()->signalClientAndEraseMessage( m_equipment, mi++, DEVIO_EQUIPMENT_DISCONNECTION, DEVIO_DISCONNECTION );
	}
	DevIOScreenMsg( DEVIO_SCR_BLACK, "\nDisconnect equipment %s", m_equipment.address.c_str() );
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n XIP <%s> Disconnexion ",equip.aucAddress);

	m_equipment.setConnected( false );

	*m_pError = DEVIO_OK;
	SetEvent( m_event );
	return Completed;
}
