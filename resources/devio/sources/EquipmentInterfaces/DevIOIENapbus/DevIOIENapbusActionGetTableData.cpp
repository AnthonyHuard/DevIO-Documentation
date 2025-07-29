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
   #pragma warning( disable : 4786 4503 4250 4275 4251 )
#endif

#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusActionGetTableData.h"
#include "DevIOIENapbusActionGetData.h"
#include "DevIOIENapbusEquipments.h"

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionGetTableData
//-----------------------------------------------------------------------------
PCSTR DevIOIENapbusActionGetTableData::m_tableTableIndex = "0";
PCSTR DevIOIENapbusActionGetTableData::m_tableTableNbLineColumnIndex = "4";

DevIOIENapbusActionGetTableData::DevIOIENapbusActionGetTableData(long tableIndex)
	: m_tableIndex(tableIndex)
	, m_currentLineIndex(0)
	, m_currentColumnIndex(0)
	, m_active(FALSE)
	, m_usState(DEVIO_OK)
{
}

DevIOIENapbusActionGetTableData::~DevIOIENapbusActionGetTableData()
{
}

BOOL DevIOIENapbusActionGetTableData::active()
{
	return m_active;
}

VOID DevIOIENapbusActionGetTableData::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions de lecture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	// Obtenir le nombre de lignes de la table à lire
	readNbLines(equipment);
}

VOID DevIOIENapbusActionGetTableData::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	switch ( m_subAction )
	{
		case SubActionReadNbLines:
			processReadNbLines(equipment, pModbusEvent);
			break;

		case SubActionReadData:
			processReadData(equipment, pModbusEvent);
			break;
	}
}

VOID DevIOIENapbusActionGetTableData::readNbLines(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionReadNbLines;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading table table");

	long tableTableNbLineColumnType;
	if ( equipment.typeIs("XFLOW") )
	{
		tableTableNbLineColumnType = DevIOIENapbusPduValue::TypeInt16;
	}
	else if ( equipment.typeIs("TBC") )
	{
		tableTableNbLineColumnType = DevIOIENapbusPduValue::TypeWord;
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: unknown equipment type");
		setState( DEVIO_BAD_CONFIG );
		return;
	}

	// Créer l'action de lecture de la table des tables
	m_getDataAction = PGetDataAction( new DevIOIENapbusActionGetData(1) );

	if (!m_getDataAction->setDataAddress(0, DevIOIENapbusInterface::ParamDataTableIndex, m_tableTableIndex) ||
		!m_getDataAction->setDataAddress(0, DevIOIENapbusInterface::ParamDataLineIndex, m_tableIndex) ||
		!m_getDataAction->setDataAddress(0, DevIOIENapbusInterface::ParamDataColumnIndex, m_tableTableNbLineColumnIndex) ||
		!m_getDataAction->setDataParameter(0, DevIOIENapbusInterface::ParamDataColumnType, tableTableNbLineColumnType) )
	{
		setState( DEVIO_BAD_CONFIG );
		return;
	}

	m_getDataAction->setCompatibleDataType(0, m_nbLine);

	// Démarrer l'action de lecture de la table des tables
	m_getDataAction->start(equipment);
	m_active = m_getDataAction->active();

	if ( !m_active )
	{
		setState( m_getDataAction->getState() );
	}
}

VOID DevIOIENapbusActionGetTableData::processReadNbLines(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des tables
	m_getDataAction->processEvent(equipment, pModbusEvent);
	m_active = m_getDataAction->active();
	if ( m_active ) return;

	// L'action de lecture de la table des tables est terminée
	if ( m_getDataAction->getState() != DEVIO_OK )
	{
		setState( m_getDataAction->getState() );
		return;
	}

	// Obtenir le nombre de lignes de la table à lire
	m_getDataAction->getValue(0, m_nbLine);

	// Lire les 1ères données de la table
	if ( m_currentLineIndex < m_nbLine ) readData(equipment);
}

