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

#include "stdafx.h"


namespace DevIO { namespace LacbusPCIE {

LacbusPCMsg &LacbusPCMsg::operator>>( char &c )
{
	if ( m_gpos > m_payloadsize - 1 )
		throw MissingData();

	c = m_payload[ m_gpos++ ];

	return *this;
}

LacbusPCMsg &LacbusPCMsg::operator>>( unsigned char &c )
{
	if ( m_gpos > m_payloadsize - 1 )
		throw MissingData();

	c = m_payload[ m_gpos++ ];

	return *this;
}

LacbusPCMsg &LacbusPCMsg::operator>>( unsigned short &us )
{
	if ( m_gpos > m_payloadsize - 2 )
		throw MissingData();

	((unsigned char *)&us)[1] = m_payload[ m_gpos++ ];
	((unsigned char *)&us)[0] = m_payload[ m_gpos++ ];

	return *this;
}

LacbusPCMsg &LacbusPCMsg::operator>>( std::string &s )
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

LacbusPCMsg &LacbusPCMsg::operator>>( HeaderLacbusPC &hl )
{
	hl.PhoneNumber.assign(m_PhoneNumberLength,' ');

	*this >> hl.HeaderLen
			>> hl.LacbusPCVersion
			>> hl.ProtocoleSousJacent
			>> hl.MsgType
			>> hl.RTUnumber
			>> hl.PhoneNumber
			>> hl.MsgSize;

	return *this;
}
LacbusPCMsg &LacbusPCMsg::operator<<( char c )
{
	m_payload[ m_ppos++ ] = c;

	return *this;
}


LacbusPCMsg &LacbusPCMsg::operator<<( unsigned char c )
{
	m_payload[ m_ppos++ ] = c;

	return *this;
}

LacbusPCMsg &LacbusPCMsg::operator<<( unsigned short us )
{
	m_payload[ m_ppos++ ] = ((unsigned char *)&us)[1];
	m_payload[ m_ppos++ ] = ((unsigned char *)&us)[0];

	return *this;
}


LacbusPCMsg &LacbusPCMsg::operator<<( const std::string &s )
{
	
	for ( int i = 0; i < s.length(); ++i )
	{
		*this << BYTE( s[i] );
	}
	return *this;
}

LacbusPCMsg &LacbusPCMsg::operator<<( HeaderLacbusPC &hl )
{
	*this << hl.HeaderLen
		  << hl.LacbusPCVersion
		  << hl.ProtocoleSousJacent
		  << hl.MsgType
		  << hl.RTUnumber
		  << hl.PhoneNumber
		  << hl.MsgSize;

	return *this;
}

LacbusPCMsg &LacbusPCMsg::operator<<( UISerializer &us )
{
	*this << header;
	if( (us.lengthInBytes()+ m_ppos) > m_payloadsize)
		throw LacbusPCMsg::MissingData();

	memcpy(&(m_payload[m_ppos]),us.buffer(),us.lengthInBytes());
	m_ppos += us.lengthInBytes();

	return *this;
}

LacbusPCMsg::LacbusPCMsg( BlockList &blocks,USHORT aRtuNumber )
{
	 m_ppos = 0;
	 m_gpos = 0;
	 header.HeaderLen = 33;
	 header.LacbusPCVersion = 1;
	 header.ProtocoleSousJacent = LACBUS_PC_MODBUS;
	 if(aRtuNumber)
		header.MsgType = 'G';
	 else
		header.MsgType = 'P';
	 header.RTUnumber = aRtuNumber;
	 m_PhoneNumberLength = 25;
	 header.PhoneNumber.assign(m_PhoneNumberLength,' ');
	 header.MsgSize = 0;
	 for(int i=0;i < blocks.size();i++)
	 {
		 BlockPtr b = blocks[i];
		 header.MsgSize += b->length() + 3;	
	 } 
	 m_payloadsize = header.HeaderLen + header.MsgSize;
	 m_payload = new char[ m_payloadsize ];	
	 if( m_payload)	
		 m_mustFreePayload = true;
	 m_frame = NULL;
}

LacbusPCMsg::LacbusPCMsg( UISerializer &uis )
{
	 
	 m_ppos = 0;
	 m_gpos = 0;
	 header.HeaderLen = 33;
	 header.LacbusPCVersion = 1;
	 if(uis.isLacbusPL())
		header.ProtocoleSousJacent = LACBUS_RTU;
	 else
		header.ProtocoleSousJacent = SOFBUS_PL;
	 header.MsgType = 'C';
	 header.RTUnumber = uis.localStationNr();
	 m_PhoneNumberLength = 25;
	 header.PhoneNumber.assign(m_PhoneNumberLength,' ');
	 header.MsgSize = uis.lengthInBytes();
	 m_payloadsize = header.HeaderLen + uis.lengthInBytes();
	 m_payload = new char[ m_payloadsize ];	
	 if( m_payload)	
		 m_mustFreePayload = true;
	 m_frame = NULL;
}

LacbusPCMsg::LacbusPCMsg( VortexFrame      * frame )
{
	 m_PhoneNumberLength=25;
	 m_ppos = 0;
	 m_gpos = 0;
	 m_mustFreePayload = false;
	 m_frame = vortex_frame_copy	(	frame	 );
	 if(!m_frame)
		 m_isLacbusPcMsg = false;
	 else
	 {
		 m_payloadsize = vortex_frame_get_payload_size	( m_frame ); 	
		 if(m_payloadsize < 33)
			m_isLacbusPcMsg = false;
		 else
		 {
			m_payload = (PCHAR )vortex_frame_get_payload	(	m_frame	 );
			if(m_payload)
				m_isLacbusPcMsg = true;
			else
				m_isLacbusPcMsg = false;
		 }			 
	 }
}



LacbusPCMsg::~LacbusPCMsg( )
{
	if(m_mustFreePayload)
		delete m_payload;
	if(m_frame)
		vortex_frame_free(	m_frame	 );
}

std::string LacbusPCMsg::TraceHeaderAndDataZone()
{
	std::ostringstream oss;
	if(isReadyToSend())
		oss << "=> DOWN MSG"<< "|";
	if(m_frame != NULL)
		oss << "<= UP MSG:" << vortex_frame_get_msgno(m_frame) << "|";
	oss << "SIZE:" << m_payloadsize << "|";
	oss << "HEADER HeaderLen:" << (USHORT)header.HeaderLen 
		<< " Version:" << (USHORT) header.LacbusPCVersion;
	switch(header.ProtocoleSousJacent)
	{
		case LacbusPCMsg::ProtocoleSousJacent::LACBUS_PC_MODBUS :
			oss << " UnderProtocol:LACBUS_PC/MODBUS";			
			break;			
		case LacbusPCMsg::ProtocoleSousJacent::LACBUS_RTU :
			oss << " UnderProtocol:LACBUS_RTU";
			break;
		case LacbusPCMsg::ProtocoleSousJacent::SMS :
			oss << " UnderProtocol:SMS";
			break;
		case LacbusPCMsg::ProtocoleSousJacent::SOFBUS_PL :
			oss << " UnderProtocol:SOFBUS_PL";
			break;
		default:
			oss << " UnderProtocol:UNKNOWN";
			break;
	}
	oss << " MsgType:'" << header.MsgType << "'"
		<< " RTU:" << header.RTUnumber
		<< " Phone:" << header.PhoneNumber
		<< " DataSize:" << header.MsgSize << "|DATA:";
	for(int i=header.HeaderLen;i < m_payloadsize;i++)
	{
		BYTE b = m_payload[i];
		oss << std::hex << std::setw(2) << std::setfill( '0' ) << (USHORT) b;
	}
	oss << "|";
	return oss.str();
}

bool LacbusPCMsg::decodeHeaderAndDataZone()
{
	try{
		*this >> header;
	}
	catch ( MissingData &)
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n UP Exception Missing data for Header Msg number %d") % vortex_frame_get_msgno(m_frame);
		return false;
	}
	if(m_payloadsize != (int)(header.HeaderLen + header.MsgSize))
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED,"\n UP Error in msg(%d) message size (%d) !=  Header.HeaderLen(%d) + header.MsgSize(%d) )")
					% vortex_frame_get_msgno(m_frame) % m_payloadsize % header.HeaderLen,header.MsgSize;
		return false;
	}
	if(header.MsgSize)
	{
		
		usLenData = header.MsgSize;		
		pData = (PBYTE) &m_payload[header.HeaderLen]; 
	}
	else
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW,"\n UP Warning msg(%d) have no DATA )") % vortex_frame_get_msgno(m_frame) ;
		usLenData = 0; 
		pData = NULL;
	}
	return true;
	
}


