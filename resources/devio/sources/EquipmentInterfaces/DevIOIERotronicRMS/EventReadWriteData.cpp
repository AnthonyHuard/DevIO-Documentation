//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 4251)
#endif

#include "stdafx.h"
#include "EventReadWriteData.h"
#include "Interface.h"
#include "ActionReadData.h"
#include "ActionWriteData.h"

namespace DevIO { namespace rotronicRMSIE {

EventReadWriteData::EventReadWriteData(DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: m_readWriteRequest( readWriteRequest )
{
}
void EventReadWriteData::clean()
{
}
void EventReadWriteData::process()
{
	EquipmentId equipmentId(m_readWriteRequest->aucEquipmentAddress);

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		return;
	}

	switch ( m_readWriteRequest.rid() )
	{
		case DEVIO_RID_READ:
			equipment->startAction( new ActionReadData(*equipment, m_readWriteRequest) );
			break;

		case DEVIO_RID_WRITE:
			equipment->startAction( new ActionWriteData(*equipment, m_readWriteRequest) );
			break;

		default:
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Unsupported request for equipment %s" ) % equipmentId;
	}
}
}}