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

#define EPOCH_SEVME			631152000L // Selon mail de smu@sevme.com le mardi 26 novembre 2019 11:28

namespace DevIO { namespace SevbusIE {

void SevmeToTime(DevIOTime& t)
{
	// Utilisation de gmtime(utc)/mktime(local) pour prendre en compte le fait que l'epoch SiS est locale
	//  1065359400, 05/10/2023 13:10:00
	//  1065364320, 05/10/2023 14:32:00
	//  1070638800, 05/12/2023 15:40:00
	//  1070632500, 05/12/2023 13:55:00
	//
	time_t ulTime = t.ulTimeT + EPOCH_SEVME;
	struct tm* ts = gmtime(&ulTime), tsv;
	if (ts != 0)
	{
		tsv = *ts;
		tsv.tm_isdst = -1; // La version 64bit ajuste l'heure si tm_isdst == 0
		ulTime = mktime(&tsv);
	}
	else
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Illegal timestamp : %lu (corrected : %lu)") % t.ulTimeT % ulTime;

	t.ulTimeT = ulTime;
}

UIParser::UIParser()
	: m_UI( 0 )
{
	reset();

	m_stationNameLength = 0;

	for ( int i = 0; i < Equipment::LAST_VARIABLE_KIND; ++i )
	{
		m_namesLength[i] = 0;
		m_suffixesLength[i] = 0;
	}
}

UIParser::UIParser( const char *allowedBlocks, BYTE ui )
	: /* m_allowedBlocks( allowedBlocks ) // Suppression de la gestion des blocs autorisés
	, */ m_UI( ui )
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
	if ( m_gpos > m_length - 1 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ];
	return *this;
}

UIParser &UIParser::operator>>( unsigned char &v )
{
	if ( m_gpos > m_length - 1 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ];
	return *this;
}

UIParser &UIParser::operator>>( unsigned short &v )
{
	if ( m_gpos > m_length - 2 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ] * 256;
	v += m_buffer[ m_gpos++ ];
	return *this;
}

UIParser &UIParser::operator>>( unsigned long &v )
{
	if ( m_gpos > m_length - 4 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ];
	v = v * 256 + m_buffer[ m_gpos++ ];
	v = v * 256 + m_buffer[ m_gpos++ ];
	v = v * 256 + m_buffer[ m_gpos++ ];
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
		for ( int i = 0; i < s.length(); ++i )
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

	v.ulTimeT = mktime( &sTm );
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

#define DECODE_BLOCK_IB( c, t ) \
	case c: \
		switch(m_UI) { \
		case 'I': \
			b.reset( new Block_ ## t( blockLength ) ); \
			*this >> *static_cast<Block_ ## t*>( b.get() ); \
			break; \
		case 'B': \
			b.reset( new Block_ ## t ## B( blockLength ) ); \
			*this >> *static_cast<Block_ ## t ## B*>( b.get() ); \
			break; \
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

	switch ( blockType )
	{
	// Sofbus UI_I block
	DECODE_BLOCK( 'L', L );
	DECODE_BLOCK( 'M', M );
	DECODE_BLOCK( 'N', N );
	DECODE_BLOCK( 'S', S );

	DECODE_BLOCK_HB( 'A', A );
	DECODE_BLOCK_HB( 'B', B );
	DECODE_BLOCK_HB( 'C', C );
	DECODE_BLOCK( 'D', D );
	DECODE_BLOCK_HB( 'E', E );
	DECODE_BLOCK_HB( 'F', F );
	DECODE_BLOCK_HB( 'G', G );
	DECODE_BLOCK( 'H' , H );
	DECODE_BLOCK( 'I', I );
	DECODE_BLOCK( 'R' , R );
	DECODE_BLOCK( 'T' , T );

	DECODE_BLOCK_HB( 'a', a );
	DECODE_BLOCK( 'b', b );
	DECODE_BLOCK( 'c', c );
	DECODE_BLOCK( 'g', g );
	DECODE_BLOCK( 'i', i );
	DECODE_BLOCK( 'l', l );
	DECODE_BLOCK_IB( 'm', m );
	DECODE_BLOCK( 'n', s );
	DECODE_BLOCK( 'o', s );
	DECODE_BLOCK( 's', s );
	DECODE_BLOCK( 'u', u );
	DECODE_BLOCK( 'v', v );
	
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

UIParser &operator>>( UIParser &uip, UIParser::Block_BH &b )
{
	std::ostringstream os;

	for ( int i = 0; i < b.dataLength(); i += 9 )
	{
		UIParser::Block_BH::Data d;
		BYTE dest, exploit;
		ULONG sevTime;
		uip >> sevTime >> d.info >> d.number >> dest >> exploit;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);

		/*
		uip >> d.info >> d.val;
		d.time = timestamp;
		b.m_data.push_back( d );
		os << b.variableAddress( b.m_data.size()-1, b.hasAlarm() );
		if ( b.hasNumber( b.m_data.size()-1 ) )
			os << b.number( b.m_data.size()-1 );
		USHORT v;
		b.value( b.m_data.size()-1, v );
		os << "=" << v << " ";
		*/
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();

	return uip;
}

const char *UIParser::Block_BH::variableAddress( int i, bool a ) const
{
	const char *addresses[] = {
		"TSAlarm",		// 0
		"TSAlarm",		// 1
	};

	const char *n = "TS";
	if ( a && i < m_data.size() && m_data[i].info < sizeof addresses / sizeof addresses[0] )
	{
		n = addresses[m_data[i].info];
	}
	return n;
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

		len -= ( uip.position() - before );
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

		len -= ( uip.position() - before );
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

		len -= ( uip.position() - before );
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u") % b.type() % b.dataLength();

	return uip;
}

//LACBUS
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
	b.m_data.push_back( d );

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
		b.m_data.push_back( d );
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_AH &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 7 )
	{
		UIParser::Block_AH::Data d;
		ULONG sevTime;
		uip >> sevTime >> d.number >> d.value;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);
		if (pos != 0)
			os << ", " ;
		os << d.time.ulTimeT << " " << d.number << " " << d.value;
		pos += 9;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_aH &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 9 )
	{
		UIParser::Block_aH::Data d;
		ULONG sevTime;
		uip >> sevTime >> d.number >> d.value;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);
		if (pos != 0)
			os << ", " ;
		os << d.time.ulTimeT << " " << (int)d.number << " " << d.value;
		pos += 9;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_CH &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 7 )
	{
		UIParser::Block_CH::Data d;
		ULONG sevTime;
		uip >> sevTime >> d.number >> d.value;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);
		if (pos != 0)
			os << ", " ;
		os << d.time.ulTimeT << " " << d.number << " " << (int)d.value;
		pos += 7;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_EH &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 9 )
	{
		UIParser::Block_EH::Data d;
		ULONG sevTime;
		uip >> sevTime >> d.number >> d.value;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);
		if (pos != 0)
			os << ", " ;
		os << d.time.ulTimeT << " " << (USHORT)d.number << " " << d.value;
		pos += 9;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_aB &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 21 )
	{
		UIParser::Block_aB::Data d;
		ULONG sevTime;
		uip >> sevTime >> d.number >> d.average >> d.minimum >> d.minTimePrim >> d.minTimeSec >> d.maximum >> d.maxTimePrim >> d.maxTimeSec;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);
		if (pos != 0)
			os << ", " ;
		os << d.time.ulTimeT << " " << (USHORT)d.number << " " << d.average << "/"
									<< d.minimum << "/" << (USHORT)d.minTimePrim << ":" << (USHORT)d.minTimeSec << "/"
									<< d.maximum << "/" << (USHORT)d.maxTimePrim << ":" << (USHORT)d.maxTimeSec;
		pos += 21;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_AB &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 15 )
	{
		UIParser::Block_AB::Data d;
		ULONG sevTime;
		uip >> sevTime >> d.number >> d.average >> d.minimum >> d.minTimePrim >> d.minTimeSec >> d.maximum >> d.maxTimePrim >> d.maxTimeSec;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);
		if (pos != 0)
			os << ", " ;
		os << d.time.ulTimeT << " " << (USHORT)d.number << " " << d.average << "/"
									<< d.minimum << "/" << (USHORT)d.minTimePrim << ":" << (USHORT)d.minTimeSec << "/"
									<< d.maximum << "/" << (USHORT)d.maxTimePrim << ":" << (USHORT)d.maxTimeSec;
		pos += 15;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_CB &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 13 )
	{
		UIParser::Block_CB::Data d;
		ULONG sevTime;
		uip >> sevTime >> d.number >> d.index >> d.daily;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);
		if (pos != 0)
			os << ", " ;
		os << d.time.ulTimeT << " " << (USHORT)d.number << " " << d.index << "/" << d.daily;
		pos += 13;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_D &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 17 )
	{
		UIParser::Block_D::Data d;
		ULONG sevTime;
		uip >> sevTime >> d.number >> d.index >> d.onHours >> d.offHours;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);
		if (pos != 0)
			os << ", " ;
		os << d.time.ulTimeT << " " << (USHORT)d.number << " " << d.index << "/" << d.onHours << "/" << d.offHours;
		pos += 17;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_EB &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 21 )
	{
		UIParser::Block_EB::Data d;
		ULONG sevTime;
		uip >> sevTime >> d.number >> d.index >> d.onHours >> d.offHours >> d.peakHours;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);
		if (pos != 0)
			os << ", " ;
		os << d.time.ulTimeT << " " << (USHORT)d.number << " " << d.index << "/" << d.onHours << "/" << d.offHours << "/" << d.peakHours;
		pos += 21;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_mB &b )
{
	std::ostringstream os;
	USHORT pos = 0, len = b.dataLength();
	while ( pos <= len - 63 )
	{
		UIParser::Block_mB::Data d;
		ULONG sevTime;
		uip >> sevTime
			>> d.number
			>> d.avrPress
			>> d.avrTemp
			>> d.mesuredVol
			>> d.baseVol
			>> d.mesuredVolAlrm
			>> d.baseVolAlrm
			>> d.mesuredIndex
			>> d.baseIndex
			>> d.mesuredIndexAlrm
			>> d.baseIndexAlrm
			>> d.tpsArret;
		d.time.ulTimeT = sevTime;
		SevmeToTime(d.time);
		b.m_data.push_back(d);
//		if (pos != 0)
//			os << ", " ;
//		os << d.time.ulTimeT << " " << (USHORT)d.number << " " << d.index << "/" << d.onHours << "/" << d.offHours << "/" << d.peakHours;
		pos += 63;
	}
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_m &b )
{
	std::ostringstream oss;
	int len = (int)b.dataLength();
	while ( len >= 4 )
	{
		float v;
		uip >> v;
		if (!b.m_data.empty()) oss << ", ";
		oss << v;
		b.m_data.push_back( v );
		len -= 4;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % oss.str().c_str();
	return uip;
}

UIParser &operator>>( UIParser &uip, UIParser::Block_I &b )
{
	std::ostringstream oss;
	int i = 1;
	int len = (int)b.dataLength();
	while ( len >= 24 )
	{
		float vhc, vhp, vdc, vdp, vmc, vmp;
		uip >> vhc >> vdc >> vmc >> vhp >> vdp >> vmp;
		UIParser::Block_I::Data data;
		data.volHorCur = vhc;
		data.volHorPrec = vhp;
		data.volJouCur = vdc;
		data.volJouPrec = vdp;
		data.volMenCur = vmc;
		data.volMenPrec = vmp;

		if (!b.m_data.empty()) oss << ", ";
		oss << i << ": ";
		oss << vhc << " " << vdc << " " << vmc << " " << vhp << " " << vdp << " " << vmp;

		b.m_data.push_back( data );
		len -= 24;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Block %c - length %u - %s") % b.type() % b.dataLength() % oss.str().c_str();
	return uip;
}

void UIParser::strip( std::string &s )
{
	std::string::size_type l = s.length();
	while ( l > 0 && s[ l - 1 ] == ' ' )
		s.erase( --l );
}

} }
