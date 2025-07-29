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

#include "ActionReadUI.h"
#include "ModbusSender.h"
#include "Equipment.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {

ActionReadUI::ActionReadUI(Equipment & equipment, const char *allowedBlocks, BYTE uiType, USHORT address, USHORT len)
	: Action( equipment )
	, m_lengthRemaining( len )
	, m_address( address )
	, m_status( DEVIO_OK )
	, m_uiParser( allowedBlocks, equipment.isLacbus(), uiType)
	, m_uiType( uiType )
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Read UI from %x(%u) length %u") % address % address % len;
}

void ActionReadUI::restart( USHORT address, USHORT len)
{
	m_lengthRemaining = len;
	m_address = address;
	m_status = DEVIO_OK;
	m_uiParser.reset();
}

std::string ActionReadUI::traceName() const
{
	return std::string( "reading UI " ) + (char)m_uiType;
}

Action::Result ActionReadUI::start()
{
	return askSingleFrame();
}

Action::Result ActionReadUI::askSingleFrame()
{
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::READ_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	USHORT len = m_lengthRemaining;
	if ( len > 125 )
		len = 125;

	mSend << m_address;
	mSend << len;

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionReadUI::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Modbus error %u") % m_equipment.id % mRecv.equipmentStatus();
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	if ( ( mRecv.functionCode() & 0x80 ) != 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error in Modbus function code") % m_equipment.id;
		m_status = DEVIO_NO_OK;
		return Failed;
	}
	BYTE byteReceived;
	try{
		mRecv >> byteReceived >> m_uiParser;
	}
	catch ( ModbusSender::MissingData &)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for Read UI") % m_equipment.id ;
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	m_lengthRemaining -= ( byteReceived / 2 );
	m_address += ( byteReceived / 2 );

	UIParser::Header header;
	if(m_uiParser.length() >= 8 ) //DDM6816 on a reçu au moins la longueur du header...
	{
		//...grace au header, on peut tester si c'est l'UI ou une partie d L'UI attendue!	
		m_uiParser >> header;
		if ( header.type != m_uiType || (!Interface::global().useSerialNumber() && header.localStationNr != m_equipment.localStationNr()) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad UI type received") % m_equipment.id;
			m_status = DEVIO_BAD_OBJECT;
			return Failed;
		}
	}	

	if ( m_lengthRemaining > 0 )
	{
		m_uiParser.rewind(8);
		return askSingleFrame();
	}
	else
	{
		UIParser::BlockList blocks;
		try {
			while ( true )
			{
				UIParser::BlockPtr block;
				m_uiParser >> block;
				blocks.push_back( block );
			}
		}
		catch ( UIParser::MissingData & )
		{
			// End of unit.
		}
		catch ( UIParser::ForbiddenBlock &b )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Unallowed block %c - length %u") % m_equipment.id % b.type() % b.dataLength();
			m_status = DEVIO_BAD_OBJECT;
			return Failed;
		}
		catch ( UIParser::UnknownBlock &b )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Unknown or malformed block %c - length %u") % m_equipment.id % b.type() % b.dataLength();
			m_status = DEVIO_BAD_OBJECT;
			return Failed;
		}

		decodeUI( header, blocks );

		for ( UIParser::BlockList::iterator bi = blocks.begin(); bi != blocks.end(); ++bi )
		{
			(*bi)->sendUnsolicited( m_equipment );
		}
	}

	return Completed;
}

} }
