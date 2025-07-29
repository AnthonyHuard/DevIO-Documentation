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

#include "ActionGetPressure.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"
#include "Tex.h"

namespace DevIO { namespace TexIE {



const USHORT ActionGetPressure::m_pressureWordQuantity = 0x28;

ActionGetPressure::ActionGetPressure( Equipment & equipment , USHORT address)
	: Action(equipment)
	, m_status( DEVIO_OK )
	, m_address( address )
{
	if(address == UPSTREAM_PRESSURE)
		m_pressureName = "UpStream Pressure";
	else if(address == DOWNSTREAM_PRESSURE)
		m_pressureName = "DownStream Pressure";
	else
		m_pressureName = "";
}

std::string ActionGetPressure::traceName() const
{
	std::string msg = "reading " + m_pressureName + " information";
	
	return msg;
}

Action::Result ActionGetPressure::start()
{
	if(m_pressureName.empty())
	{
		m_status = DEVIO_BAD_CONFIG;
		return Failed;
	}
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::READ_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	mSend << m_address;
	mSend << m_pressureWordQuantity;

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionGetPressure::processEvent(const EventModbus & event)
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

		if ( byteReceived != (m_pressureWordQuantity*2) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Incorrect length received for %s : %u") % m_equipment.id % m_pressureName % (USHORT)byteReceived;
			m_status = DEVIO_NO_OK;
			return Failed;
		}

		mRecv >> pressure;
	}
	catch ( ModbusSender::MissingData &)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for %s Information") % m_equipment.id % m_pressureName;
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	return Completed;
}

} }
