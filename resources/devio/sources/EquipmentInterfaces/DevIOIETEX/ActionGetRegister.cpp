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

#include "ActionGetRegister.h"
#include "Equipment.h"
#include "ModbusSender.h"
#include "EventModbus.h"
#include "DevIOKitTrace.h"
#include "Tex.h"

namespace DevIO { namespace TexIE {





ActionGetRegister::ActionGetRegister( Equipment & equipment,USHORT adresse,USHORT quantity)
	: Action(equipment)
	, m_status( DEVIO_OK )
	, m_address(adresse)
	, m_WordQuantity(quantity)
	, m_initialWordQuantity(quantity)
{
}

std::string ActionGetRegister::traceName() const
{
	std::ostringstream msg;
	msg << "reading " << std::dec << m_initialWordQuantity << " register" << (m_initialWordQuantity == 1 ? "" : "s") << " from position 0x" << std::hex << m_address;
	
	return msg.str();
}


Action::Result ActionGetRegister::start()
{
	return askSingleFrame();
}

Action::Result ActionGetRegister::askSingleFrame()
{
	ModbusSender mSend( m_equipment );

	mSend.setFunctionCode( ModbusSender::READ_REGISTERS );
	mSend.setModbusAddress( m_equipment.modbusAddress() );

	m_Len = m_WordQuantity;
	if(m_address == HISTORY_CURRENT_RECORD)
	{
		if(m_Len > 123)
			m_Len = 123;
	}
	else
	{
		if(m_Len > 0x7d)
			m_Len = 0x7d;
	}
	mSend << m_address;
	mSend << m_Len;

	USHORT error;
	if (DEVIO_OK != (error = mSend.send()) )
	{
		m_status = error;
		return Failed;
	}

	return StillActive;
}


Action::Result ActionGetRegister::processEvent(const EventModbus & event)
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

		if ( byteReceived != (m_Len*2) )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Incorrect length received for read register: %u") % m_equipment.id % (USHORT)byteReceived;
			m_status = DEVIO_NO_OK;
			return Failed;
		}
		if(m_address == HISTORY_CURRENT_RECORD)
		{
			mRecv >> currentRecord;
			mRecv >> currentPage;
			mRecv >> nbBytetoRead;
			mRecv >> receiveBytes;	//norme INTEL pour les historiques plus simple à stocker dans un vector de BYTE!
		}
		else
			mRecv >> receiveRegisters;
	}
	catch ( ModbusSender::MissingData &)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Exception Missing data for read register") % m_equipment.id ;
		m_status = DEVIO_NO_OK;
		return Failed;
	}

	m_WordQuantity -= ( byteReceived / 2 );
	if(m_address != HISTORY_CURRENT_RECORD) //L'equipement TEX à un buffer de lecture pour les historique, donc on repart sur la même adresse de départ pour le buffer d'historique!
		m_address += ( byteReceived / 2 );

	if ( m_WordQuantity > 0 )
	{
		return askSingleFrame();
	}
	else
	{
		if(m_address == HISTORY_CURRENT_RECORD)
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s): ActionGetRegister - currentRecord %s - currentPage %s - nbBytetoRead %s") % m_equipment.id % (USHORT)currentRecord % (USHORT)currentPage % (USHORT)nbBytetoRead;
		return Completed;
	}

	
}

} }
