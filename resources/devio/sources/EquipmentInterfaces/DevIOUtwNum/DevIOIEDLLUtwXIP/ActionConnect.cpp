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

#include "ActionConnect.h"
#include "Equipment.h"
#include "UtwXIP.hpp"
#include "DevIOKitTrace.h"


// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, AutoRequest<DEVIOIEDLLCNX> request, HANDLE e, PUSHORT pError)
	: Action( equipment )
	, m_request( request )
	, m_event( e )
	, m_pError( pError )
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();

	*m_pError = DEVIO_NO_OK;
	SetEvent( m_event );
}

Action::Result ActionConnect::start()
{
	DEVIO_SRV_EQUIPMENT &equip = m_request->psEqCnx->sEquipment[0];
	DEVIO_SRV_HEADER &header = m_request->psEqCnx->sHeader;

	equip.sStatus.iFreeCodification = (INT)DEVIO_OK;
	equip.sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;


	m_equipment.timeout = equip.ulTimeOut;
	m_equipment.maxRetry = equip.usMaxRetry;
	m_equipment.address = (char*)equip.aucAddress;
	m_equipment.parameters = (char*)equip.aucParameters;

	// l'équipement est enregistré sur ce canal 
	DevIOScreenMsg(DEVIO_SCR_BLACK,"\n XIP connection for <%s><%s> on <%s><%s> socket <%lu>", 
										equip.aucEquipmentCallAddress,
										equip.aucAddress,
										header.aucChannelInterface,
										header.aucChannelAddress,
										m_request->ulSocket );			

	m_equipment.setConnected( true );

	*m_pError = DEVIO_OK;
	SetEvent( m_event );
	return Completed;
}