LacbusPCMsg::Block::Block( char t )
	: m_type( t )
{
}

LacbusPCMsg::BlockH::BlockH( const FILETIME &t )
	: Block( 'H' )
	, m_time( t )
{
}

unsigned int LacbusPCMsg::BlockH::serialize( unsigned char *b,unsigned long l) const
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

	return length();
}

unsigned int LacbusPCMsg::BlockH::length() const
{
	return 6;
}

LacbusPCMsg::BlockC::BlockC( USHORT num, bool val )
	: Block( 'C' )
	, m_number( num )
	, m_boolval( val )
	, m_format( Equipment::InformationFormat::BOOL_VALUE)
{
}
 
LacbusPCMsg::BlockC::BlockC( USHORT num, double val )
	: Block( 'C' )
	, m_number( num )
	, m_doubleval( val )
	, m_format( Equipment::InformationFormat::DOOBLE_VALUE)
{
}
LacbusPCMsg::BlockC::BlockC( USHORT num, float val )
	: Block( 'C' )
	, m_number( num )
	, m_floatval( val )
	, m_format( Equipment::InformationFormat::FLOAT_VALUE)
{
}

unsigned int LacbusPCMsg::BlockC::length() const
{
	switch(m_format)
	{
		case Equipment::InformationFormat::BOOL_VALUE:
			return 4;
		case Equipment::InformationFormat::DOOBLE_VALUE:
			return 11;
		case Equipment::InformationFormat::FLOAT_VALUE:
			return 7;
		default:
			return 11;
	}
}

