//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//						 Copyright (C) TECHNILOG 2015						  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#pragma warning( disable: 4244 4275 4786 )

#include "stdafx.h"
#include <time.h>

namespace DevIO { namespace LacbusPCIE {

UISerializer::UISerializer( unsigned short a_localStationNr, char ui ,bool bLacbusPL )
	: m_buffer( 0 )
	, m_allocated( 0 )
	, m_ppos( 0 )
	, m_UIType( ui )
	, m_localStationNr(a_localStationNr)
	, m_bLacbusPL(bLacbusPL)
{	
	switch(ui)
	{
		case 'C':
		case 'H':
		case 'F':
			m_UIlengthmax = 900;
			break;
		case 'K':
		case 'P':
			m_UIlengthmax = 4000;
			break;
		default:
			m_UIlengthmax = 18000;	
			break;
	}
	newBuffer();
}

UISerializer::UISerializer( char ui )
	: m_buffer( 0 )
	, m_allocated( 0 )
	, m_ppos( 0 )
	, m_UIType( ui )
	, m_localStationNr(0)
{
	switch(ui)
	{
		case 'C':
		case 'H':
		case 'F':
			m_UIlengthmax = 900;
			break;
		case 'K':
		case 'P':
			m_UIlengthmax = 4000;
			break;
		default:
			m_UIlengthmax = 18000;	
			break;
	}
	newBuffer();
}

UISerializer::~UISerializer()
{

}

void UISerializer::newBuffer()
{	
	if(m_buffer)	//si c'est pas le premier
		finalize();

	m_ppos = 0;
	
	m_allocated = 64;
	m_buffer.reset( new unsigned char[ m_allocated ] );

	m_buffer[ m_ppos++ ] = 0; // length
	m_buffer[ m_ppos++ ] = 0;
	m_buffer[ m_ppos++ ] = m_localStationNr >> 8;
	m_buffer[ m_ppos++ ] = m_localStationNr & 0xFF;
	m_buffer[ m_ppos++ ] = m_UIType;
	m_buffer[ m_ppos++ ] = 0; // service info
	m_buffer[ m_ppos++ ] = 0; // reserved
	m_buffer[ m_ppos++ ] = 0;
}
bool UISerializer::getfirstbuffer()
{
	if(m_buffers.empty())
		return false;
	it = m_buffers.begin();
	m_buffer = *it;
	return true;
}
bool UISerializer::getnextbuffer()
{
	if(m_buffers.empty())
		return false;
	it++;
	if(it == m_buffers.end())
		return false;
	m_buffer = *it;
	return true;
}


void UISerializer::resize( unsigned long ns )
{
	unsigned long tmpsize = m_allocated;
	m_allocated = ns;
	boost::shared_array<unsigned char> tmp( new unsigned char[ m_allocated ] );
	memcpy( tmp.get(), m_buffer.get(), tmpsize );
	m_buffer.swap( tmp );
}

UISerializer &UISerializer::operator<<( const Block &b )
{	
	if(b.length() + m_ppos +3 > m_UIlengthmax)
	{	
		newBuffer(); //on change d'UI celle-ci est pleine 	
	}
	if ( b.length() + m_ppos + 3 > m_allocated )
	{
		resize( m_ppos + b.length() + 64 );
	}
	m_buffer[ m_ppos++ ] = b.m_type;
	m_buffer[ m_ppos++ ] = b.length() >> 8;
	m_buffer[ m_ppos++ ] = b.length() & 0xFF;
	b.serialize( m_buffer.get() + m_ppos, m_allocated - m_ppos );
	m_ppos += b.length();
	return *this;
}

void UISerializer::finalize()
{
	if ( ( m_ppos & 1 ) == 1 ) // nombre d'octets impair
	{
		if ( m_ppos >= m_allocated )
			resize( m_allocated + 1 );
		m_buffer[ m_ppos++ ] = 0;
	}
	DevIO::kit::ScreenMsg( DEVIO_SCR_GREEN,"\n  finalize UI length in byte %d") % m_ppos;
	m_buffer[ 0 ] = ( m_ppos / 2 ) >> 8;
	m_buffer[ 1 ] = ( m_ppos / 2 ) & 0xff;
	m_buffers.push_back(m_buffer);

}

USHORT UISerializer::lengthInWords() const
{
	USHORT length = (((USHORT) m_buffer[ 0 ]) * 0x100)+ m_buffer[ 1 ];
	return length;
}

UCHAR UISerializer::lengthInBytes() const
{
	return (lengthInWords() * 2);
}

USHORT UISerializer::wordAt( int i ) const
{
	return m_buffer[ i * 2 ] + m_buffer[ i * 2 + 1 ] * 256;
}

UCHAR UISerializer::byteAt( int i ) const
{
	return m_buffer[ i ];
}



UISerializer::Block::Block( char t )
	: m_type( t )
{
}

UISerializer::BlockH::BlockH( const FILETIME &t )
	: Block( 'H' )
	, m_time( t )
{
}

unsigned int UISerializer::BlockH::serialize( unsigned char *b,unsigned long l) const
{
	if ( l < length() )
		return 0;

	SYSTEMTIME sTime;

	if (FileTimeToSystemTime(&m_time,&sTime) == 0 )
		return 0;

	b[ 0 ] = (BYTE) sTime.wDay;
	b[ 1 ] = (BYTE) sTime.wMonth;
	b[ 2 ] = (BYTE) (sTime.wYear % 100);
	b[ 3 ] = (BYTE) sTime.wHour;
	b[ 4 ] = (BYTE) sTime.wMinute;
	b[ 5 ] = (BYTE) sTime.wSecond;
	b[ 6 ] = (BYTE) sTime.wDayOfWeek;

	return length();
}

unsigned int UISerializer::BlockH::length() const
{
	return 7;
}

UISerializer::BlockZ::BlockZ( bool ack )
	: Block( 'Z' )
	, m_ackAlarms( ack )
{
}

unsigned int UISerializer::BlockZ::serialize( unsigned char *b, unsigned long l) const
{
	if ( l < length() )
		return 0;

	b[ 0 ] = ( m_ackAlarms ? 1 : 0 );
	b[ 1 ] = 0;

	return length();
}

unsigned int UISerializer::BlockZ::length() const
{
	return 2;
}

UISerializer::Blocka::Blocka( USHORT num, bool val ,bool forced )
	: Block( 'a' )
	, m_number( num )
	, m_value( val )
	, m_forced( forced )
{
}

unsigned int UISerializer::Blocka::serialize( unsigned char *b, unsigned long l) const
{
	if ( l < length() )
		return 0;

	b[ 0 ] = m_number >> 8;
	b[ 1 ] = m_number & 0xFF;
	if(m_forced)
		b[ 2 ] = m_value ? 3 : 2;
	else
		b[ 2 ] = m_value ? 1 : 0;

	return length();
}

unsigned int UISerializer::Blocka::length() const
{
	return 3;
}

UISerializer::BlockbS::BlockbS( USHORT num, USHORT val ,bool forced)
	: Block( 'b' )
	, m_number( num )
	, m_value( val )
	, m_forced( forced )
{
}

unsigned int UISerializer::BlockbS::serialize( unsigned char *b, unsigned long l) const
{
	if ( l < length() )
		return 0;

	b[ 0 ] = m_number >> 8;
	b[ 1 ] = m_number & 0xFF;
	b[ 2 ] = m_forced ? 1:0;
	b[ 3 ] = m_value >> 8;
	b[ 4 ] = m_value & 0xFF;

	return length();
}

unsigned int UISerializer::BlockbS::length() const
{
	return 5;
}

UISerializer::Blockc::Blockc( USHORT num, ULONG val )
	: Block( 'c' )
	, m_number( num )
	, m_value( val )
{
}

unsigned int UISerializer::Blockc::serialize( unsigned char *b, unsigned long l) const
{
	if ( l < length() )
		return 0;

	b[ 0 ] = m_number >> 8;
	b[ 1 ] = m_number & 0xFF;
	b[ 2 ] = by[3];
	b[ 3 ] = by[2];
	b[ 4 ] = by[1];
	b[ 5 ] = by[0];

	return length();
}

unsigned int UISerializer::Blockc::length() const
{
	return 6;
}

UISerializer::Blockf::Blockf( USHORT num, bool val, Equipment::LockType lockingState )
	: Block( 'f' )
	, m_number( num )
	, m_boolval( val )
	, m_lockingState( lockingState )
	, m_isBool( true )
	, m_isInput( false )
{
}
 
UISerializer::Blockf::Blockf( USHORT num, double val, Equipment::LockType lockingState )
	: Block( 'f' )
	, m_number( num )
	, m_doubleval( val )
	, m_lockingState( lockingState )
	, m_isBool( false )
	, m_isInput( false )
{
}
UISerializer::Blockf::Blockf( USHORT num, double val, bool isInput,Equipment::LockType lockingState )
	: Block( 'f' )
	, m_number( num )
	, m_doubleval( val )
	, m_lockingState( lockingState )
	, m_isBool( false )
	, m_isInput( isInput )
{
}

unsigned int UISerializer::Blockf::length() const
{
	return m_isBool ? 4 : 11;
}

unsigned int UISerializer::Blockf::serialize( unsigned char *b, unsigned long l) const
{
	if ( l < length() )
		return 0;
	if ( m_number >= 4096 )
		return 0;
	USHORT usFmtInfo =  m_number<<4;
	if ( m_isBool )
	{
		usFmtInfo = usFmtInfo+0x03; //Bit2 et Bit1 à 0x01 (info logique) Et Bit0 à 1 (information de sortie)
		b[ 0 ] = usFmtInfo >> 8;
		b[ 1 ] = usFmtInfo & 0xFF;
		/*if (m_lockingState == Equipment::UNLOCK_NO_VALUE ) //spécification de GILLES Rouault utiliser dévérouillage+positionnement valeur  au lieu de Positionnement valeur (sans verouillage)
			b[ 2 ] =  0x00;
		else*/
			b[ 2 ] = ( m_boolval ? 0xFF : 0x00 );
		b[ 3 ] = m_lockingState;
	}
	else
	{
		if(!m_isInput)
			usFmtInfo = usFmtInfo+0x05; //Bit2 et Bit1 à 0x10 (réel 64 bits M1M2M3M4) Et Bit0 à 1 (information de sortie)
		else
			usFmtInfo = usFmtInfo+0x04; //Bit2 et Bit1 à 0x10 (réel 64 bits M1M2M3M4) Et Bit0 à 0 (information d'entrée) compteur
		b[ 0 ] = usFmtInfo >> 8;
		b[ 1 ] = usFmtInfo & 0xFF;
		/*if ( m_lockingState == Equipment::UNLOCK_NO_VALUE ) //spécification de GILLES Rouault utiliser dévérouillage+positionnement valeur  au lieu de Positionnement valeur (sans verouillage)
		{
			b[2] = b[3] = b[4] = b[5] = b[6] = b[7] = b[8] = b[9] = 0x00;
		}
		else
		{*/			
			b[ 2 ] = by[7];
			b[ 3 ] = by[6];
			b[ 4 ] = by[5];
			b[ 5 ] = by[4];
			b[ 6 ] = by[3];
			b[ 7 ] = by[2];
			b[ 8 ] = by[1];
			b[ 9 ] = by[0];
		//}
		b[ 10 ] = m_lockingState;
	}

	return length();
}


UISerializer::BlockA::BlockA( BYTE byVal )
	: Block( 'A' )
	, m_val(byVal)
{
	
}

unsigned int UISerializer::BlockA::length() const
{
	return 1;
}

unsigned int UISerializer::BlockA::serialize( unsigned char *b, unsigned long l) const
{
	if ( l < length() )
		return 0;
	
	b[ 0 ] = m_val;

	return length();
}

UISerializer::Blockp::Blockp(PlanningData::PlanningSlot planningSlot)
	: Block( 'p' )
	, m_planningSlot(planningSlot)
{
	
}

unsigned int UISerializer::Blockp::length() const
{
	return 114;
}

unsigned int UISerializer::Blockp::serialize( unsigned char *b, unsigned long l) const
{
	if ( l < length() )
		return 0;

	int index=0;
	b[ index++ ] = m_planningSlot.validity >> 8;
	b[ index++ ] = m_planningSlot.validity & 0xFF;
	int i = PlanningData::PlanningSlotDay::MONDAY;
	while(i < PlanningData::PlanningSlotDay::WEEK_DAY_NUMBER)
	{		
		int j=0;
		while(j < PlanningData::NUM_SLICES_PER_DAY)
		{
			b[ index++ ] = (BYTE) m_planningSlot.days[i].slices[j].startHour;
			b[ index++ ] = (BYTE) m_planningSlot.days[i].slices[j].startMinute;
			b[ index++ ] = (BYTE) m_planningSlot.days[i].slices[j].endHour;
			b[ index++ ] = (BYTE) m_planningSlot.days[i].slices[j].endMinute;
			++j;
		}
		++i;
	}
	return length();
}

UISerializer::Blocku::Blocku(USHORT num, PlanningData::UniversalSlot universalSlot)
	: Block( 'u' )
	, m_number( num )
	, m_universalSlot( universalSlot )
{
	
}

unsigned int UISerializer::Blocku::length() const
{
	return 10;
}

unsigned int UISerializer::Blocku::serialize( unsigned char *b, unsigned long l) const
{
	if ( l < length() )
		return 0;

	int index = 0;
	b[ index++ ] = m_number >> 8;
	b[ index++ ] = m_number & 0xFF;
	b[ index++ ] = m_universalSlot.start.day;
	b[ index++ ] = m_universalSlot.start.month;
	b[ index++ ] = m_universalSlot.start.hour;
	b[ index++ ] = m_universalSlot.start.minute;
	b[ index++ ] = m_universalSlot.end.day;
	b[ index++ ] = m_universalSlot.end.month;
	b[ index++ ] = m_universalSlot.end.hour;
	b[ index++ ] = m_universalSlot.end.minute;

	return length();
}

UISerializer::BlockbL::BlockbL( const BadgeList &bl )
	: Block( 'b' )
	, m_badges( bl )
{
}

unsigned int UISerializer::BlockbL::serialize( unsigned char *b, unsigned long l) const
{
	if ( l < length() )
		return 0;

	size_t i = 0;
	for ( BadgeList::const_iterator ii = m_badges.begin(); ii != m_badges.end(); ++ii )
	{
		b[ i++ ] = ii->info >> 8;
		b[ i++ ] = ii->info &0xFF;
		b[ i++ ] = ii->badge.size();
		for ( size_t j = 0; j < ii->badge.size(); ++j )
			b[ i++ ] = ii->badge[j];
	}

	return length();
}

unsigned int UISerializer::BlockbL::length() const
{
	unsigned int s = 0;
	for ( BadgeList::const_iterator ii = m_badges.begin(); ii != m_badges.end(); ++ii )
		s += ( 3 + ii->badge.size() );
	return s;
}

}}
