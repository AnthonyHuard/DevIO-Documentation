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
   #pragma warning( disable : 4275 4786 4251 4503 )
#endif

#include "ActionReadModbus.h"
#include "ModbusSender.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {

ActionReadModbus::ActionReadModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, USHORT len, Decoder& decoder)
	: Action( equipment )
	, m_function( function )
	, m_address( address )
	, m_lengthRemaining( len )
	, m_maxLengthByFrame( 0 )
	, m_status( DEVIO_OK )
	, m_lengthRequested( 0 )
	, m_decoder(decoder)
{
}

std::string ActionReadModbus::traceName() const
{
	return "reading modbus data";
}

Action::Result ActionReadModbus::start()
{
	return askSingleFrame();
}

Action::Result ActionReadModbus::askSingleFrame()
{
	if ( m_status != DEVIO_OK )
		return Failed;

	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( m_function );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	m_lengthRequested = m_lengthRemaining;
	if ( m_maxLengthByFrame != 0 && m_lengthRequested > m_maxLengthByFrame )
		m_lengthRequested = m_maxLengthByFrame;
	else if ( m_function == ModbusSender::READ_COILS && m_lengthRequested > 2000 )
		m_lengthRequested = 2000;
	else if ( m_function != ModbusSender::READ_COILS && m_lengthRequested > 125 )
		m_lengthRequested = 125;

	mSend << m_address;
	mSend << m_lengthRequested;

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionReadModbus::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( m_equipment, event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	bool error = false;
	if ( ( mRecv.functionCode() & 0x80 ) != 0 )
	{
		error = true;
		Result oe = onError( mRecv );
		if (oe != StillActive)
			return oe;
	}
	if (!error)
	{
		BYTE byteReceived;
		try{
			mRecv >> byteReceived;

			if ( mRecv.functionCode() == ModbusSender::READ_COILS )
			{
				if ( decodeRaw() )
					mRecv >> rawData;
				else
					mRecv >> boolData;
				m_lengthRemaining -= ( byteReceived * 8 );
				m_address += ( byteReceived * 8 );
			}
			else
			{
				if ( decodeRaw() )
					mRecv >> rawData;
				else
					mRecv >> USHORTData;
				m_lengthRemaining -= ( byteReceived / 2 );
				m_address += ( byteReceived / 2 );
			}
		}
		catch ( ModbusSender::MissingData &)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for Read Modbus") % m_equipment.id ;
			m_status = DEVIO_NO_OK;
			return Failed;
		}

		if ( m_lengthRemaining <= 0 || m_maxLengthByFrame != 0 )
		{
			if ( decodeRaw() )
				decodeUI( rawData );
			else if ( mRecv.functionCode() == ModbusSender::READ_COILS )
				decodeUI( boolData );
			else
				decodeUI( USHORTData );
		}
	}
	else
	{
		m_lengthRemaining -= m_lengthRequested;
		m_address += m_lengthRequested;
	}

	if ( m_lengthRemaining > 0 )
		return askSingleFrame();

	return Completed;
}

} }
