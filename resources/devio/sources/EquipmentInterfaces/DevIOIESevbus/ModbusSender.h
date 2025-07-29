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

#ifndef _SevbusIE_ModbusSender_h_
#define _SevbusIE_ModbusSender_h_

#include <windows.h>	      

#include "DevIO.h"
#include "DevIOKit.h"

#include <vector>
#include <string>

extern "C"
{
#include "DevioIEDLLModbus.h"
}

namespace DevIO { namespace SevbusIE {

class Equipment;
class EventModbus;
class UIParser;

class ModbusSender {

	public:
		enum Function {
			READ_COILS = 1,
			READ_REGISTERS = 3,//TEMP
			READ_REGISTERS_2 = 4,//TEMP
			WRITE_SINGLE_COIL = 5,
			WRITE_SINGLE_REGISTER = 6,
			WRITE_MULTIPLE_COILS = 15,
			WRITE_MULTIPLE_REGISTERS = 16,
			SOFBUS_NOTIFICATION = 25,
			READ_STRINGS = 65,
			WRITE_STRINGS = 66,
		};
		enum Error {
			NO_MODBUS_ERROR = 0,
			ILLEGAL_FUNCTION = 1,
			ILLEGAL_DATA_ADDRESS = 2,
			ILLEGAL_DATA_VALUE = 3,
			SLAVE_DEVICE_FAILURE = 4
		};
		class MissingData {};

		ModbusSender( Equipment& equipment );
		ModbusSender( Equipment& equipment, const EventModbus& event );

		void setFunctionCode( Function f ) { m_sendStruct.byModbusFunction = f; }
		void setModbusAddress( unsigned char a ) { m_sendStruct.byModbusAddress = a; }
		void setModbusSlaveReponse( bool r ) { m_sendStruct.bModbusSlaveReponse = r?TRUE:FALSE; }

		USHORT equipmentStatus() const { return m_sendStruct.sStatus.usEquipment; }
		Function functionCode() const { return (Function)m_sendStruct.byModbusFunction; }
		unsigned char modbusAddress() const { return m_sendStruct.byModbusAddress; }
		USHORT pduLength() const { return m_sendStruct.usPDULen; }

		ModbusSender &operator<<( unsigned char c );
		ModbusSender &operator<<( unsigned short us );
		ModbusSender &operator<<( unsigned long ul );
		ModbusSender &operator<<( std::string const&s );

		ModbusSender &operator>>( unsigned char &c );
		ModbusSender &operator>>( unsigned short &us );

		ModbusSender &operator>>( std::vector<bool> & );
		ModbusSender &operator>>( std::vector<USHORT> & );
		ModbusSender &operator>>( std::vector<BYTE> & );
		ModbusSender &operator>>( std::string &s );

		USHORT send();

		friend ModbusSender &operator>>( ModbusSender &ms, UIParser &uis );

	private:
		DEVIOIEDLLSENDRECEIVE m_sendStruct;
		USHORT m_gpos, m_ppos;
};

} }

#endif
