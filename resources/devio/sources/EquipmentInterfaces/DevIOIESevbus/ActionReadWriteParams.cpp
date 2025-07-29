//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "ActionReadWriteParams.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "DevIOKitValue.h"
#include <boost/regex.hpp>

namespace DevIO { namespace SevbusIE {

ActionReadWriteParams::ActionReadWriteParams(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, bool write)
	: Action( equipment )
	, m_write(write)
	, m_readWriteRequest( readWriteRequest )
	, m_index(0)
{
}

std::string ActionReadWriteParams::traceName() const
{
	return "read/write parameters";
}

Action::Result ActionReadWriteParams::startNextObject(bool forceRead)
{
	if (m_index >= m_readWriteRequest->usNumberOfData)
		return Completed;

	DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[m_index];
	std::string address = (PSZ)object.aucAddress;

	// H/S/C @address @quantité
	boost::regex re("([CHS])([0-9]+)(?:/([0-9]+))?");
	boost::smatch m;
	if (!boost::regex_match(address, m, re))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): %s parameter <%s>") % m_equipment.id % "skipping invalid" % address;

		object.usState = DEVIO_BAD_CONFIG;

		m_index += 1;
		return startNextObject();
	}
	int modbusAddress = atoi(m.str(2).c_str());
	int quantity = m.length(3) == 0 ? 1 : atoi(m.str(3).c_str());

	if (forceRead || (!m_write && object.usState != DEVIO_TEMPORIZE))
	{
		// Read parameter
		ModbusSender::Function function = (m.str(1) == "S" ? ModbusSender::READ_STRINGS : (m.str(1) == "C" ? ModbusSender::READ_COILS : ModbusSender::READ_REGISTERS));

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): %s parameter <%s>") % m_equipment.id % (forceRead ? "verifying" : "reading") % address;

		m_decoder.rawData.clear();
		m_actionReadModbus.reset( new ActionReadModbus( m_equipment, function, modbusAddress, quantity, m_decoder ) );
		return startSubAction( castDevIOSharedPtr( m_actionReadModbus ) );
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): %s parameter <%s>") % m_equipment.id % "writing" % address;

	ModbusSender::Function function = (m.str(1) == "S" ? ModbusSender::WRITE_STRINGS : (m.str(1) == "C" ? ModbusSender::WRITE_SINGLE_COIL : ModbusSender::WRITE_MULTIPLE_REGISTERS));

	DevIO::kit::RefValue devioValue((e_DEVIO_Objects)object.usType, object.sValue);
	if (function == ModbusSender::WRITE_MULTIPLE_REGISTERS)
	{
		if (object.usType == DEVIO_DATA_FLOAT)
		{
			float data;
			devioValue >> data;
			m_actionWriteModbus.reset( new ActionWriteModbus( m_equipment, function, modbusAddress, data ) );
		}
		else if (object.usType == DEVIO_DATA_ULONG)
		{
			ULONG data;
			devioValue >> data;
			m_actionWriteModbus.reset( new ActionWriteModbus( m_equipment, function, modbusAddress, data ) );
		}
		else
		{
			USHORT data;
			devioValue >> data;
			m_actionWriteModbus.reset( new ActionWriteModbus( m_equipment, function, modbusAddress, data ) );
		}
	}
	else if (function == ModbusSender::WRITE_SINGLE_COIL)
	{
		bool data;
		devioValue >> data;
		m_actionWriteModbus.reset( new ActionWriteModbus( m_equipment, function, modbusAddress, data ) );
	}
	else if (function == ModbusSender::WRITE_STRINGS)
	{
		std::string data;
		devioValue >> data;
		m_actionWriteModbus.reset( new ActionWriteModbus( m_equipment, function, modbusAddress, data ) );
	}
	else
		return Failed;
	return startSubAction( castDevIOSharedPtr( m_actionWriteModbus ) );
}

Action::Result ActionReadWriteParams::start()
{
	m_index = 0;

	return startNextObject();
}

Action::Result ActionReadWriteParams::processEvent(const EventEndSubAction & event)
{
	if ( m_actionReadModbus.get() )
	{
		ActionReadModbus::Ptr actionReadModbus = m_actionReadModbus;
		m_actionReadModbus.reset();

		DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[m_index];
		DevIO::kit::RefValue devioValue((e_DEVIO_Objects)object.usType, object.sValue);

		if (!m_write)
		{
			DevIOTime now = DevIOTime::now();
			object.sTime = now;
		}

		if (event.result == Failed)
		{
			object.usState = DEVIO_ILLEGAL;
		}
		else if (object.usType == DEVIO_DATA_FLOAT)
		{
			union {
				float f;
				char c[4];
			} u;
			u.c[0] = m_decoder.rawData[3];
			u.c[1] = m_decoder.rawData[2];
			u.c[2] = m_decoder.rawData[1];
			u.c[3] = m_decoder.rawData[0];
			if (m_write)
			{
				float dataRef;
				devioValue >> dataRef;
				object.usState = (dataRef == u.f ? DEVIO_OK : DEVIO_ILLEGAL);
			}
			else
				object.usState = devioValue << u.f;
		}
		else if (object.usType == DEVIO_DATA_STRING)
		{
			std::string data;
			data.append((LPCSTR)&m_decoder.rawData[0], min(m_decoder.rawData.size()-1, m_decoder.rawData[0]));
			if (m_write)
			{
				std::string dataRef;
				USHORT state = devioValue >> dataRef;
				object.usState = (state == DEVIO_OK && dataRef == data ? DEVIO_OK : DEVIO_ILLEGAL);
			}
			else
				object.usState = devioValue << data;
		}
		else if (object.usType == DEVIO_DATA_ULONG)
		{
			union {
				ULONG ul;
				char c[4];
			} u;
			u.c[0] = m_decoder.rawData[3];
			u.c[1] = m_decoder.rawData[2];
			u.c[2] = m_decoder.rawData[1];
			u.c[3] = m_decoder.rawData[0];
			if (m_write)
			{
				ULONG dataRef;
				devioValue >> dataRef;
				object.usState = (dataRef == u.ul ? DEVIO_OK : DEVIO_ILLEGAL);
			}
			else
				object.usState = devioValue << u.ul;
		}
		else if (object.usType == DEVIO_DATA_USHORT)
		{
			union {
				ULONG us;
				char c[2];
			} u;
			u.c[0] = m_decoder.rawData[1];
			u.c[1] = m_decoder.rawData[0];
			if (m_write)
			{
				USHORT dataRef;
				devioValue >> dataRef;
				object.usState = (dataRef == u.us ? DEVIO_OK : DEVIO_ILLEGAL);
			}
			else
				object.usState = devioValue << u.us;
		}
		else if (object.usType == DEVIO_DATA_BOOL)
		{
			if (m_write)
			{
				bool dataRef;
				devioValue >> dataRef;
				object.usState = (dataRef == (bool)m_decoder.rawData[0] ? DEVIO_OK : DEVIO_ILLEGAL);
			}
			else
				object.usState = devioValue << m_decoder.rawData[0];
		}

		m_index += 1;
		return startNextObject();
	}
	if ( m_actionWriteModbus.get() )
	{
		ActionWriteModbus::Ptr actionWriteModbus = m_actionWriteModbus;
		m_actionWriteModbus.reset();

		if (event.result == Failed)
		{
			DEVIO_SRV_OBJECT& object = m_readWriteRequest->sObject[m_index];
			object.usState = DEVIO_ILLEGAL;
			m_index += 1;
			return startNextObject();
		}

		return startNextObject(true);
	}

	return StillActive;
}

} }
