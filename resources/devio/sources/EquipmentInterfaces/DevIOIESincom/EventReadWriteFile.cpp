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
	#pragma warning( disable : 4251 4275 4786 4503 4259 )
#endif

#include "EventReadWriteFile.h"
#include "Interface.h"
#include "ActionReadFile.h"
#include "ActionWriteFile.h"
#include "ActionDeleteFile.h"

#include "Equipment.h"
#include <DevIOKitTrace.h>
#include <DevIoKitTime.h>

namespace DevIO { namespace Sincom {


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
	EquipmentId equipmentId(
		m_fileRequest->aucEquipmentAddress,
		m_fileRequest->aucEquipmentCallAddress );

	EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
	if ( !equipment )
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected" ) % equipmentId;
		clean();
		return;
	}
	switch ( m_fileRequest->sFile.usIoCtrl )
	{
		case DEVIO_UNLOAD:
			equipment->startAction( new ActionReadFile(*equipment, m_fileRequest) );
			break;

		case DEVIO_LOAD:
			equipment->startAction( new ActionWriteFile(*equipment, m_fileRequest) );
			break;

		case DEVIO_DEL:
			equipment->startAction( new ActionDeleteFile(*equipment, m_fileRequest) );
			break;

		case DEVIO_ABORT:
			setState( DEVIO_OK );
			break;

		case DEVIO_DIR:
		default:
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Unsupported request for equipment %s" ) % equipmentId;
			setState( DEVIO_NOT_SUPPORTED );
	}
}

void EventReadWriteFile::setState(USHORT usState)
{
	m_fileRequest->usState = usState;
	m_fileRequest->sTime = DevIOTime::now();
}


} }
