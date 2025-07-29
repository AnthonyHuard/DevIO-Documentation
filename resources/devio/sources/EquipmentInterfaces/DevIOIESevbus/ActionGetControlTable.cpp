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
   #pragma warning( disable : 4275 4786 4251 4503 )
#endif

#include "ActionGetControlTable.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "Interface.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace SevbusIE {

USHORT ActionGetControlTable::m_controlTableAddress[][2] = {
	{0,0},
	{0x2000,0x2100},
	{0x2200,0x2300},
};

const USHORT ActionGetControlTable::m_controlTableWordQuantity = 16;

ActionGetControlTable::ActionGetControlTable( Equipment & equipment, void* request )
	: Action(equipment)
	, m_status( DEVIO_OK )
	, m_request(request)
{
}

std::string ActionGetControlTable::traceName() const
{
	std::ostringstream oss;
	oss << "reading control table (" << m_request << ")";
	return oss.str();
}

Action::Result ActionGetControlTable::start()
{
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::READ_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	mSend << m_controlTableAddress[ m_equipment.centralStation() ][ m_equipment.lastUIisOK() ? 1 : 0 ];
	mSend << m_controlTableWordQuantity;

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}

Action::Result ActionGetControlTable::processEvent(const EventModbus & event)
{
	ModbusSender mRecv( m_equipment, event );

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

		if ( byteReceived != 32 )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Incorrect length received for control table: %u") % m_equipment.id % (USHORT)byteReceived;
			m_status = DEVIO_NO_OK;
			return Failed;
		}

		mRecv >> controlTable;
	}
	catch ( ModbusSender::MissingData &)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for control table") % m_equipment.id ;
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	if ( m_equipment.modbusAddress() != 255	&&
			( controlTable.localStationNr != m_equipment.localStationNr() ||
				controlTable.id1 !=  m_equipment.identCode1() ||
				controlTable.id2 !=  m_equipment.identCode2() ) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Incorrect address in control table: <-MOD %u -ID1 %u -ID2 %u>")
				% m_equipment.id
				% (USHORT)controlTable.localStationNr
				% (USHORT)controlTable.id1
				% (USHORT)controlTable.id2;
		m_status = DEVIO_NO_OK;
		m_equipment.setIncorrectAddress();
		return Failed;
	}

	m_equipment.setControlTable( controlTable );

	return Completed;
}

} }
