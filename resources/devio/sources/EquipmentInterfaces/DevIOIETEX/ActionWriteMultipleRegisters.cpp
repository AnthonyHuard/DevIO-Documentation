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

#include "ActionWriteMultipleRegisters.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"
#include "Tex.h"

namespace DevIO { namespace TexIE {


ActionWriteMultipleRegisters::ActionWriteMultipleRegisters( Equipment & equipment,USHORT adresse,std::vector<USHORT> value)
	: Action(equipment)
	, m_status( DEVIO_OK )
	, m_address(adresse)
	, m_value(value)
	, m_wordQuantity( (USHORT) value.size())
	, m_byteQuantity( (BYTE) (value.size()*2) )
{

}

std::string ActionWriteMultipleRegisters::traceName() const
{
	std::ostringstream msg;
	msg << "Writing multiple registers to address 0x" << std::hex << m_address << ":";
	for(int i=0;i < m_value.size(); i++)
		msg << "[" << std::hex << m_value[i] << "]";

	
	return msg.str();
}


Action::Result ActionWriteMultipleRegisters::start()
{
	ModbusSender mSend( m_equipment );
	mSend.setFunctionCode( ModbusSender::WRITE_MULTIPLE_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	mSend << m_address;
	mSend << m_wordQuantity; 
	mSend << m_byteQuantity;
	for(int i=0;i < m_value.size(); i++)
		mSend << m_value[i];

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}


Action::Result ActionWriteMultipleRegisters::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( event );

	if ( mRecv.equipmentStatus() != DEVIO_OK )
	{
		m_status = mRecv.equipmentStatus();
		return Failed;
	}

	if ( mRecv.functionCode() != ModbusSender::WRITE_MULTIPLE_REGISTERS )
	{
		m_status = DEVIO_NO_OK;
		return Failed;
	}
		
	return Completed;	
}

} }
