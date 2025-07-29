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
   #pragma warning( disable : 4275 4251 4786 4503 )
#endif

#include "ActionGetControlTable.h"
#include "Equipment.h"
#include "Interface.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"

namespace DevIO { namespace LacbusIE {

USHORT ActionGetControlTable::m_controlTableAddress[][4+1][2] = {
	{ // SOFBUS
		{0,0},
		{2000,2100},
		{2200,2300},
		{2400,2500},
		{2600,2700},
	},
	{ // LACBUS
		{0,0},
		{32000,32100},
		{32200,32300},
		{32400,32500},
		{32600,32700},
	}
};

const USHORT ActionGetControlTable::m_controlTableWordQuantity = 16;

ActionGetControlTable::ActionGetControlTable( Equipment & equipment )
	: Action(equipment)
	, m_status( DEVIO_OK )
{
}

std::string ActionGetControlTable::traceName() const
{
	std::string msg = "reading ";
	msg = msg + (m_equipment.isLacbus() ? "LACBUS-RTU" : "SOFBUS-PL") + " control table";
	return msg;
}

Action::Result ActionGetControlTable::start()
{
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::READ_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	mSend << m_controlTableAddress[ m_equipment.isLacbus() ][ m_equipment.centralStation() ][ m_equipment.lastUIisOK() ? 1 : 0 ];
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

	if ( m_equipment.modbusAddress() != 254		&&
			( controlTable.localStationNr != m_equipment.localStationNr() ||
				controlTable.id1 !=  m_equipment.identCode1() ||
				controlTable.id2 !=  m_equipment.identCode2() ) )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Incorrect address in control table: <-MOD %u -ID1 %u -ID2 %u> vs <-MOD %u -ID1 %u -ID2 %u>")
				% m_equipment.id
				% (USHORT)controlTable.localStationNr
				% (USHORT)controlTable.id1
				% (USHORT)controlTable.id2
				% (USHORT)m_equipment.localStationNr()
				% (USHORT)m_equipment.identCode1()
				% (USHORT)m_equipment.identCode2();
		m_status = DEVIO_NO_OK;
		m_equipment.setIncorrectAddress();
		return Failed;
	}
	else if (Interface::global().useSerialNumber() && m_equipment.modbusAddress() == 254)
	{
		m_equipment.localStationNr(controlTable.localStationNr);
		m_equipment.identCode1(controlTable.id1);
		m_equipment.identCode2(controlTable.id2);
	}

	m_equipment.setControlTable( controlTable );
	if ( m_equipment.discoverTC() )
		m_equipment.sendUnsolicitedControlTable();	

	return Completed;
}

void ActionGetControlTable::keepAlive()
{
	m_equipment.incrementKeepAlive();
}

} }