VOID DevIOIENapbusActionGetTableData::readData(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionReadData;

	// Déterminer le nombre de données à lire
	USHORT numberOfData = computeNumberOfDataInNextFrame(equipment);

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading table line %d/%d at column %d/%d (%d data)",
		m_currentLineIndex + 1,
		m_nbLine,
		m_currentColumnIndex + 1,
		m_columnTypes.size(),
		numberOfData);

	// Créer l'action de lecture des données
	m_getDataAction = PGetDataAction( new DevIOIENapbusActionGetData( numberOfData ) );

	if ( !m_getDataAction->setBlocAddress(DevIOIENapbusInterface::ParamDataTableIndex, m_tableIndex) )
	{
		setState( DEVIO_BAD_CONFIG );
		return;
	}

	long lineIndex = m_currentLineIndex;
	ColumnTypes::const_iterator columnIt = getCurrentColumnTypeIt();

	for ( USHORT dataIndex = 0; dataIndex < numberOfData; ++dataIndex )
	{
		if (!m_getDataAction->setDataAddress(dataIndex, DevIOIENapbusInterface::ParamDataLineIndex, lineIndex) ||
			!m_getDataAction->setDataAddress(dataIndex, DevIOIENapbusInterface::ParamDataColumnIndex, columnIt->first) ||
			!m_getDataAction->setDataParameter(dataIndex, DevIOIENapbusInterface::ParamDataColumnType, columnIt->second.physicalType) )
		{
			setState( DEVIO_BAD_CONFIG );
			return;
		}

		m_getDataAction->setDataType(dataIndex, columnIt->second.usDevioType, columnIt->second.usDevioLengthMax);

		++columnIt;
		if ( columnIt == m_columnTypes.end() )
		{
			columnIt = m_columnTypes.begin();
			++lineIndex;
		}
	}

	// Démarrer l'action de lecture des données
	m_getDataAction->start(equipment);
	m_active = m_getDataAction->active();

	if ( !m_active )
	{
		setState( m_getDataAction->getState() );
	}
}

VOID DevIOIENapbusActionGetTableData::processReadData(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture des données
	m_getDataAction->processEvent(equipment, pModbusEvent);
	m_active = m_getDataAction->active();
	if ( m_active ) return;

	// L'action de lecture des données est terminée
	if ( m_getDataAction->getState() != DEVIO_OK )
	{
		setState( m_getDataAction->getState() );
		return;
	}

	// Obtenir les données
	ColumnTypes::const_iterator columnIt = getCurrentColumnTypeIt();

	for ( USHORT dataIndex = 0; dataIndex < m_getDataAction->numberOfData(); ++dataIndex )
	{
		m_tableDataLines[m_currentLineIndex][columnIt->first].set(
			static_cast<e_DEVIO_Objects>(columnIt->second.usDevioType),
			m_getDataAction->getValue(dataIndex) );

		++m_currentColumnIndex;
		++columnIt;
		if ( columnIt == m_columnTypes.end() )
		{
			columnIt = m_columnTypes.begin();
			m_currentColumnIndex = 0;
			++m_currentLineIndex;
		}
	}

	// Lire les données suivantes
	if ( m_currentLineIndex < m_nbLine )
	{
		readData(equipment);
	}
	else
	{
		// Lecture terminée
		m_getDataAction = PGetDataAction();
	}
}

USHORT DevIOIENapbusActionGetTableData::computeNumberOfDataInNextFrame(DevIOIENapbusEquipment & equipment)
{
	USHORT result = 0;

	USHORT readRequestFrameSize = equipment.modbusAdrFctAndBccSize
		+ DevIOIENapbusActionGetData::requestFrameFixedPartSize(equipment);
	USHORT readAnswerFrameSize = equipment.modbusAdrFctAndBccSize
		+ DevIOIENapbusActionGetData::answerFrameFixedPartSize(equipment);

	long lineIndex = m_currentLineIndex;
	ColumnTypes::const_iterator columnIt = getCurrentColumnTypeIt();

	while ( lineIndex < m_nbLine )
	{
		readRequestFrameSize += DevIOIENapbusActionGetData::requestFrameBlocPartSize(equipment);

		readAnswerFrameSize += DevIOIENapbusActionGetData::answerFrameBlocPartSize(equipment,
			columnIt->second.physicalType,
			columnIt->second.usDevioLengthMax);

		if ( readRequestFrameSize > DevIOIENapbusActionGetData::maxFrameSizeMargin(equipment) ) break;
		if ( readAnswerFrameSize > DevIOIENapbusActionGetData::maxFrameSizeMargin(equipment) ) break;

		++result;

		++columnIt;
		if ( columnIt == m_columnTypes.end() )
		{
			columnIt = m_columnTypes.begin();
			++lineIndex;
		}
	}

	return result;
}

