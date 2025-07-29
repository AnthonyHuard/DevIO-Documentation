//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 4786 )
#endif

#include "ActionSendUI.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "UISerializer.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {

ActionSendUI::ActionSendUI( Equipment &equipment, UISerializer &uis )
	: Action( equipment )
	, m_status( DEVIO_OK )
	, m_uiSerializer( uis )
{
}

std::string ActionSendUI::traceName() const
{
	return "sending UI";
}

Action::Result ActionSendUI::sendNextFrame()
{
	USHORT lenInWords = m_lengthRemaining;
	if ( lenInWords > 120 )
		lenInWords = 120;
	BYTE lenInBytes = 2 * lenInWords;

	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::WRITE_MULTIPLE_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	mSend << USHORT( m_equipment.writeAddress() + m_address );
	mSend << lenInWords;
	mSend << lenInBytes;
	mSend << UISerializer::BufferChunk( m_uiSerializer, m_address, lenInWords );


	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionSendUI::start()
{
	if(!m_uiSerializer.getfirstbuffer())
	{
		m_status = DEVIO_NO_DATA;	
		return Failed;
	}

	m_address = 0;
	m_lengthRemaining = m_uiSerializer.lengthInWords();

	return sendNextFrame();
}

Action::Result ActionSendUI::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( m_equipment, event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	if ( ( mRecv.functionCode() & 0x80 ) != 0 )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	if ( mRecv.pduLength() != 4 )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	USHORT address, length;
	try{
		mRecv >> address >> length;
	}
	catch ( ModbusSender::MissingData &)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for Send UI") % m_equipment.id ;
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	m_lengthRemaining -= length;
	m_address += length;

	if ( m_lengthRemaining != 0 )
	{
		return sendNextFrame();
	}
	else
	{
		if(!m_uiSerializer.getnextbuffer())
			return Completed;
		
		m_address = 0;
		m_lengthRemaining = m_uiSerializer.lengthInWords();
		return sendNextFrame();

	}
}

} }
