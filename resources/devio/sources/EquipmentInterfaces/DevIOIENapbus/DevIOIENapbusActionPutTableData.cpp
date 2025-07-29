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
   #pragma warning( disable : 4786 4250 4275 4251 )
#endif

#include "DevIOIENapbusActionPutTableData.h"
#include "DevIOIENapbusActionPutData.h"
#include "DevIOIENapbusEquipments.h"
#include "DevIOIENapbusInterface.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionPutTableData
//-----------------------------------------------------------------------------
DevIOIENapbusActionPutTableData::DevIOIENapbusActionPutTableData(long tableIndex)
	: m_tableIndex(tableIndex)
	, m_currentDataIt(m_columnTypes, m_tableDataLines)
	, m_active(FALSE)
	, m_usState(DEVIO_OK)
{
}

DevIOIENapbusActionPutTableData::~DevIOIENapbusActionPutTableData()
{
}

BOOL DevIOIENapbusActionPutTableData::active()
{
	return m_active;
}

VOID DevIOIENapbusActionPutTableData::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions d'écriture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	// Ecrire les 1ères données de la table
	m_currentDataIt.reset();
	if ( m_currentDataIt != m_tableDataLines.end() ) writeData(equipment);
}

VOID DevIOIENapbusActionPutTableData::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	processWriteData(equipment, pModbusEvent);
}

VOID DevIOIENapbusActionPutTableData::writeData(DevIOIENapbusEquipment & equipment)
{
	// Déterminer le nombre de données à écrire
	USHORT numberOfData = computeNumberOfDataInNextFrame(equipment);

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Writing table line %d at column %d (%d data)",
		m_currentDataIt.lineIndex(),
		m_currentDataIt.columnIndex(),
		numberOfData);

	// Créer l'action d'écriture des données
	m_putDataAction = PPutDataAction( new DevIOIENapbusActionPutData( numberOfData ) );

	if ( !m_putDataAction->setBlocAddress(DevIOIENapbusInterface::ParamDataTableIndex, m_tableIndex) )
	{
		setState( DEVIO_BAD_CONFIG );
		return;
	}

	for ( USHORT dataIndex = 0; dataIndex < numberOfData; ++dataIndex )
	{
		if (!m_putDataAction->setDataAddress( dataIndex, DevIOIENapbusInterface::ParamDataLineIndex, m_currentDataIt.lineIndex() ) ||
			!m_putDataAction->setDataAddress( dataIndex, DevIOIENapbusInterface::ParamDataColumnIndex, m_currentDataIt.columnIndex() ) ||
			!m_putDataAction->setDataParameter( dataIndex, DevIOIENapbusInterface::ParamDataColumnType, m_currentDataIt.physicalType() ) )
		{
			setState( DEVIO_BAD_CONFIG );
			return;
		}

		m_putDataAction->setValue( dataIndex, m_currentDataIt.devioValue() );

		++m_currentDataIt;
	}

	// Démarrer l'action d'écriture des données
	m_putDataAction->start(equipment);
	m_active = m_putDataAction->active();

	if ( !m_active )
	{
		setState( m_putDataAction->getState() );
	}
}

VOID DevIOIENapbusActionPutTableData::processWriteData(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action d'écriture des données
	m_putDataAction->processEvent(equipment, pModbusEvent);
	m_active = m_putDataAction->active();
	if ( m_active ) return;

	// L'action d'écriture des données est terminée
	if ( m_putDataAction->getState() != DEVIO_OK )
	{
		setState( m_putDataAction->getState() );
		return;
	}

	// Ecrire les données suivantes
	if ( m_currentDataIt != m_tableDataLines.end() )
	{
		writeData(equipment);
	}
	else
	{
		// Ecriture terminée
		m_putDataAction = PPutDataAction();
	}
}

USHORT DevIOIENapbusActionPutTableData::computeNumberOfDataInNextFrame(DevIOIENapbusEquipment & equipment)
{
	USHORT result = 0;

	USHORT writeRequestFrameSize = equipment.modbusAdrFctAndBccSize
		+ DevIOIENapbusActionPutData::requestFrameFixedPartSize(equipment);

	TableDataIterator dataIt = m_currentDataIt;

	while ( dataIt != m_tableDataLines.end() )
	{
		writeRequestFrameSize += DevIOIENapbusActionPutData::requestFrameBlocPartSize(equipment,
			dataIt.physicalType(),
			dataIt.devioValue()->sBuffer.usLength);

		if ( writeRequestFrameSize > DevIOIENapbusActionPutData::maxFrameSizeMargin(equipment) ) break;

		++result;
		++dataIt;
	}

	return result;
}

USHORT DevIOIENapbusActionPutTableData::getState() const
{
	return m_usState;
}

VOID DevIOIENapbusActionPutTableData::setState(USHORT usState)
{
	m_usState = usState;
}

VOID DevIOIENapbusActionPutTableData::setDataType(long columnIndex, DevIOIENapbusPduValue::PhysicalDataType physicalType, USHORT usDevioLengthMax)
{
	m_columnTypes[columnIndex].physicalType = physicalType;
	m_columnTypes[columnIndex].usDevioLengthMax = usDevioLengthMax;
}

