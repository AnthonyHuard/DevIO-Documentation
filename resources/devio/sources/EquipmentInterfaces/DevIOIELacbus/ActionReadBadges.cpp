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

#include "ActionReadBadges.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include <fstream>

namespace DevIO { namespace LacbusIE {


// class ActionReadBadges
ActionReadBadges::ActionReadBadges(Equipment & equipment, const char * badgesFileName)
	: ActionReadExploitParam( equipment )
	, m_badgesFileName( badgesFileName )
	, m_status( DEVIO_OK )
{
}

USHORT ActionReadBadges::status() const
{
	return m_status;
}

std::string ActionReadBadges::traceName() const
{
	return "reading badges file";
}

Action::Result ActionReadBadges::start()
{
	m_actionWriteUI_C_blockA.reset( new ActionWriteUI_C_blockA(m_equipment,false));
	return startSubAction( castDevIOSharedPtr( m_actionWriteUI_C_blockA ) );
}

Action::Result ActionReadBadges::processEvent(const EventEndSubAction & event)
{
	//sous-actions Lacbus
	if ( m_actionWriteUI_C_blockA.get())
	{
		ActionWriteUI_C_blockA::Ptr actionWriteUI_C_Block_A = m_actionWriteUI_C_blockA;
		m_actionWriteUI_C_blockA.reset();

		if ( event.result == Completed )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}
		return Failed;
	}
	if ( m_actionGetControlTable.get() )
	{
		ActionGetControlTable::Ptr actionGetControlTable = m_actionGetControlTable;
		m_actionGetControlTable.reset();

		if ( event.result == Failed )
		{
			return Failed;
		}
		else if ( m_equipment.controlTable().summaryDataLength )
		{
			m_ActionReadUI_K.reset( new ActionReadUI_K( m_equipment, *this ) );
			return startSubAction( castDevIOSharedPtr( m_ActionReadUI_K ) );
		}
		else
		{
			decodeBadges(); //on ne doit pas finir par la lecture de la table de controle 
			m_status = DEVIO_NO_DATA; 
			return Completed;
		}
	}
	if ( m_ActionReadUI_K.get() )
	{
		ActionReadUI_K::Ptr actionReadUI_K = m_ActionReadUI_K;
		m_ActionReadUI_K.reset();
		m_equipment.setStatus( actionReadUI_K->status() );

		if ( event.result == Completed && m_equipment.controlTable().moreSummaryDataPresent )
		{
			m_actionGetControlTable.reset( new ActionGetControlTable( m_equipment ) );
			return startSubAction( castDevIOSharedPtr( m_actionGetControlTable ) );
		}
		else if ( event.result == Completed )
		{
			return decodeBadges();
		}
		return event.result;
	}

	return Failed;
}

void ActionReadBadges::setBadge( USHORT info, const std::vector<BYTE> &badge )
{
	Badge b;
	b.info = info;
	b.badge = badge;
	m_badges.push_back( b );
}

Action::Result ActionReadBadges::decodeBadges()
{
	std::ofstream ofs( m_badgesFileName.c_str() );
	for ( BadgeList::const_iterator i1 = m_badges.begin(); i1 != m_badges.end(); ++i1 )
	{
		ofs << std::dec << i1->info << ";";
		for ( std::vector<BYTE>::const_iterator i2 = i1->badge.begin(); i2 != i1->badge.end(); ++i2 )
			ofs << std::hex << std::setw( 2 ) << std::setfill( '0' ) << (USHORT)*i2;
		ofs << std::endl;
	}
	return Completed;
}

} }
