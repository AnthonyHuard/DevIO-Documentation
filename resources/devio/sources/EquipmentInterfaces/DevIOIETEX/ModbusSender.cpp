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

#pragma warning( disable: 4275 4786 )

#include "Equipment.h"
#include "Interface.h"
#include "ModbusSender.h"
#include "EventModbus.h"

namespace DevIO { namespace TexIE {

ModbusSender::ModbusSender( Equipment& equipment )
{
	memset( &m_sendStruct, 0, sizeof m_sendStruct );
	m_ppos = 0;
	m_gpos = 0;

	m_sendStruct.pvApplicationId = (PVOID)&equipment;

	m_sendStruct.byPDUResponseSizeWaitFor = 0xff ;

	m_sendStruct.bModbusProcessUnsollicitedData = TRUE;
	m_sendStruct.bModbusSlaveReponse = FALSE ;
	m_sendStruct.bSwitchFromVideotext = FALSE ;
	m_sendStruct.ulControlFlag = equipment.getConnectSocket();

	equipment.id.channelInterface.copy( (PSZ) m_sendStruct.aucChannelInterface, DEVIO_LEN_ADDRESS );
	equipment.id.channelAddress.copy( (PSZ) m_sendStruct.aucChannelAddress, DEVIO_LEN_ADDRESS );
	equipment.id.equipmentAddress.copy( (PSZ) m_sendStruct.aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT );
	equipment.equipmentCallAddress().copy( (PSZ) m_sendStruct.aucEquipmentCallAddress, DEVIO_LEN_CALL_ADDRESS );
	equipment.equipmentParameters().copy( (PSZ) m_sendStruct.aucEquipmentParameters, DEVIO_LEN_PARAMETERS );
}

ModbusSender::ModbusSender( const EventModbus& event )
{
	m_ppos = 0;
	m_gpos = 0;
	m_sendStruct = *event.m_pModbusEvent;
}

USHORT ModbusSender::send()
{
	m_sendStruct.usPDULen = m_ppos;
	Sleep(Interface::global().Tempo());
	return Interface::global().getModbusDll( (PSZ)m_sendStruct.aucChannelInterface ).modbusDllFctSend( &m_sendStruct );
}

ModbusSender &ModbusSender::operator<<( unsigned char c )
{
	m_sendStruct.abyPDU[ m_ppos++ ] = c;

	return *this;
}

ModbusSender &ModbusSender::operator<<( unsigned short us )
{
	m_sendStruct.abyPDU[ m_ppos++ ] = ((unsigned char *)&us)[1];
	m_sendStruct.abyPDU[ m_ppos++ ] = ((unsigned char *)&us)[0];

	return *this;
}

ModbusSender &ModbusSender::operator<<( unsigned long ul )
{
	m_sendStruct.abyPDU[ m_ppos++ ] = ((unsigned char *)&ul)[3];
	m_sendStruct.abyPDU[ m_ppos++ ] = ((unsigned char *)&ul)[2];
	m_sendStruct.abyPDU[ m_ppos++ ] = ((unsigned char *)&ul)[1];
	m_sendStruct.abyPDU[ m_ppos++ ] = ((unsigned char *)&ul)[0];

	return *this;
}

ModbusSender &ModbusSender::operator<<( const std::string &s )
{
	
	for ( int i = 0; i < s.length(); i++ )
	{
		*this << BYTE( s[i] );
		if((i + 1) == (s.length()-1) )
			*this << BYTE( 0x00 );
	}
	return *this;
}

ModbusSender &ModbusSender::operator>>( unsigned char &c )
{
	if ( m_gpos > m_sendStruct.usPDULen - 1 )
		throw MissingData();

	c = m_sendStruct.abyPDU[ m_gpos++ ];

	return *this;
}

ModbusSender &ModbusSender::operator>>( unsigned short &us )
{
	if ( m_gpos > m_sendStruct.usPDULen - 2 )
		throw MissingData();

	((unsigned char *)&us)[1] = m_sendStruct.abyPDU[ m_gpos++ ];
	((unsigned char *)&us)[0] = m_sendStruct.abyPDU[ m_gpos++ ];

	return *this;
}

ModbusSender &ModbusSender::operator>>( unsigned long &ul )
{
	if ( m_gpos > m_sendStruct.usPDULen - 4 )
		throw MissingData();

	((unsigned char *)&ul)[3] = m_sendStruct.abyPDU[ m_gpos++ ];
	((unsigned char *)&ul)[2] = m_sendStruct.abyPDU[ m_gpos++ ];
	((unsigned char *)&ul)[1] = m_sendStruct.abyPDU[ m_gpos++ ];
	((unsigned char *)&ul)[0] = m_sendStruct.abyPDU[ m_gpos++ ];

	return *this;
}

ModbusSender &ModbusSender::operator>>( std::string &s )
{
	if ( m_gpos > m_sendStruct.usPDULen - s.length() )
		throw MissingData();
	
	for ( int i = 0; i < s.length(); i++ )
	{
		s[i] = m_sendStruct.abyPDU[ m_gpos++ ];
	}
	s = std::string(s.c_str());
	
	return *this;
}


ModbusSender &ModbusSender::operator>>( std::vector<bool> &v )
{
	try {
		for (;;)
		{
			UCHAR e;
			*this >> e;
			for ( int m = 1; m != 256; m = m << 1 )
			{
				v.push_back( ( e & m ) == 0 ? false : true );
			}
		}
	}
	catch ( MissingData & )
	{
	}
	return *this;
}

ModbusSender &ModbusSender::operator>>( std::vector<USHORT> &v )
{
	try {
		for (;;)
		{
			USHORT e;
			*this >> e;
			v.push_back( e );
		}
	}
	catch ( MissingData & )
	{
	}
	return *this;
}

ModbusSender &ModbusSender::operator>>( std::vector<BYTE> &v )
{
	try {
		for (;;)
		{
			BYTE e;
			*this >> e;
			v.push_back( e );
		}
	}
	catch ( MissingData & )
	{
	}
	return *this;
}

} }
