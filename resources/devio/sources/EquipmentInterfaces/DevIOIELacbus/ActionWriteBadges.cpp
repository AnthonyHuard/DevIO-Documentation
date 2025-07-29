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

#include "ActionWriteBadges.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "UISerializer.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {


// class ActionWriteBadges

ActionWriteBadges::ActionWriteBadges(Equipment & equipment, const char * badgesFileName)
	: Action( equipment )
	, m_badgesFileName( badgesFileName )
	, m_status( DEVIO_OK )
{
}

USHORT ActionWriteBadges::status() const
{
	return m_status;
}

std::string ActionWriteBadges::traceName() const
{
	return "writing badges file";
}

Action::Result ActionWriteBadges::start()
{
	std::ifstream badgesStream( m_badgesFileName.c_str() );
	if ( !badgesStream.good() )
	{
		m_status = DEVIO_NO_OK;
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't read file %s")
			% m_equipment.id
			% m_badgesFileName;
		return Failed;
	}

	if ( !parseAll( badgesStream ) )
		return Failed;

	m_actionWriteUI_C_b.reset( new ActionWriteUI_C_b( m_equipment, *this ) );
	return startSubAction( castDevIOSharedPtr( m_actionWriteUI_C_b ) );
}

Action::Result ActionWriteBadges::processEvent(const EventEndSubAction & event)
{	
	return event.result;
}

bool ActionWriteBadges::parseAll( std::istream &is )
{
	is >> std::noskipws;
	while ( is.good() )
	{
		UISerializer::BlockbL::Badge badge;
		char c;
		is >> badge.info >> c;
		if ( is.good() && c == ';' )
		{
			while ( true )
			{
				std::string s;
				is >> std::setw(3) >> s; // 2 caractères + le terminateur
				if ( is.good() && s.length() == 2 )
				{
					std::istringstream iss( s );
					USHORT b;
					iss >> std::hex >> b;
					badge.badge.push_back( static_cast<BYTE>(b) );
				}
				else
					break;
			}
			m_badges.push_back( badge );
			if ( is.eof() )
				break;

			is.clear();
			is >> c; // Caractère de fin de ligne
		}
		else
			break;
	}

	return true;
}

//------
ActionWriteUI_C_b::ActionWriteUI_C_b(Equipment & equipment, ActionWriteBadges &actionWriteBadges)
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_actionWriteBadges( actionWriteBadges )
	, m_uiSerializer( m_equipment, 'C' )
{
}

std::string ActionWriteUI_C_b::traceName() const
{
	return "writing badges";
}

Action::Result ActionWriteUI_C_b::start()
{
	m_uiSerializer << UISerializer::BlockbL( m_actionWriteBadges.getBadges() );

	m_uiSerializer.finalize();

	m_actionSendUI.reset( new ActionSendUI(m_equipment, m_uiSerializer) );
	return startSubAction( castDevIOSharedPtr(m_actionSendUI) );
}

Action::Result ActionWriteUI_C_b::processEvent(const EventEndSubAction & event)
{
	if ( m_actionSendUI.get() )
	{
		ActionSendUI::Ptr actionSendUI = m_actionSendUI;
		m_actionSendUI.reset();
		m_status = actionSendUI->status();
	}
	return event.result;
}

} }
