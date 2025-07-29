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
   #pragma warning( disable : 4275 4786 )
#endif

#include "ActionGetCounter.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"
#include "Tex.h"

namespace DevIO { namespace TexIE {



const USHORT ActionGetCounter::m_WordQuantity = 0x1E;

ActionGetCounter::ActionGetCounter( Equipment & equipment )
	: Action(equipment)
	, m_status( DEVIO_OK )
{
}

std::string ActionGetCounter::traceName() const
{
	std::string msg = "reading counter table";
	
	return msg;
}

Action::Result ActionGetCounter::start()
{
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::READ_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	mSend << (USHORT) COUNTING;
	mSend << m_WordQuantity;

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionGetCounter::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	if ( mRecv.functionCode() != ModbusSender::READ_REGISTERS )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}
	BYTE byteReceived;
	try{
		mRecv >> byteReceived;

		if ( byteReceived != (m_WordQuantity*2) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Incorrect length received for Counter: %u") % m_equipment.id % (USHORT)byteReceived;
			m_status = DEVIO_NO_OK;
			return Failed;
		}

		mRecv >> counting;
	}
	catch ( ModbusSender::MissingData &)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for Counter") % m_equipment.id ;
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	return Completed;
}

} }
