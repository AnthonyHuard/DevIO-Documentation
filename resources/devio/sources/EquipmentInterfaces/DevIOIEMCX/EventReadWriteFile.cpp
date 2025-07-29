//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "EventReadWriteFile.h"
#include "Interface.h"
#include "ActionReadPlannings.h"
#include "ActionWritePlannings.h"

namespace DevIO { namespace MCXIE {

EventReadWriteFile::EventReadWriteFile(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: m_fileRequest( fileRequest )
{
}

void EventReadWriteFile::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

void EventReadWriteFile::process()
{
	EquipmentId equipmentId(m_fileRequest->aucEquipmentAddress);

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );

	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}
	if ( _stricmp( (PCSTR)m_fileRequest->aucFileAddress, "PLANNING" ) != 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad File type (%s)")
			% equipmentId;
		setState( DEVIO_BAD_CONFIG );
		return;
	}
	switch ( m_fileRequest->sFile.usIoCtrl )
	{
		case DEVIO_UNLOAD:
			equipment->startAction( new ActionReadPlannings(*equipment, m_fileRequest) );
			break;

		case DEVIO_LOAD:
			equipment->startAction( new ActionWritePlannings(*equipment, m_fileRequest) );
			break;

		default:
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Unsupported File request for equipment %s" ) % equipmentId;
			setState( DEVIO_NOT_SUPPORTED );
	}
}

void EventReadWriteFile::setState(USHORT usState)
{
	m_fileRequest->usState = usState;
	m_fileRequest->sTime = DevIOTime::now();
}

} }
