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
#pragma warning( disable: 4275 4786 4018)
#include "stdafx.h"

#include <sstream>
#include <iomanip>

//#include "Helpers.h"

namespace DevIO { namespace LacbusPCIE
{
LacbusPCParser::LacbusPCParser(BYTE aMsgType)
: m_msgType( aMsgType )
{
	reset();
}

LacbusPCParser::~LacbusPCParser()
{
	reset();
}

void LacbusPCParser::reset()
{
	m_gpos = 0;
	m_length = 0;
	m_buffer.reset();
}

LacbusPCParser &LacbusPCParser::operator>>( char &v )
{
	if ( m_gpos > m_length - 1 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ];
	return *this;
}

LacbusPCParser &LacbusPCParser::operator>>( unsigned char &v )
{
	if ( m_gpos > m_length - 1 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ];
	return *this;
}

LacbusPCParser &LacbusPCParser::operator>>( unsigned short &v )
{
	if ( m_gpos > m_length - 2 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ] * 256;
	v += m_buffer[ m_gpos++ ];
	return *this;
}

LacbusPCParser &LacbusPCParser::operator>>( unsigned long &v )
{
	if ( m_gpos > m_length - 4 )
		throw MissingData();

	v = m_buffer[ m_gpos++ ];
	v = v * 256 + m_buffer[ m_gpos++ ];
	v = v * 256 + m_buffer[ m_gpos++ ];
	v = v * 256 + m_buffer[ m_gpos++ ];
	return *this;
}


LacbusPCParser &LacbusPCParser::operator>>( float &v )
{
	union {
		unsigned long l;
		float f;
	} u;
	*this >> u.l;
	v = u.f;
	return *this;
}

LacbusPCParser &LacbusPCParser::operator>>( double &v )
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

LacbusPCMsg &operator>>( LacbusPCMsg &ls, LacbusPCParser &ps )
{
	unsigned char *tmp = new unsigned char[ ls.usLenData ];
	
	memcpy( tmp , ls.pData, ls.usLenData );
	ps.m_length += ls.usLenData;
	ps.m_buffer.reset( tmp );

	return ls;
}



LacbusPCParser &operator>>( LacbusPCParser &p, LacbusPCParser::Block_Unknown &b )
{
	int len = (int)b.dataLength();
	std::ostringstream os;
	while ( len >= 1 )
	{
		UCHAR v;
		p >> v;
		os << std::hex << std::setw(2) << std::setfill( '0' ) << (USHORT)v;
		b.m_data.push_back( v );

		len -= 1;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW,"\n  Unknown block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();

	return p;
}

LacbusPCParser &operator>>( LacbusPCParser &p, LacbusPCParser::Block_B &b )
{
	std::ostringstream os;
	BYTE byte;
	USHORT i=1;
	while( i < b.dataLength() )
	{
		LacbusPCParser::Block_B::Data d;
		p >> d.usNumData >> d.byDataType;
		i +=3 ;
		
		switch(d.byDataType)
		{
			case 1:		
				p >> byte;
				if(byte == 0xFF)
					d.value.b = true;
				else if(byte == 0x00)
					d.value.b = false;
				else
					throw LacbusPCParser::UnknownData();				
				os << "EL" << d.usNumData << "=" << (d.value.b? "1" : "0") << " ";	
				i += 1 ;
				break;
			case 2:
				p >> d.value.d;
				os << "EN" << d.usNumData << "(64b)=" << std::setprecision(20) << d.value.d << " ";
				i += 8 ;
				break;
			case 3:
				p >> d.value.f;
				i += 4 ;
				os << "EN" << d.usNumData << "(32b)=" << std::setprecision(20) << d.value.f << " ";
				break;
			default:
				throw LacbusPCParser::UnknownData();
				break;
		}
		b.m_data.push_back( d );	
	}
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE,"\n  Block %c - length %u - %s") % b.type() % b.dataLength() % os.str().c_str();

	return p;
}

LacbusPCParser &LacbusPCParser::operator>>( LacbusPCParser::BlockPtr &b )
{
	unsigned char blockType;
	unsigned short blockLength;

	*this >> blockType;
	*this >> blockLength;


#define DECODE_BLOCK( c, t ) \
	case c: \
		b.reset( new Block_ ## t( blockLength ) ); \
		*this >> *static_cast<Block_ ## t*>( b.get() ); \
		break;

	switch ( blockType )
	{
		DECODE_BLOCK( 'B', B );
		default:
			b.reset( new Block_Unknown( blockType, blockLength ) );
			*this >> *static_cast<Block_Unknown*>( b.get() );
	}

	return *this;
}
}}