unsigned int LacbusPCMsg::BlockC::serialize( unsigned char *b, unsigned long l) const
{
	if ( l < length() )
		return 0;

	b[0] = m_number >> 8;
    b[1] = m_number & 0xFF;
	b[2] =(BYTE) m_format;
	if ( m_format == Equipment::InformationFormat::BOOL_VALUE)
	{
		b[ 3 ] = ( m_boolval ? 0xFF : 0x00 );
	}
	else if(m_format == Equipment::InformationFormat::DOOBLE_VALUE)
	{
		b[ 3 ] = byd[7];
		b[ 4 ] = byd[6];
		b[ 5 ] = byd[5];
		b[ 6 ] = byd[4];
		b[ 7 ] = byd[3];
		b[ 8 ] = byd[2];
		b[ 9 ] = byd[1];
		b[ 10] = byd[0];
	}
	else 
	{
		b[ 3 ] = byf[3];
		b[ 4 ] = byf[2];
		b[ 5 ] = byf[1];
		b[ 6 ] = byf[0];
	}
	return length();
}

LacbusPCMsg::BlockD::BlockD( const unsigned short seconde )
	: Block( 'D' )
	, m_seconde( seconde )
{
}
unsigned int LacbusPCMsg::BlockD::serialize( unsigned char *b,unsigned long l) const
{
	if ( l < length() )
		return 0;

	b[ 0 ] = m_seconde >> 8;
	b[ 1 ] = m_seconde & 0xFF;

	return length();
}
unsigned int LacbusPCMsg::BlockD::length() const
{
	return 2;
}

LacbusPCMsg::BlockS::BlockS(  )
	: Block( 'S' )
{
}
unsigned int LacbusPCMsg::BlockS::serialize( unsigned char *b,unsigned long l) const
{
	if ( l < length() )
		return 0;

	b[ 0 ] = 0xFF;

	return length();
}
unsigned int LacbusPCMsg::BlockS::length() const
{
	return 1;
}

LacbusPCMsg &LacbusPCMsg::operator<<( const BlockList &blocks )
{	
	*this << header;
	
	for(int i=0;i < blocks.size();i++)
	{
		BlockPtr b = blocks[i];
		m_payload[ m_ppos++ ] = b->m_type;
		m_payload[ m_ppos++ ] = b->length() >> 8;
		m_payload[ m_ppos++ ] = b->length() & 0xFF;
		if( (b->length() + m_ppos) > m_payloadsize)
			throw LacbusPCMsg::MissingData();
		m_ppos += b->serialize( (PBYTE) &(m_payload[ m_ppos]), m_payloadsize - m_ppos );
	}

	return *this;
}
}}