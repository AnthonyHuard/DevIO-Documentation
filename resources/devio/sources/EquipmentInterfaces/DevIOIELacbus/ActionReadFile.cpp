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
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "ActionReadFile.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {

ActionReadFile::ActionReadFile(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWriteFile( equipment, fileRequest )
{
}

std::string ActionReadFile::traceName() const
{
	return "reading file";
}

Action::Result ActionReadFile::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_fileRequest->usTypeIO != DEVIO_INPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input")
			% m_equipment.id;
		setState( DEVIO_ILLEGAL );
		return Failed;
	}
	if ( _stricmp( (PCSTR)m_fileRequest->aucFileAddress, "PLANNING" ) == 0 )
	{
		m_actionReadPlanning.reset( new ActionReadPlanning(m_equipment, (PCSTR) m_fileRequest->sFile.aucDirFileSource) );
		return startSubAction( castDevIOSharedPtr(m_actionReadPlanning) );
	}
	if ( _stricmp( (PCSTR)m_fileRequest->aucFileAddress, "BADGES" ) == 0 )
	{
		m_actionReadBadges.reset( new ActionReadBadges(m_equipment, (PCSTR) m_fileRequest->sFile.aucDirFileSource) );
		return startSubAction( castDevIOSharedPtr(m_actionReadBadges) );
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad file address")
		% m_equipment.id;
	setState( DEVIO_BAD_CONFIG );
	return Failed;
}

Action::Result ActionReadFile::processEvent(const EventEndSubAction & event)
{
	if ( m_actionReadPlanning.get() )
	{
		setState( m_actionReadPlanning->status() );
		return event.result;
	}
	if ( m_actionReadBadges.get() )
	{
		setState( m_actionReadBadges->status() );
		return event.result;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): BUG") % m_equipment.id;
	setState( DEVIO_NO_OK );
	return Failed;
}

} }
