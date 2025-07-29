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

#ifndef DevIOIENapbusActionPutTableData_h
#define DevIOIENapbusActionPutTableData_h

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
class DevIOIENapbusActionPutData;

//-----------------------------------------------------------------------------
/// @brief Représente une sous action de lecture de table de données (sans requête DevIO)
class DevIOIENapbusActionPutTableData : private DevIONonCopiable
{
	public:
		DevIOIENapbusActionPutTableData(long tableIndex);
		~DevIOIENapbusActionPutTableData();

		BOOL active();
		VOID start(DevIOIENapbusEquipment & equipment);
		VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		USHORT getState() const;

		VOID setDataType(long columnIndex, DevIOIENapbusPduValue::PhysicalDataType physicalType, USHORT usDevioLengthMax = 0);
		DevIOIENapbusDevioValue & value(long columnIndex, long lineIndex);

		VOID setValue(long columnIndex, long lineIndex, std::string aValue);

		#define DEVIOIE_NAPBUS_DECLARE_SETVALUE( DataType ) \
			VOID setValue(long columnIndex, long lineIndex, const DataType & aValue);

			DEVIOIE_NAPBUS_DECLARE_SETVALUE(BYTE)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(CHAR)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(USHORT)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(SHORT)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(UINT)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(INT)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(ULONG)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(LONG)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(FLOAT)
			DEVIOIE_NAPBUS_DECLARE_SETVALUE(DOUBLE)

		#undef DEVIOIE_NAPBUS_DECLARE_SETVALUE

	private:
		struct ColumnType
		{
			DevIOIENapbusPduValue::PhysicalDataType physicalType;
			USHORT usDevioLengthMax;
		};
		typedef std::map<long, ColumnType> ColumnTypes;

		VOID writeData(DevIOIENapbusEquipment & equipment);
		VOID processWriteData(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		USHORT computeNumberOfDataInNextFrame(DevIOIENapbusEquipment & equipment);

		VOID setState(USHORT usState);

		ColumnTypes m_columnTypes;

		typedef std::map<long, DevIOIENapbusDevioValue> TableDataLine;
		typedef std::map<long, TableDataLine> TableDataLines;
		TableDataLines m_tableDataLines;

		class TableDataIterator
		{
			public:
				TableDataIterator(const ColumnTypes & columnTypes, const TableDataLines & tableDataLines);

				void reset();

				bool operator==(const TableDataLines::const_iterator & lineIt) const;
				bool operator!=(const TableDataLines::const_iterator & lineIt) const;

				TableDataIterator & operator++();

				long lineIndex() const;
				long columnIndex() const;
				DevIOIENapbusPduValue::PhysicalDataType physicalType() const;
				const DevIOIENapbusDevioValue & devioValue() const;

			private:
				const ColumnTypes & m_columnTypes;
				const TableDataLines & m_tableDataLines;

				TableDataLines::const_iterator m_lineIt;
				TableDataLine::const_iterator m_dataLineIt;
		};

		long m_tableIndex;
		TableDataIterator m_currentDataIt;

		BOOL m_active;
		USHORT m_usState;

		typedef std::auto_ptr<DevIOIENapbusActionPutData> PPutDataAction;
		PPutDataAction m_putDataAction;
};

#endif // DevIOIENapbusActionPutTableData_h
