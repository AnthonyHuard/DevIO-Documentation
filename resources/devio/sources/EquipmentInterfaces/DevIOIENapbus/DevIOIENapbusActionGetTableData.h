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

#ifndef DevIOIENapbusActionGetTableData_h
#define DevIOIENapbusActionGetTableData_h

#define INCL_BASE
#include <windows.h>	      

extern "C"
{
#include "DevIO.h"
#include "DevIOKit.h"
#include "DevIOIENapbusSendReceive.h"
}

#include "DevIoKitParameter.h"
#include "DevIOIENapbusPduValue.h"
#include "DevIOIENapbusDevioValue.h"

#include <string>
#include <memory>
#include <map>

class DevIOIENapbusEquipment;
class DevIOIENapbusActionGetData;

//-----------------------------------------------------------------------------
/// @brief Représente une sous action de lecture de table de données (sans requête DevIO)
class DevIOIENapbusActionGetTableData : private DevIONonCopiable
{
	public:
		DevIOIENapbusActionGetTableData(long tableIndex = 0);
		~DevIOIENapbusActionGetTableData();

		BOOL active();
		VOID start(DevIOIENapbusEquipment & equipment);
		VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		USHORT getState() const;

		long nbLine() const;

		VOID setTableIndex(long tableIndex);
		VOID setDataType(long columnIndex, DevIOIENapbusPduValue::PhysicalDataType physicalType, USHORT usDevioType, USHORT usDevioLengthMax = 0);
		const DevIOIENapbusDevioValue & getValue(long columnIndex, long lineIndex) const;

		VOID setCompatibleDataType(long columnIndex, DevIOIENapbusPduValue::PhysicalDataType physicalType, const std::string &, USHORT usDevioLengthMax);
		VOID getValue(long columnIndex, long lineIndex, std::string & value) const;

		#define DEVIOIE_NAPBUS_DECLARE_GETVALUE( DataType ) \
			VOID setCompatibleDataType(long columnIndex, DevIOIENapbusPduValue::PhysicalDataType physicalType, const DataType &); \
			VOID getValue(long columnIndex, long lineIndex, DataType & value) const;

			DEVIOIE_NAPBUS_DECLARE_GETVALUE(BYTE)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(CHAR)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(USHORT)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(SHORT)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(UINT)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(INT)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(ULONG)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(LONG)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(FLOAT)
			DEVIOIE_NAPBUS_DECLARE_GETVALUE(DOUBLE)

		#undef DEVIOIE_NAPBUS_DECLARE_GETVALUE

	private:
		enum SubAction
		{
			SubActionReadNbLines,
			SubActionReadData
		};

		struct ColumnType
		{
			DevIOIENapbusPduValue::PhysicalDataType physicalType;
			USHORT usDevioType;
			USHORT usDevioLengthMax;
		};
		typedef std::map<long, ColumnType> ColumnTypes;

		VOID readNbLines(DevIOIENapbusEquipment & equipment);
		VOID processReadNbLines(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readData(DevIOIENapbusEquipment & equipment);
		VOID processReadData(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		USHORT computeNumberOfDataInNextFrame(DevIOIENapbusEquipment & equipment);
		ColumnTypes::const_iterator getCurrentColumnTypeIt() const;

		VOID setState(USHORT usState);

		long m_tableIndex;
		long m_nbLine;
		long m_currentLineIndex;
		long m_currentColumnIndex;

		ColumnTypes m_columnTypes;

		typedef std::map<long, DevIOIENapbusDevioValue> TableDataLine;
		typedef std::map<long, TableDataLine> TableDataLines;
		TableDataLines m_tableDataLines;

		BOOL m_active;
		USHORT m_usState;

		SubAction m_subAction;

		typedef std::auto_ptr<DevIOIENapbusActionGetData> PGetDataAction;
		PGetDataAction m_getDataAction;

		static PCSTR m_tableTableIndex;
		static PCSTR m_tableTableNbLineColumnIndex;
};

#endif // DevIOIENapbusActionGetTableData_h