DevIOIENapbusActionGetTableData::ColumnTypes::const_iterator DevIOIENapbusActionGetTableData::getCurrentColumnTypeIt() const
{
	ColumnTypes::const_iterator columnIt = m_columnTypes.begin();

	for ( long columnIndex = 0; columnIndex < m_currentColumnIndex; ++columnIndex )
	{
		++columnIt;
	}

	return columnIt;
}

USHORT DevIOIENapbusActionGetTableData::getState() const
{
	return m_usState;
}

VOID DevIOIENapbusActionGetTableData::setState(USHORT usState)
{
	m_usState = usState;
}

long DevIOIENapbusActionGetTableData::nbLine() const
{
	return m_nbLine;
}

VOID DevIOIENapbusActionGetTableData::setTableIndex(long tableIndex)
{
	m_tableIndex = tableIndex;
}

VOID DevIOIENapbusActionGetTableData::setDataType(long columnIndex, DevIOIENapbusPduValue::PhysicalDataType physicalType, USHORT usDevioType, USHORT usDevioLengthMax)
{
	m_columnTypes[columnIndex].physicalType = physicalType;
	m_columnTypes[columnIndex].usDevioType = usDevioType;
	m_columnTypes[columnIndex].usDevioLengthMax = usDevioLengthMax;
}

const DevIOIENapbusDevioValue & DevIOIENapbusActionGetTableData::getValue(long columnIndex, long lineIndex) const
{
	return m_tableDataLines.find(lineIndex)->second.find(columnIndex)->second;
}

VOID DevIOIENapbusActionGetTableData::setCompatibleDataType(long columnIndex, DevIOIENapbusPduValue::PhysicalDataType physicalType, const std::string &, USHORT usDevioLengthMax)
{
	setDataType(columnIndex, physicalType, DEVIO_DATA_ARRAY, usDevioLengthMax);
}

VOID DevIOIENapbusActionGetTableData::getValue(long columnIndex, long lineIndex, std::string & value) const
{
	const DevIOIENapbusDevioValue & devioValue = getValue(columnIndex, lineIndex);

	value.assign(	(PCSTR) devioValue->sBuffer.pvData,
					devioValue->sBuffer.usLength );
}

#define DEVIOIE_NAPBUS_DEFINE_GETVALUE( DataType, UnionMember ) \
	VOID DevIOIENapbusActionGetTableData::setCompatibleDataType(long columnIndex, DevIOIENapbusPduValue::PhysicalDataType physicalType, const DataType &) \
	{ \
		setDataType(columnIndex, physicalType, DEVIO_DATA_##DataType); \
	} \
	\
	VOID DevIOIENapbusActionGetTableData::getValue(long columnIndex, long lineIndex, DataType & value) const \
	{ \
		value = getValue(columnIndex, lineIndex)->UnionMember; \
	}

	DEVIOIE_NAPBUS_DEFINE_GETVALUE(BYTE,	by)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(CHAR,	c)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(USHORT,	us)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(SHORT,	s)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(UINT,	ui)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(INT,		i)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(ULONG,	ul)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(LONG,	l)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(FLOAT,	f)
	DEVIOIE_NAPBUS_DEFINE_GETVALUE(DOUBLE,	d)

#undef DEVIOIE_NAPBUS_DEFINE_GETVALUE
