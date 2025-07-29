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

#include "ActionWriteSingleRegister.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"
#include "Tex.h"

namespace DevIO { namespace TexIE {


ActionWriteSingleRegister::ActionWriteSingleRegister( Equipment & equipment,USHORT adresse,USHORT value)
	: Action(equipment)
	, m_status( DEVIO_OK )
	, m_address(adresse)
	, m_value(value)
{
}

std::string ActionWriteSingleRegister::traceName() const
{
	std::ostringstream msg;
	msg << "Writing 0x" << std::hex << m_value << " to register 0x" << std::hex << m_address;
	
	return msg.str();
}


Action::Result ActionWriteSingleRegister::start()
{
	ModbusSender mSend( m_equipment );
	mSend.setFunctionCode( ModbusSender::WRITE_SINGLE_REGISTER );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	mSend << m_address;
	mSend << m_value;

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}


Action::Result ActionWriteSingleRegister::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	if ( mRecv.functionCode() != ModbusSender::WRITE_SINGLE_REGISTER )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}
		
	return Completed;	
}

} }
