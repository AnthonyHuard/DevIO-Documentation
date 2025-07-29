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
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "ActionWriteFile.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {

ActionWriteFile::ActionWriteFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWriteFile( equipment, fileRequest )
{
}

std::string ActionWriteFile::traceName() const
{
	return "writing file";
}

Action::Result ActionWriteFile::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_fileRequest->usTypeIO != DEVIO_OUTPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setState( DEVIO_ILLEGAL );
		return Failed;
	}

	if ( _stricmp( (PCSTR)m_fileRequest->aucFileAddress, "PLANNING" ) == 0 )
	{
		m_actionWritePlanning.reset( new ActionWritePlanning(m_equipment, (PCSTR) m_fileRequest->sFile.aucDirFileSource) );
		return startSubAction( castDevIOSharedPtr(m_actionWritePlanning) );
	}

	if ( _stricmp( (PCSTR)m_fileRequest->aucFileAddress, "BADGES" ) == 0 )
	{
		m_actionWriteBadges.reset( new ActionWriteBadges(m_equipment, (PCSTR) m_fileRequest->sFile.aucDirFileSource) );
		return startSubAction( castDevIOSharedPtr(m_actionWriteBadges) );
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad file address")
		% m_equipment.id;
	setState( DEVIO_BAD_CONFIG );
	return Failed;
}

Action::Result ActionWriteFile::processEvent(const EventEndSubAction & event)
{
	if ( m_actionWritePlanning.get() )
	{
		setState( m_actionWritePlanning->status() );
		return event.result;
	}

	if ( m_actionWriteBadges.get() )
	{
		setState( m_actionWriteBadges->status() );
		return event.result;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): BUG") % m_equipment.id;
	setState( DEVIO_NO_OK );
	return Failed;
}

} }
