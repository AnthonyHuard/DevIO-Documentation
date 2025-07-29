//----------------------------------------------------------------------------+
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
//----------------------------------------------------------------------------+

#pragma warning( disable: 4275 4251 4786 )

#include "UIParser.h"
#include "ModbusSender.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

#include <time.h>

namespace DevIO { namespace LacbusIE {

UIParser::UIParser( bool l )
	: m_lacbus( l )
	, m_UI( 0 )
{
	reset();

	m_stationNameLength = 0;

	for ( int i = 0; i < Equipment::LAST_VARIABLE_KIND; ++i )
	{
		m_namesLength[i] = 0;
		m_suffixesLength[i] = 0;
	}
}

UIParser::UIParser( const char *allowedBlocks, bool l, BYTE ui )
	: /* m_allowedBlocks( allowedBlocks ) // Suppression de la gestion des blocs autorisés
	, */ m_lacbus( l )
	, m_UI( ui )
{
	reset();

	m_stationNameLength = 0;

	for ( int i = 0; i < Equipment::LAST_VARIABLE_KIND; ++i )
	{
		m_namesLength[i] = 0;
		m_suffixesLength[i] = 0;
	}
}

UIParser::~UIParser()
{
}

void UIParser::reset()
{
	m_gpos = 0;
	m_length = 0;
	m_buffer.reset();
}

UIParser &UIParser::operator>>( char &v )
{
	if (static_cast<unsigned short>(m_gpos) > m_length - 1 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ];
	return *this;
}

UIParser &UIParser::operator>>( unsigned char &v )
{
	if (static_cast<unsigned short>(m_gpos) > m_length - 1 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ];
	return *this;
}

UIParser &UIParser::operator>>( unsigned short &v )
{
	if (static_cast<unsigned short>(m_gpos) > m_length - 2 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ] * 256;
	v += m_buffer[ m_gpos++ ];
	return *this;
}

UIParser &UIParser::operator>>( unsigned long &v )
{
	if (static_cast<unsigned short>(m_gpos) > m_length - 4 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ];
	v = v * 256 + m_buffer[ m_gpos++ ];
	v = v * 256 + m_buffer[ m_gpos++ ];
	v = v * 256 + m_buffer[ m_gpos++ ];
	return *this;
}

UIParser& UIParser::operator>>(time_t& v)
{
	unsigned long tmp;
	*this >> tmp;
	v = tmp;
	return *this;
}


UIParser &UIParser::operator>>( float &v )
{
	union {
		unsigned long l;
		float f;
	} u;
	*this >> u.l;
	v = u.f;
	return *this;
}

UIParser &UIParser::operator>>( double &v )
{
	union {
		unsigned long l[2];
		double d;
	} u;
	*this >> u.l[1];
	*this >> u.l[0];
	v = u.d;
	return *this;
}

UIParser &UIParser::operator>>( UIParser::Header &h )
{
	*this >> h.length;
	*this >> h.localStationNr;
	*this >> h.type;
	*this >> h.info;
	*this >> h.reserved;

	return *this;
}

UIParser &UIParser::operator>>( std::string &s )
{
	std::string v;
	// Si la chaine en entrée est vide, lecture jusqu'au \0 terminal,
	//    autrement lecture sur longueur
	if ( s.empty() )
	{
		char c;
		do {
			*this >> c;
			if(c != 0)	//DDM6672 on ne passe pas le 0 à la STRING
				v += c;
		} while ( c != 0 );
	}
	else
	{
		for ( size_t i = 0; i < s.length(); ++i )
		{
			char c;
			*this >> c;
			v += c;
		}
	}
	s.swap( v );

	return *this;
}

UIParser &UIParser::operator>>( DevIOTime &v )
{
	BYTE day, month, year, hour, minute, second;
	*this >> day >> month >> year >> hour >> minute >> second;


struct tm  sTm;

	if ( year >= 70 )
		sTm.tm_year = year;
	else
		sTm.tm_year = year + 100;
	sTm.tm_mon = month - 1;
	sTm.tm_mday = day;
	sTm.tm_hour = hour;
	sTm.tm_min = minute;
	sTm.tm_sec = second;

	sTm.tm_isdst = -1;
	sTm.tm_wday = 0;
	sTm.tm_yday = 0;

	v.ulTimeT = static_cast<ULONG>(mktime( &sTm ));
	if ( v.ulTimeT == -1 )
		v = DevIOTime::now();

	v.usMs = 0 ;

	return *this;
}

UIParser &UIParser::operator>>( UIParser::BlockPtr &b )
{
	unsigned char blockType;
	unsigned short blockLength;

	*this >> blockType;
	*this >> blockLength;

	if ( !m_allowedBlocks.empty() && m_allowedBlocks.find( blockType ) == std::string::npos )
		throw ForbiddenBlock( blockType, blockLength );

#define DECODE_BLOCK( c, t ) \
	case c: \
		b.reset( new Block_ ## t( blockLength ) ); \
		*this >> *static_cast<Block_ ## t*>( b.get() ); \
		break;

#define DECODE_BLOCK_2( c, t ) \
	case c: \
		if ( m_lacbus ) { \
			b.reset( new Block_ ## t ## L( blockLength ) ); \
			*this >> *static_cast<Block_ ## t ## L*>( b.get() ); \
		} else { \
			b.reset( new Block_ ## t ## S( blockLength ) ); \
			*this >> *static_cast<Block_ ## t ## S*>( b.get() ); \
		} \
		break;

#define DECODE_BLOCK_HB( c, t ) \
	case c: \
		switch(m_UI) { \
		case 'H': \
			b.reset( new Block_ ## t ## H( blockLength ) ); \
			*this >> *static_cast<Block_ ## t ## H*>( b.get() ); \
			break; \
		case 'B': \
			b.reset( new Block_ ## t ## B( blockLength ) ); \
			*this >> *static_cast<Block_ ## t ## B*>( b.get() ); \
			break; \
		} \
		break;

#define DECODE_BLOCK_4( c, t ) \
	case c: \
		if ( m_lacbus ) { \
			b.reset( new Block_ ## t ## L( blockLength ) ); \
			*this >> *static_cast<Block_ ## t ## L*>( b.get() ); \
		} else { \
			switch(m_UI) { \
			case 'H': \
				b.reset( new Block_ ## t ## HS( blockLength ) ); \
				*this >> *static_cast<Block_ ## t ## HS*>( b.get() ); \
				break; \
			case 'B': \
				b.reset( new Block_ ## t ## BS( blockLength ) ); \
				*this >> *static_cast<Block_ ## t ## BS*>( b.get() ); \
				break; \
			} \
		} \
		break;


	switch ( blockType )
	{
	// Sofbus UI_I block
	DECODE_BLOCK( 'L', L );
	DECODE_BLOCK( 'M', M );
	DECODE_BLOCK( 'N', N );
	DECODE_BLOCK( 'S', S );

	DECODE_BLOCK_HB( 'A', A );
	DECODE_BLOCK_4( 'B', B );
	DECODE_BLOCK_4( 'C', C );
	DECODE_BLOCK_2( 'D', D );
	DECODE_BLOCK_2( 'E', E );
	DECODE_BLOCK_2( 'F', F );
	DECODE_BLOCK_2( 'G', G );
	DECODE_BLOCK( 'H' , H );
	DECODE_BLOCK_2( 'I', I );
	DECODE_BLOCK_2( 'J', J );
	DECODE_BLOCK( 'Q', Q );
	DECODE_BLOCK( 'q', q );
	DECODE_BLOCK( 'R' , R );
	DECODE_BLOCK( 'T' , T );
	DECODE_BLOCK_2( 'Z', Z );

	DECODE_BLOCK( 'b', b );
	DECODE_BLOCK( 'c', c );
	DECODE_BLOCK( 'g', g );
	DECODE_BLOCK( 'i', i );
	DECODE_BLOCK( 'l', l );
	DECODE_BLOCK( 'm', m );
//	DECODE_BLOCK( 'p', p );
	DECODE_BLOCK_2( 'r', r );
	DECODE_BLOCK( 's', s );
	DECODE_BLOCK( 'u', u );

	case 'p':
		switch(m_UI) {
		case 'P': \
			b.reset( new Block_pP( blockLength ) );
			*this >> *static_cast<Block_pP*>( b.get() );
			break;
		case 'K':
			b.reset( new Block_pK( blockLength ) );
			*this >> *static_cast<Block_pK*>( b.get() );
			break;
		}
		break;
	
	default:
		b.reset( new Block_Unknown( blockType, blockLength ) );
		*this >> *static_cast<Block_Unknown*>( b.get() );
	}

	return *this;
}

ModbusSender &operator>>( ModbusSender &ms, UIParser &uip )
{
	unsigned char *tmp = new unsigned char[ uip.m_length + ms.m_sendStruct.usPDULen - ms.m_gpos ];
	if ( uip.m_length )
		memcpy( tmp, uip.m_buffer.get(), uip.m_length );
	memcpy( tmp + uip.m_length, ms.m_sendStruct.abyPDU + ms.m_gpos, ms.m_sendStruct.usPDULen - ms.m_gpos );
	uip.m_length += ( ms.m_sendStruct.usPDULen - ms.m_gpos );
	uip.m_buffer.reset( tmp );

	return ms;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_Unknown &b )
{
	int len = (int)b.dataLength();
	std::ostringstream os;
	while ( len >= 1 )
	{
		UCHAR v;
		uip >> v;
		os << std::hex << std::setw(2) << std::setfill( '0' ) << (USHORT)v;
		b.m_data.push_back( v );

		len -= 1;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unknown block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_L &b )
{
	int len = (int)b.dataLength();
	while ( len >= 4 )
	{
		ULONG v;
		uip >> v;
		b.m_data.push_back( v );
		len -= 4;
	}

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_M &b )
{
	int len = (int)b.dataLength();
	while ( len >= 2 )
	{
		USHORT v;
		uip >> v;
		b.m_data.push_back( v );
		len -= 2;
	}

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_N &b )
{
	ULONGLONG serial = 0;
	int len = (int)b.dataLength();
	while ( len >= 1 )
	{
		BYTE v;
		uip >> v;
		b.m_data.push_back( v );
		len -= 1;
		serial = serial * 256 + v;
	}

	unsigned long p1 = (unsigned long)(serial % 1000000);
	serial = serial / 1000000;
	unsigned long p2 = (unsigned long)(serial % 10000);
	serial = serial / 10000;
	unsigned long p3 = (unsigned long)serial;

	std::ostringstream oss;
	oss << std::setfill('0') << std::setw(3) << p3 << "-" << std::setw(4) << p2 << "-" << std::setw(6) << p1 << std::ends;
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u : S/N=%s") % b.type() % b.dataLength() % oss.str().c_str();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_S &b )
{
	int len = (int)b.dataLength();
	while ( len >= 1 )
	{
		UCHAR v;
		uip >> v;
		for ( int m = 1; m != 256; m = m << 1 )
		{
			b.m_data.push_back( ( v & m ) == 0 ? false : true );
		}
		len -= 1;
	}

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_AH &b )
{
	std::ostringstream os;

	DevIOTime timestamp;
	uip >> timestamp;

	uip.rewind( 6 );
	BYTE day, month, year, hour, minute, second;
	uip >> day >> month >> year >> hour >> minute >> second;

	os << "(" << std::setw(2) << std::setfill('0') << (USHORT)day << "/"
		<< std::setw(2) << std::setfill('0') << (USHORT)month << "/"
		<< std::setw(2) << std::setfill('0') << (USHORT)year << " "
		<< std::setw(2) << std::setfill('0') << (USHORT)hour << ":"
		<< std::setw(2) << std::setfill('0') << (USHORT)minute << ":"
		<< std::setw(2) << std::setfill('0') << (USHORT)second << ") ";

	int i = 6;
	while ( i < b.dataLength() )
	{
		USHORT info, us;
		uip >> info;
		UIParser::Block_AH::Data d;
		d.time = timestamp;
		d.number = info & 0x0FFF;
		d.word = ( ( info & 0xF000 ) == 0x1000 );
		if ( d.word )
		{
			uip >> us;
			d.value = us;
			i += 4;
			os << "TM";
		}
		else
		{
			uip >> d.value;
			i += 6;
			os << "TL";
		}
		os << d.number << "=" << d.value << " ";
		b.m_data.push_back( d );
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block A - length %u - %s") % b.dataLength() % os.str().c_str();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_BHS &b )
{
	std::ostringstream os;

	DevIOTime timestamp;
	uip >> timestamp;

	uip.rewind( 6 );
	BYTE day, month, year, hour, minute, second;
	uip >> day >> month >> year >> hour >> minute >> second;

	os << "(" << std::setw(2) << std::setfill('0') << (USHORT)day << "/"
		<< std::setw(2) << std::setfill('0') << (USHORT)month << "/"
		<< std::setw(2) << std::setfill('0') << (USHORT)year << " "
		<< std::setw(2) << std::setfill('0') << (USHORT)hour << ":"
		<< std::setw(2) << std::setfill('0') << (USHORT)minute << ":"
		<< std::setw(2) << std::setfill('0') << (USHORT)second << ") ";

	for ( int i = 6; i < b.dataLength(); i += 4 )
	{
		UIParser::Block_BHS::Data d;
		uip >> d.info >> d.val;
		d.time = timestamp;
		b.m_data.push_back( d );
		os << b.variableAddress( b.m_data.size()-1, b.hasAlarm() );
		if ( b.hasNumber( b.m_data.size()-1 ) )
			os << b.number( b.m_data.size()-1 );
		USHORT v;
		b.value( b.m_data.size()-1, v );
		os << "=" << v << " ";
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();

	return uip;
}

const char *UIParser::Block_BHS::variableAddress( int i, bool a ) const
{
	const char *addresses[] = {
		"",
		"TSAlarm",		// 1
		"TSAlarm",		// 2
		"TSDesti",		// 3
		"TSLocal",		// 4
		"TSDistant",	// 5
		"TSUnit",		// 6
		"TSAbsAcq",		// 7
		"TSNeutral",	// 8
		"TSNeutral",	// 9
		"TSInterv",		// 10
		"TSValid"		// 11
	};

	const char *n = "TS";
	if ( a && i < static_cast<int>(m_data.size()) && m_data[i].info < sizeof addresses / sizeof addresses[0] )
	{
		n = addresses[m_data[i].info];
	}
	return n;
}

void UIParser::Block_BHS::value( int i, _DEVIO_VALUE &v ) const
{
	value( i, v.us );
}

void UIParser::Block_BHS::value( int i, USHORT &v ) const
{
	if ( i >= static_cast<int>(m_data.size()) )
		return;
	switch ( m_data[i].info )
	{
	case 1: v = 1; break;
	case 2: v = 0; break;
	case 6: v = 1; break;
	default: v = m_data[i].val; break;
	}
}

UIParser &operator>>( UIParser &uip, UIParser::Block_AB &b )
{
	int len = (int)b.dataLength();
	while ( len >= 4 )
	{
		UIParser::Block_AB::Data d;
		uip >> d.number >> d.value;
		b.m_data.push_back( d );
		len -= 4;
	}

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_DS &b )
{
	int len = (int)b.dataLength();
	while ( len >= 6 )
	{
		UIParser::Block_DS::Data d;
		uip >> d.number >> d.value;
		b.m_data.push_back( d );
		len -= 6;
	}

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_ZS &b )
{
	BYTE reserved;
	uip >> b.time >> reserved;

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_g &b )
{
	if ( b.dataLength() != 11 )
		throw UIParser::UnknownBlock( b.type(), b.dataLength() );

	uip >> uip.m_stationNameLength;
	uip >> uip.m_namesLength[Equipment::BOOL_INPUT];
	uip >> uip.m_namesLength[Equipment::BOOL_OUTPUT];
	uip >> uip.m_namesLength[Equipment::WORD_INPUT];
	uip >> uip.m_namesLength[Equipment::DWORD_INPUT]; //!!
	uip >> uip.m_namesLength[Equipment::WORD_OUTPUT]; //!!
	uip >> uip.m_suffixesLength[Equipment::BOOL_INPUT];
	uip >> uip.m_suffixesLength[Equipment::BOOL_OUTPUT];
	uip >> uip.m_suffixesLength[Equipment::WORD_INPUT];
	uip >> uip.m_suffixesLength[Equipment::WORD_OUTPUT]; //!! l'ordre n'est pas le même
	uip >> uip.m_suffixesLength[Equipment::DWORD_INPUT]; //!!

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_i &b )
{
	if ( b.dataLength() != uip.m_stationNameLength )
		throw UIParser::UnknownBlock( b.type(), b.dataLength() );

	b.stationName.assign( uip.m_stationNameLength, ' ' );
	uip >> b.stationName; uip.strip( b.stationName );

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_s &b )
{
	USHORT len = b.dataLength();
	while ( len > 0 )
	{
		unsigned long before = uip.position();
		UIParser::Block_s::Data d;
		uip >> d.number;
		d.name.assign( uip.m_namesLength[Equipment::BOOL_INPUT], ' ' );
		uip >> d.name; uip.strip( d.name );
		d.suffix0.assign( uip.m_suffixesLength[Equipment::BOOL_INPUT], ' ' );
		uip >> d.suffix0; uip.strip( d.suffix0 );
		d.suffix1.assign( uip.m_suffixesLength[Equipment::BOOL_INPUT], ' ' );
		uip >> d.suffix1; uip.strip( d.suffix1 );
		b.m_data.push_back( d );

		len -= static_cast<USHORT>(( uip.position() - before ));
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_c &b )
{
	USHORT len = b.dataLength();
	while ( len > 0 )
	{
		unsigned long before = uip.position();
		UIParser::Block_c::Data d;
		uip >> d.number;
		d.name.assign( uip.m_namesLength[Equipment::BOOL_OUTPUT], ' ' );
		uip >> d.name; uip.strip( d.name );
		d.suffix0.assign( uip.m_suffixesLength[Equipment::BOOL_OUTPUT], ' ' );
		uip >> d.suffix0; uip.strip( d.suffix0 );
		d.suffix1.assign( uip.m_suffixesLength[Equipment::BOOL_OUTPUT], ' ' );
		uip >> d.suffix1; uip.strip( d.suffix1 );
		b.m_data.push_back( d );

		len -= static_cast<USHORT>(( uip.position() - before ));
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_m &b )
{
	USHORT len = b.dataLength();
	while ( len > 0 )
	{
		unsigned long before = uip.position();
		UIParser::Block_m::Data d;
		uip >> d.number;
		d.name.assign( uip.m_namesLength[Equipment::WORD_INPUT], ' ' );
		uip >> d.name; uip.strip( d.name );
		d.unit.assign( uip.m_suffixesLength[Equipment::WORD_INPUT], ' ' );
		uip >> d.unit; uip.strip( d.unit );
		uip >> d.minValue;
		uip >> d.maxValue;
		b.m_data.push_back( d );

		len -= static_cast<USHORT>(( uip.position() - before ));
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_rS &b )
{
	USHORT len = b.dataLength();
	while ( len > 0 )
	{
		unsigned long before = uip.position();
		UIParser::Block_rS::Data d;
		uip >> d.number;
		d.name.assign( uip.m_namesLength[Equipment::WORD_OUTPUT], ' ' );
		uip >> d.name; uip.strip( d.name );
		d.unit.assign( uip.m_suffixesLength[Equipment::WORD_OUTPUT], ' ' );
		uip >> d.unit; uip.strip( d.unit );
		uip >> d.minValue;
		uip >> d.maxValue;
		b.m_data.push_back( d );

		len -= static_cast<USHORT>(( uip.position() - before ));
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_l &b )
{
	USHORT len = b.dataLength();
	while ( len > 0 )
	{
		unsigned long before = uip.position();
		UIParser::Block_l::Data d;
		uip >> d.number;
		d.name.assign( uip.m_namesLength[Equipment::DWORD_INPUT], ' ' );
		uip >> d.name; uip.strip( d.name );
		d.unit.assign( uip.m_suffixesLength[Equipment::DWORD_INPUT], ' ' );
		uip >> d.unit; uip.strip( d.unit );
		uip >> d.coeff;
		b.m_data.push_back( d );

		len -= static_cast<USHORT>(( uip.position() - before ));
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();

	return uip;
}

//LACBUS
UIParser &operator>>( UIParser &uip, UIParser::Block_BL &b )
{
	std::ostringstream oss;
	USHORT pos = 0, len = b.dataLength();
	while ( pos < len - 2 )
	{
		USHORT info;
		uip >> info;
		pos += 2;
		USHORT offset;	
		bool boutput = ((info & 1) ? true :false);
	
		switch (info & 0x06)
		{
		case 2://01 bool
			offset = 1;
			if (boutput) // Verrouillage
				offset++;

			if ( pos <= len - offset)
			{
				BYTE boolValue;

				UIParser::Block_BL::Data d;
				if(boutput)
					uip >> boolValue >> d.lock;
				else
					uip >> boolValue;
				pos += offset;

				d.value = ( boolValue != 0 ? 1.0 : 0.0 );
				d.number = info>>4;
				d.analog = (info & 4) != 0;
				d.output = (info & 1) != 0;
				b.m_data.push_back( d );

				oss << "D" << (boutput?"O":"I") << d.number << "=" << d.value << " ";
			}
			break;
		case 4://10 double
			offset = 8;
			if (boutput) // Verrouillage
				offset++;
			if ( pos <= len - offset )
			{
				double doubleValue;
				UIParser::Block_BL::Data d;
				if(boutput)
					uip >> doubleValue >> d.lock;
				else
					uip >> doubleValue;
				pos += offset;

				
				d.value = doubleValue;
				d.number = info>>4;
				d.analog = (info & 4) != 0;
				d.output = (info & 1) != 0;
				b.m_data.push_back( d );

				oss << "A" << (boutput?"O":"I") << d.number << "=" << d.value << " ";
			}
			break;
		case 6://11 float
			offset = 4;
			if (boutput) // Verrouillage
				offset++;
			if ( pos <= len - offset )
			{
				float floatValue;
				UIParser::Block_BL::Data d;
				if(boutput)
					uip >> floatValue >> d.lock;
				else
					uip >> floatValue;
				pos += offset;

				d.value =  floatValue;
				d.number = info>>4;
				d.analog = (info & 4) != 0;
				d.output = (info & 1) != 0;
				b.m_data.push_back( d );

				oss << "A" << (boutput?"O":"I") << d.number << "=" << d.value << " ";
			}
			break;

		default:
			throw UIParser::UnknownBlock( b.type(), b.dataLength() );
			break;
		}
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % oss.str().c_str();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_b &b )
{
	USHORT pos = 0, len = b.dataLength();

	while ( pos < len - 3)
	{
		UIParser::Block_b::Data d;
		uip >> d.info; 
		pos += 2;
		BYTE badgeLen;
		uip >> badgeLen;
		pos += ( 1 + (USHORT) badgeLen );
	
		if ( pos > len )
			throw UIParser::UnknownBlock( b.type(), b.dataLength() );
		
		for( BYTE i=0; i < badgeLen ;i++)
		{
			BYTE b;
			uip >> b;
			d.badge.push_back(b);
		}	
		b.m_data.push_back( d );	
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_CL &b )
{
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_DL &b )
{
	if ( b.dataLength() != 9 )
		throw UIParser::UnknownBlock( b.type(), b.dataLength() );

	uip >> b.id1 >> b.id2;
	uip >> b.serialNumber[0] >> b.serialNumber[1] >> b.serialNumber[2] >> b.serialNumber[3] >> b.serialNumber[4];
	unsigned __int64 serial = b.serialNumber[0];
	serial = serial * 256 + b.serialNumber[1];
	serial = serial * 256 + b.serialNumber[2];
	serial = serial * 256 + b.serialNumber[3];
	serial = serial * 256 + b.serialNumber[4];

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u : ID1=%u ID2=%u - S/N=%s") % b.type() % b.dataLength() % b.id1 % b.id2 % Equipment::formatSerialNumber(serial, true);
	return uip;
}

void UIParser::Block_DL::sendUnsolicited( Equipment &eq ) const
{
	if ( !eq.discoverTC() )
		return;

	if ( eq.getGenericFlag("BlockDLsent") )
		return;

	PDEVIO_SRV_READ unsolicitedData;
	const int nbData = 4;
	unsolicitedData = (PDEVIO_SRV_READ) DevIOMemAlloc( sizeof( DEVIO_SRV_READ ) + ( nbData - 1 ) * sizeof( DEVIO_SRV_OBJECT ) + 24 ); 

	if ( unsolicitedData )
	{
		memset(unsolicitedData,0,sizeof(DEVIO_SRV_READ));
		unsolicitedData->hEquipmentHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->hBlocHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->usNumberOfData = nbData;

		eq.id.equipmentAddress.copy( (PSZ)unsolicitedData->aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );

		strcpy( (PSZ)unsolicitedData->aucBlocAddress, "TC" );
		unsolicitedData->usBlocTypeIO = DEVIO_INPUT;

		for ( int i = 0; i < nbData; i++ )
		{
			unsolicitedData->sObject[i].usTypeIO = DEVIO_INPUT;
			unsolicitedData->sObject[i].sTime = DevIOTime::now();
		}

		strcpy((PSZ)unsolicitedData->sObject[0].aucAddress , "NPL");
		unsolicitedData->sObject[0].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[0].sValue.us = eq.controlTable().localStationNr;

		strcpy((PSZ)unsolicitedData->sObject[1].aucAddress , "ID1");
		unsolicitedData->sObject[1].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[1].sValue.us = id1;

		strcpy((PSZ)unsolicitedData->sObject[2].aucAddress , "ID2");
		unsolicitedData->sObject[2].usType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[2].sValue.us = id2;

		strcpy((PSZ)unsolicitedData->sObject[3].aucAddress , "SNPL");
		unsolicitedData->sObject[3].usType = DEVIO_DATA_STRING;
		unsolicitedData->sObject[3].sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		unsolicitedData->sObject[3].sValue.sBuffer.usLength = 24; //12 wchar
		PUSHORT pusData = (PUSHORT)( (PBYTE)unsolicitedData + sizeof(DEVIO_SRV_READ) + ( ( nbData - 1 ) * sizeof(DEVIO_SRV_OBJECT) ) );
		unsolicitedData->sObject[3].sValue.sBuffer.pvData = pusData;

		double serial = serialNumber[0];
		serial = serial * 256. + serialNumber[1];
		serial = serial * 256. + serialNumber[2];
		serial = serial * 256. + serialNumber[3];
		serial = serial * 256. + serialNumber[4];
		std::ostringstream ssSN;
		ssSN << std::setprecision(10) << std::setfill('0') << std::setw(10) << serial;
		std::string SN = ssSN.str();

		// ok on stocke les octets du tableau derrière le HEADER et les 13 objets
		*pusData++ = (USHORT)SN[0];
		*pusData++ = (USHORT)SN[1];
		*pusData++ = (USHORT) '-';
		*pusData++ = (USHORT)SN[2];
		*pusData++ = (USHORT)SN[3];
		*pusData++ = (USHORT)SN[4];
		*pusData++ = (USHORT) '-';
		*pusData++ = (USHORT)SN[5];
		*pusData++ = (USHORT)SN[6];
		*pusData++ = (USHORT)SN[7];
		*pusData++ = (USHORT)SN[8];
		*pusData++ = (USHORT)SN[9];

		// transmision des données vers le serveur
		DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)unsolicitedData,
							sizeof(DEVIO_SRV_READ) + ( nbData - 1 ) * sizeof(DEVIO_SRV_OBJECT) + 24,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, unsolicitedData);

		DevIOMemFree((PCHAR)unsolicitedData);
		eq.setGenericFlag("BlockDLsent");
	}
}

UIParser &operator>>( UIParser &uip, UIParser::Block_EL &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();

	if ( pos < len - 6)
	{
		DevIOTime timestamp;
		uip >> timestamp;	
		uip.rewind( 6 );
		BYTE day, month, year, hour, minute, second;
		uip >> day >> month >> year >> hour >> minute >> second;
		os  << "(" << std::setw(2) << std::setfill('0') << (USHORT)day << "/"
			<< std::setw(2) << std::setfill('0') << (USHORT)month << "/"
			<< std::setw(2) << std::setfill('0') << (USHORT)year << " "
			<< std::setw(2) << std::setfill('0') << (USHORT)hour << ":"
			<< std::setw(2) << std::setfill('0') << (USHORT)minute << ":"
			<< std::setw(2) << std::setfill('0') << (USHORT)second << ") ";
		pos += 6;
		while ( pos < len - 2 )
		{		
			UIParser::Block_EL::Data d;
			d.time = timestamp;
			USHORT info;
			uip >> info;
			d.number = info>>4;
			d.analog = (info & 4) != 0;
			d.output = (info & 1) != 0;
			pos += 2;
			os << (d.analog ? "A":"D") << (d.output ? "O":"I") << d.number << "=";
		
			switch (info & 0x06)
			{
			case 2://01 bool

				if ( pos <= len - 1)
				{
					BYTE boolValue;

					uip >> boolValue;
					d.b = (boolValue == 0xFF ? true : false);
					pos += 1;
					os << (d.b ? 1 : 0) << " ";

				}
				break;

			case 4://10 double
			
				if ( pos <= len - 8 )
				{
					double doubleValue;	
					uip >> doubleValue;
					d.d = doubleValue;
					os << d.d << " ";
					pos += 8;
				}
				break;

			case 6://11 float
				if ( pos <= len - 4 )
				{
					float floatValue;	
					uip >> floatValue;
					d.d = floatValue;
					os << d.d << " ";
					pos += 4;
				}
				break;

			default:
				throw UIParser::UnknownBlock( b.type(), b.dataLength() );
				break;
			}
			
			
		
			b.m_data.push_back( d );
		}
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_GL &b )
{
	if ( b.dataLength() != 5 )
		throw UIParser::UnknownBlock( b.type(), b.dataLength() );

	uip >> uip.m_stationNameLength;
	uip >> uip.m_namesLength[Equipment::DIGITAL_INPUT];
	uip.m_namesLength[Equipment::ANALOG_OUTPUT] = uip.m_namesLength[Equipment::ANALOG_OUTPUT] = 
			uip.m_namesLength[Equipment::DIGITAL_OUTPUT] = uip.m_namesLength[Equipment::DIGITAL_INPUT];
	uip >> uip.m_suffixesLength[Equipment::ANALOG_INPUT];
	uip >> uip.m_suffixesLength[Equipment::DIGITAL_INPUT];
	uip.m_suffixesLength[Equipment::ANALOG_OUTPUT] = uip.m_suffixesLength[Equipment::ANALOG_INPUT];
	uip.m_suffixesLength[Equipment::DIGITAL_OUTPUT] = uip.m_suffixesLength[Equipment::DIGITAL_INPUT];	
	uip >> uip.m_nbMaxPeriodesDerog;


	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %d %d %d %d %d") % b.type() % b.dataLength()
		% (USHORT)uip.m_stationNameLength
		% (USHORT)uip.m_namesLength[Equipment::DIGITAL_INPUT]
		% (USHORT)uip.m_suffixesLength[Equipment::ANALOG_INPUT]
		% (USHORT)uip.m_suffixesLength[Equipment::DIGITAL_INPUT]
		% (USHORT)uip.m_nbMaxPeriodesDerog;

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_IL &b )
{

	if ( b.dataLength() != (10+uip.m_stationNameLength+100 ))
		throw UIParser::UnknownBlock( b.type(), b.dataLength() );
	
	b.serialnumber.assign( 10, ' ' );
	uip >> b.serialnumber; uip.strip( b.serialnumber );

	b.stationName.assign( uip.m_stationNameLength, ' ' );
	uip >> b.stationName; uip.strip( b.stationName );

	b.text.assign( 100, ' ' );
	uip >> b.text; uip.strip( b.text );



	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();

	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_JL &b )
{
	if ( b.dataLength() < 3 )
		throw UIParser::UnknownBlock( b.type(), b.dataLength() );

	std::ostringstream os;
	USHORT pos = 0;
	while ( pos < b.dataLength() - 2 )
	{
		UIParser::Block_JL::Data d;
		BYTE size;
		uip >> d.type >> size;
		pos += 2;

		os << (USHORT)d.type << " " << (USHORT)size;

		BYTE i;
		for ( i = 0; i < size && pos < b.dataLength(); ++i )
		{
			BYTE v;
			uip >> v;
			d.value.push_back( v );
			os << " " << std::hex << std::setw(2) << std::setfill('0') << (USHORT)v;
			pos += 1;
		}
		b.m_data.push_back( d );
		os << "|";
		if ( i != size )
		{
			throw UIParser::UnknownBlock( b.type(), b.dataLength() );
		}
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

void UIParser::Block_JL::sendUnsolicited( Equipment &eq ) const
{
	if ( !eq.discoverTC() )
		return;

	USHORT paramType = -1;
	BYTE paramData;
	for ( size_t i = 0; i < m_data.size(); ++i )
	{
		if ( m_data[i].type == 0 && m_data[i].value.size() == 1 )
		{
			paramType = 0;
			paramData = m_data[i].value[ 0 ];
		}
	}
	if ( paramType != 0 )
		return;

	DEVIO_SRV_READ unsolicitedData;
	memset( &unsolicitedData, 0, sizeof(DEVIO_SRV_READ) );

	unsolicitedData.hEquipmentHandle = DEVIO_NO_HANDLE;
	unsolicitedData.hBlocHandle = DEVIO_NO_HANDLE ;
	unsolicitedData.usNumberOfData = 1;

	eq.id.equipmentAddress.copy( (PSZ)unsolicitedData.aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );

	strcpy( (PSZ)unsolicitedData.aucBlocAddress, "Infos_PL" );

	unsolicitedData.usBlocTypeIO = DEVIO_INPUT;
	unsolicitedData.sObject[0].usTypeIO = DEVIO_INPUT;
	unsolicitedData.sObject[0].sTime = DevIOTime::now();	
	strcpy( (PSZ)unsolicitedData.sObject[0].aucAddress , "INFO0" );
	unsolicitedData.sObject[0].usType = DEVIO_DATA_USHORT;
	unsolicitedData.sObject[0].sValue.us = 934 - paramData;

	DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
						(USHORT)DEVIO_RID_UNSOLLICITED_READ,
						(PVOID)&unsolicitedData,
						(ULONG)sizeof( DEVIO_SRV_READ ) ,
						(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);
	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &unsolicitedData);
}


UIParser &operator>>( UIParser &uip, UIParser::Block_pK &b )
{
	std::ostringstream os;
	INT len = b.dataLength();
	while ( len > 0 )
	{
		std::vector<USHORT> v_us;
		USHORT infoNumber;
		uip >> infoNumber;
		os << infoNumber << " ";
		v_us.push_back(infoNumber);
		for ( int i = 0; i < ( 7 * 4 * 4 ); i++ )
		{
			BYTE b;
			uip >> b;
			v_us.push_back((USHORT) b);
		}
		b.m_data.push_back(v_us);
		len -= 114; 
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_Q &b )
{
	// Chaines longueur fixe
	INT len = b.dataLength();

	std::ostringstream oss;
	while ( len > 0 )
	{
		USHORT parameterSize = 5;
		if ( b.type() == 'Q' )
		{
			uip >> parameterSize; 
			len -= 2;
		}
		len -= parameterSize;
		if ( len < 0 ) 
			throw UIParser::UnknownBlock( b.type(), b.dataLength() );
		
		if (parameterSize)
		{
			USHORT info;
			uip >> info;
			UIParser::Block_Q::Data d;
			d.number = info>>4;
			d.archive = (info & 8) != 0;
			d.allowedWriting = (info & 4) != 0;
			d.analog = (info & 2) != 0;
			d.output = (info & 1) != 0;

			oss << (d.analog?"A":"D") << (d.output?"O":"I") << d.number << (d.archive?",":",No ") << "Archive" << (d.allowedWriting?",":",Not ") << "Writable,";

			if ( uip.m_namesLength[Equipment::DIGITAL_INPUT] != 0 )
			{
				d.name.assign( uip.m_namesLength[Equipment::DIGITAL_INPUT], ' ' );
				uip >> d.name ; uip.strip( d.name );
				oss << d.name << ",";
			}
			if ( d.analog && uip.m_suffixesLength[Equipment::ANALOG_INPUT] != 0 )
			{
				d.unit.assign(uip.m_suffixesLength[Equipment::ANALOG_INPUT], ' ');
				uip >> d.unit ; uip.strip( d.unit );
				oss << d.name << ",";
			}
			if ( !d.analog && uip.m_suffixesLength[Equipment::DIGITAL_INPUT] != 0 )
			{
				d.downState.assign(uip.m_suffixesLength[Equipment::DIGITAL_INPUT], ' ');
				uip >> d.downState ; uip.strip( d.downState );
				d.upState.assign( uip.m_suffixesLength[Equipment::DIGITAL_INPUT], ' ');
				uip >> d.upState ; uip.strip( d.upState );
				oss << d.downState << "," << d.upState << ",";
			}
			if ( d.analog && d.output )
			{
				uip >> d.minValue >> d.maxValue; 
				oss << d.minValue << "," << d.maxValue << ",";
			}
			USHORT reserved;
			uip >> d.associedExploitParam >> reserved;
			oss << (USHORT)d.associedExploitParam << " | ";
			b.m_data.push_back( d );
		}
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % oss.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_q &b )
{
	// Chaine format C, pas d'espaces en fin, donc comme block_Q mais sans assign ni strip
	INT len = b.dataLength();

	std::ostringstream oss;
	while ( len > 0 )
	{
		USHORT parameterSize;
		uip >> parameterSize; 
		len -= (2 + parameterSize);
		if ( len < 0 ) 
			throw UIParser::UnknownBlock( b.type(), b.dataLength() );

		if ( parameterSize )
		{
			USHORT info;
			uip >> info;
			UIParser::Block_Q::Data d;
			d.number = info>>4;
			d.archive = (info & 8) != 0;
			d.allowedWriting = (info & 4) != 0;
			d.analog = (info & 2) != 0;
			d.output = (info & 1) != 0;

			uip >> d.name;
			oss << (d.analog?"A":"D") << (d.output?"O":"I") << d.number << (d.archive?",":",No ") << "Archive" << (d.allowedWriting?",":",Not ") << "Writable," << d.name << ",";

			if(d.analog)
			{
				uip >> d.unit;
				oss << d.unit << ",";
				if(d.output)
				{
					uip >> d.minValue >> d.maxValue;
					oss << d.minValue << "," << d.maxValue << ",";
				}
			}
			else
			{
				uip >> d.downState;
				uip >> d.upState;
				oss << d.downState << "," << d.upState << ",";
			}
			USHORT reserved;
			uip >> d.associedExploitParam >> reserved;
			oss << (USHORT)d.associedExploitParam << " | ";
			b.m_data.push_back( d );
		}
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % oss.str().c_str();
	return uip;
}




UIParser &operator>>( UIParser &uip, UIParser::Block_rL &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 8 )
	{
		std::vector<USHORT> v_us;
		for(int i=0; i < 4;i++)
		{
			USHORT us;
			uip >> us;
			v_us.push_back(us);
			os << us << " ";
		}
		os << "| ";
		b.m_data.push_back(v_us);
		pos += 8; 
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}
UIParser &operator>>( UIParser &uip, UIParser::Block_R &b )
{
	if ( b.dataLength() != 2 )
		throw UIParser::UnknownBlock( b.type(), b.dataLength() );

	uip >> b.wakeUpHour >> b.wakeUpMinute;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();
	return uip;
}
UIParser &operator>>( UIParser &uip, UIParser::Block_t &b )
{
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 4 )
	{
		UIParser::Block_t::Data d;
		uip >> d.desti; 
		pos += 2;
		BYTE byValid;
		uip >> byValid;
		d.valid = byValid == 0xFF ? true : false; 
		pos += 1;
		BYTE byLen;
		uip >> byLen;
		pos += 1;
		if ( byLen )
		{
			if ( pos <= len - byLen )
			{
				d.number.assign( byLen, ' ' );
				uip >> d.number; uip.strip( d.number );
			}
			else
			{
				throw UIParser::UnknownBlock( b.type(), b.dataLength() );
			}

			pos += byLen;
		}
		b.m_data.push_back(d);
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_u &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 10 )
	{
		std::vector<USHORT> v_us;
		USHORT infoNumber;
		uip >> infoNumber;
		v_us.push_back(infoNumber);
		os << infoNumber << " ";

		for ( int i = 0; i < 8; i++ )
		{
			BYTE b;
			uip >> b;
			v_us.push_back((USHORT) b);
			os << (USHORT) b << " ";
		}
		os << ", ";
		b.m_data.push_back(v_us);
		pos += 10; 
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_ZL &b )
{
	if ( b.dataLength() != 2 )
		throw UIParser::UnknownBlock( b.type(), b.dataLength() );

	uip >> b.configDataMax >> b.configDataCurrent;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_H &b )
{
	if ( b.dataLength() < 15 )
		throw UIParser::UnknownBlock( b.type(), b.dataLength() );

	DevIOTime time;
	uip >> time;
	uip.rewind( 6 );
	BYTE day, month, year, hour, minute, second;
	uip >> day >> month >> year >> hour >> minute >> second;
	std::ostringstream os;
	os  << "(" << std::setw(2) << std::setfill('0') << (USHORT)day << "/"
		<< std::setw(2) << std::setfill('0') << (USHORT)month << "/"
		<< std::setw(2) << std::setfill('0') << (USHORT)year << " "
		<< std::setw(2) << std::setfill('0') << (USHORT)hour << ":"
		<< std::setw(2) << std::setfill('0') << (USHORT)minute << ":"
		<< std::setw(2) << std::setfill('0') << (USHORT)second << ") ";

	USHORT info, period;
	float coeff;
	uip >> info >> period >> coeff;
	b.analog = ( info & 6 ) != 2;
	b.output = ( info & 1 ) != 0;
	b.number = info >> 4;

	os << "A" << (b.output?"O":"I") << b.number << " " << period << " " << coeff << " ";

	USHORT len = 14;
	switch ( info & 6 )
	{
	case 0: // 16 bits
		while ( len < b.dataLength() )
		{
			UIParser::Block_H::Data d;
			d.time = time;
			USHORT v;
			uip >> v;
			d.value = double(v) * coeff;
			os << d.value << " ";

			b.data.push_back( d );

			time = time + DevIODuration( period * 60 );
			len += sizeof( USHORT );
		}
		break;
	case 6: // 32 bits float
		while ( len < b.dataLength() )
		{
			UIParser::Block_H::Data d;
			d.time = time;
			float v;
			uip >> v;
			d.value = double(v) * coeff;
			os << d.value << " ";

			b.data.push_back( d );

			time = time + DevIODuration( period * 60 );
			len += sizeof( float );
		}
		break;
	case 4: // 64 bits double
		while ( len < b.dataLength() )
		{
			UIParser::Block_H::Data d;
			d.time = time;
			double v;
			uip >> v;
			d.value = double(v) * coeff;
			os << d.value << " ";

			b.data.push_back( d );

			time = time + DevIODuration( period * 60 );
			len += sizeof( double );
		}
		break;
	case 2: // bool
		while ( len < b.dataLength() )
		{
			UIParser::Block_H::Data d;
			d.time = time;
			BYTE v;
			uip >> v;
			d.value = ( v == 0 ? 0.0 : 1.0 );
			os << d.value << " ";

			b.data.push_back( d );

			time = time + DevIODuration( period * 60 );
			len += sizeof( BYTE );
		}
		break;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_T &b )
{
	if ( b.dataLength() < 18 )
		throw UIParser::UnknownBlock( b.type(), b.dataLength() );

	std::ostringstream os;
	DevIOTime time;
	uip >> time;
	uip.rewind( 6 );
	BYTE day, month, year, hour, minute, second;
	uip >> day >> month >> year >> hour >> minute >> second;
	os  << "(" << std::setw(2) << std::setfill('0') << (USHORT)day << "/"
		<< std::setw(2) << std::setfill('0') << (USHORT)month << "/"
		<< std::setw(2) << std::setfill('0') << (USHORT)year << " "
		<< std::setw(2) << std::setfill('0') << (USHORT)hour << ":"
		<< std::setw(2) << std::setfill('0') << (USHORT)minute << ":"
		<< std::setw(2) << std::setfill('0') << (USHORT)second << ") ";

	USHORT info, period;
	float coeff;
	ULONG initial;
	uip >> info >> period >> coeff >> initial;
	b.output = ( info & 1 ) != 0;
	b.number = info >> 4;

	os << "A" << (b.output?"O":"I") << b.number << " " << period << " " << coeff << " " << initial << " ";

	UIParser::Block_T::Data d;

	d.time = time;
	d.value = double( initial ) * coeff;
	b.data.push_back( d );

	USHORT len = 18;
	while ( len < b.dataLength() )
	{
		BYTE t;
		uip >> t;
		ULONG v = ( t & 0x3F );
		if ( ( t & 0xC0 ) == 0x40 ) // 6 bits
		{
			// Rien d'autre
			len += 1;
		}
		else if ( ( t & 0xC0 ) == 0x80 ) // 14 bits
		{
			uip >> t;
			v = v * 256 + t;
			len += 2;
		}
		else if ( ( t & 0xC0 ) == 0xC0 ) // 22 bits
		{
			uip >> t;
			v = v * 256 + t;
			uip >> t;
			v = v * 256 + t;
			len += 3;
		}
		else
		{
			// Pb
			throw UIParser::UnknownBlock( b.type(), b.dataLength() );
		}

		os << v << " ";

		initial += v;
		time = time + DevIODuration( period * 60 );

		d.time = time;
		d.value = double(initial) * coeff;
		b.data.push_back( d );
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}



void UIParser::strip( std::string &s )
{
	std::string::size_type l = s.length();
	while ( l > 0 && s[ l - 1 ] == ' ' )
		s.erase( --l );
}

} }