DevIOIENapbusDevioValue & DevIOIENapbusActionPutTableData::value(long columnIndex, long lineIndex)
{
	return m_tableDataLines[lineIndex][columnIndex];
}

VOID DevIOIENapbusActionPutTableData::setValue(long columnIndex, long lineIndex, std::string aValue)
{
	if (m_columnTypes[columnIndex].physicalType != DevIOIENapbusPduValue::TypePString &&
		aValue.size() != m_columnTypes[columnIndex].usDevioLengthMax)
	{
		// Bug dans resize: std::string::resize perd la longueur et fait un strlen
		std::string tmp = aValue;
		aValue.resize(m_columnTypes[columnIndex].usDevioLengthMax, '\0');
		tmp.copy(const_cast<char *>(aValue.data()), m_columnTypes[columnIndex].usDevioLengthMax);
	}

	value(columnIndex, lineIndex) = aValue;
}

#define DEVIOIE_NAPBUS_DEFINE_SETVALUE( DataType, UnionMember ) \
	VOID DevIOIENapbusActionPutTableData::setValue(long columnIndex, long lineIndex, const DataType & aValue) \
	{ \
		_DEVIO_VALUE devioValue; \
		devioValue.UnionMember = aValue; \
		value(columnIndex, lineIndex).set(DEVIO_DATA_##DataType, devioValue); \
	}

	DEVIOIE_NAPBUS_DEFINE_SETVALUE(BYTE,	by)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(CHAR,	c)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(USHORT,	us)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(SHORT,	s)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(UINT,	ui)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(INT,		i)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(ULONG,	ul)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(LONG,	l)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(FLOAT,	f)
	DEVIOIE_NAPBUS_DEFINE_SETVALUE(DOUBLE,	d)

#undef DEVIOIE_NAPBUS_DEFINE_SETVALUE


//-----------------------------------------------------------------------------
// class DevIOIENapbusActionPutTableData::TableDataIterator
//-----------------------------------------------------------------------------
DevIOIENapbusActionPutTableData::TableDataIterator::TableDataIterator(
	const ColumnTypes & columnTypes,
	const TableDataLines & tableDataLines)
	: m_columnTypes( columnTypes )
	, m_tableDataLines( tableDataLines )
	, m_lineIt( m_tableDataLines.end() )
{
}

void DevIOIENapbusActionPutTableData::TableDataIterator::reset()
{
	m_lineIt = m_tableDataLines.begin();

	if ( m_lineIt != m_tableDataLines.end() )
	{
		m_dataLineIt = m_lineIt->second.begin();

		if ( m_dataLineIt == m_lineIt->second.end() )
		{
			m_lineIt == m_tableDataLines.end();
		}
	}

	if ( m_lineIt != m_tableDataLines.end() && m_columnTypes.find(m_dataLineIt->first) == m_columnTypes.end() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n !!! BUG in %s at %d: setDataType was not called for column %d", __FILE__, __LINE__, m_dataLineIt->first);
		m_lineIt == m_tableDataLines.end();
	}
}

bool DevIOIENapbusActionPutTableData::TableDataIterator::operator==(const TableDataLines::const_iterator & lineIt) const
{
	return m_lineIt == lineIt;
}

bool DevIOIENapbusActionPutTableData::TableDataIterator::operator!=(const TableDataLines::const_iterator & lineIt) const
{
	return m_lineIt != lineIt;
}

DevIOIENapbusActionPutTableData::TableDataIterator & DevIOIENapbusActionPutTableData::TableDataIterator::operator++()
{
	++m_dataLineIt;

	if ( m_dataLineIt == m_lineIt->second.end() )
	{
		++m_lineIt;

		if ( m_lineIt != m_tableDataLines.end() )
		{
			m_dataLineIt = m_lineIt->second.begin();

			if ( m_dataLineIt == m_lineIt->second.end() )
			{
				m_lineIt == m_tableDataLines.end();
			}
		}
	}

	if ( m_lineIt != m_tableDataLines.end() && m_columnTypes.find(m_dataLineIt->first) == m_columnTypes.end() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n !!! BUG in %s at %d: setDataType was not called for column %d", __FILE__, __LINE__, m_dataLineIt->first);
		m_lineIt == m_tableDataLines.end();
	}

	return *this;
}

long DevIOIENapbusActionPutTableData::TableDataIterator::lineIndex() const
{
	return m_lineIt->first;
}

long DevIOIENapbusActionPutTableData::TableDataIterator::columnIndex() const
{
	return m_dataLineIt->first;
}

DevIOIENapbusPduValue::PhysicalDataType DevIOIENapbusActionPutTableData::TableDataIterator::physicalType() const
{
	return m_columnTypes.find(m_dataLineIt->first)->second.physicalType;
}

const DevIOIENapbusDevioValue & DevIOIENapbusActionPutTableData::TableDataIterator::devioValue() const
{
	return m_dataLineIt->second;
}
