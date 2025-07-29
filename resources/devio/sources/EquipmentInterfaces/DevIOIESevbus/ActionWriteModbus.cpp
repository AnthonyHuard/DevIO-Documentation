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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "ActionWriteModbus.h"
#include "ModbusSender.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {

ActionWriteModbus::ActionWriteModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, bool data)
	: Action( equipment )
	, m_sender( m_equipment )
	, m_status( DEVIO_OK )
	, m_type("bool")
{
	m_sender.setFunctionCode( function );
	m_sender.setModbusAddress( equipment.modbusAddress() );

	m_sender << address;
	m_sender << (USHORT)(data ? 0xff00 : 0);
}

ActionWriteModbus::ActionWriteModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, USHORT data)
	: Action( equipment )
	, m_sender( m_equipment )
	, m_status( DEVIO_OK )
	, m_type("short integer")
{
	m_sender.setFunctionCode( function );
	m_sender.setModbusAddress( equipment.modbusAddress() );

	m_sender << address;
	m_sender << (USHORT)1;
	m_sender << (BYTE)2;

	m_sender << data;
}

ActionWriteModbus::ActionWriteModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, ULONG data)
	: Action( equipment )
	, m_sender( m_equipment )
	, m_status( DEVIO_OK )
	, m_type("long integer")
{
	m_sender.setFunctionCode( function );
	m_sender.setModbusAddress( equipment.modbusAddress() );

	m_sender << address;
	m_sender << (USHORT)2;
	m_sender << (BYTE)4;

	m_sender << data;
}

ActionWriteModbus::ActionWriteModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, float data)
	: Action( equipment )
	, m_sender( m_equipment )
	, m_status( DEVIO_OK )
	, m_type("float")
{
	m_sender.setFunctionCode( function );
	m_sender.setModbusAddress( equipment.modbusAddress() );

	m_sender << address;
	m_sender << (USHORT)2;
	m_sender << (BYTE)4;

	m_sender << (*(PULONG)&data);
}

ActionWriteModbus::ActionWriteModbus(Equipment & equipment, ModbusSender::Function function, USHORT address, std::string const& data)
	: Action( equipment )
	, m_sender( m_equipment )
	, m_status( DEVIO_OK )
	, m_type("string")
{
	m_sender.setFunctionCode( function );
	m_sender.setModbusAddress( equipment.modbusAddress() );

	m_sender << address;
	m_sender << (USHORT)1;
	m_sender << (BYTE)(data.length() + 1);

	m_sender << data;
}

std::string ActionWriteModbus::traceName() const
{
	return std::string("writing modbus ") + m_type + " data";
}

Action::Result ActionWriteModbus::start()
{
	if ( m_status != DEVIO_OK )
		return Failed;

	USHORT error;
	if (DEVIO_OK != (error = m_sender.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionWriteModbus::processEvent(const EventModbus & event)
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
		}
		catch ( ModbusSender::MissingData &)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for Read Modbus") % m_equipment.id ;
			m_status = DEVIO_NO_OK;
			return Failed;
		}
	}

	return Completed;
}

} }
