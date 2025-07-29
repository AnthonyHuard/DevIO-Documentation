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

#include "ActionGetInputParam.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"
#include "Tex.h"

namespace DevIO { namespace TexIE {



const USHORT ActionGetInputParam::m_inputParamWordQuantity = 0x22;

ActionGetInputParam::ActionGetInputParam( Equipment & equipment , USHORT address )
	: Action(equipment)
	, m_status( DEVIO_OK )
	, m_address( address )
{
	switch(address) 
	{
		case DIGITAL_INPUT1_CONTROL:
			m_inputNumber = 1;
			break;
		case DIGITAL_INPUT2_CONTROL:
			m_inputNumber = 2;
			break;
		case DIGITAL_INPUT3_CONTROL:
			m_inputNumber = 3;
			break;
		case DIGITAL_INPUT4_CONTROL:
			m_inputNumber = 4;
			break;
		case DIGITAL_INPUT5_CONTROL:
			m_inputNumber = 5;
			break;
		case DIGITAL_INPUT6_CONTROL:
			m_inputNumber = 6;
			break;
		case DIGITAL_INPUT7_CONTROL:
			m_inputNumber = 7;
			break;
		case DIGITAL_INPUT8_CONTROL:
			m_inputNumber = 8;
			break;
		default:
			m_inputNumber = 0;
			break;
	}
	
}

std::string ActionGetInputParam::traceName() const
{
	
	std::ostringstream msg;
	msg << "reading Parameter of Input " << std::dec << m_inputNumber ;
	
	return msg.str();
}

Action::Result ActionGetInputParam::start()
{
	if(!m_inputNumber)
	{
		m_status = DEVIO_BAD_CONFIG;
		return Failed;
	}
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::READ_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	mSend << m_address;
	mSend << m_inputParamWordQuantity;

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionGetInputParam::processEvent(const EventModbus & event)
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

		if ( byteReceived != (m_inputParamWordQuantity*2) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Incorrect length received for Parameter of Input%d : %u") % m_equipment.id % m_inputNumber %(USHORT)byteReceived;
			m_status = DEVIO_NO_OK;
			return Failed;
		}

		mRecv >> inputParam;
	}
	catch ( ModbusSender::MissingData &)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for Parameter of Input%d") % m_equipment.id % m_inputNumber ;
		m_status = DEVIO_NO_OK;
		return Failed;
	}



	return Completed;
}

} }
