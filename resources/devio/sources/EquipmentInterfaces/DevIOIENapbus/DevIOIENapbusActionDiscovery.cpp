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
   #pragma warning( disable : 4786 4503 4275 4251 )
#endif

extern "C"
{
#include "DevIOIdParameters.h"
}

#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusActionDiscovery.h"
#include "DevIOIENapbusEquipments.h"
#include "DevIOIENapbusActionReadData.h"
#include "DevIOIENapbusActionWriteData.h"

#include <sstream>

// I18n
#define _(text) text

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionDiscovery
//-----------------------------------------------------------------------------
const long DevIOIENapbusActionDiscovery::m_noValueColumn						= -1;
const unsigned short DevIOIENapbusActionDiscovery::m_noValueOperation			= 0;

const long DevIOIENapbusActionDiscovery::m_xflowTableTableIndex					= 0;
const long DevIOIENapbusActionDiscovery::m_xflowTableNatureColumnIndex			= 3;

const USHORT DevIOIENapbusActionDiscovery::m_xflowVariableTableNature			= 2;
const long DevIOIENapbusActionDiscovery::m_xflowVariableIoColumnIndex			= 16;
const long DevIOIENapbusActionDiscovery::m_xflowVariableNameColumnIndex			= 0;
const long DevIOIENapbusActionDiscovery::m_xflowVariableDescriptionColumnIndex	= 1;
const long DevIOIENapbusActionDiscovery::m_xflowVariableTypeColumnIndex			= 10;
const long DevIOIENapbusActionDiscovery::m_xflowVariableUnitColumnIndex			= 12;
const long DevIOIENapbusActionDiscovery::m_xflowVariableValueColumnIndex		= 11;
const long DevIOIENapbusActionDiscovery::m_xflowVariableIoRead					= 0;
const long DevIOIENapbusActionDiscovery::m_xflowVariableIoWrite					= 1;
const long DevIOIENapbusActionDiscovery::m_xflowVariableIoReadWrite				= 2;

const USHORT DevIOIENapbusActionDiscovery::m_xflowAlarmTableNature				= 4;
const long DevIOIENapbusActionDiscovery::m_xflowAlarmNameColumnIndex			= 0;
const long DevIOIENapbusActionDiscovery::m_xflowAlarmDescriptionColumnIndex		= 26;
const long DevIOIENapbusActionDiscovery::m_xflowAlarmFileColumnIndex			= 14;
const long DevIOIENapbusActionDiscovery::m_xflowAlarmOriginColumnIndex			= 4;
const long DevIOIENapbusActionDiscovery::m_xflowAlarmVariableColumnIndex		= 5;
const long DevIOIENapbusActionDiscovery::m_xflowAlarmStatusColumnIndex			= 2;
const long DevIOIENapbusActionDiscovery::m_xflowAlarmOriginVariable				= 0;

const USHORT DevIOIENapbusActionDiscovery::m_xflowFileTableNature				= 10;
const long DevIOIENapbusActionDiscovery::m_xflowFileNameColumnIndex				= 0;
const long DevIOIENapbusActionDiscovery::m_xflowFileTypeColumnIndex				= 7;
const long DevIOIENapbusActionDiscovery::m_xflowFileTypeAlarm					= 2;
const long DevIOIENapbusActionDiscovery::m_xflowFileTypeEvent					= 4;
const long DevIOIENapbusActionDiscovery::m_xflowFileTypeMeasure					= 3;
const long DevIOIENapbusActionDiscovery::m_xflowFileTypeState					= 10;

const USHORT DevIOIENapbusActionDiscovery::m_xflowRecordTableNature				= 46;
const long DevIOIENapbusActionDiscovery::m_xflowRecordFileColumnIndex			= 0;
const long DevIOIENapbusActionDiscovery::m_xflowRecordVariableColumnIndex		= 1;
const long DevIOIENapbusActionDiscovery::m_xflowRecordOperationColumnIndex		= 2;

const long DevIOIENapbusActionDiscovery::m_tbcAnalogInputTableIndex				= 5;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogInputNameColumnIndex		= 0;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogInputUnitColumnIndex		= 1;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogInputLevelColumnIndex		= 19;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogInputValueColumnIndex		= 2;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogInputAlarmColumnIndex		= 3;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogInputMinColumnIndex			= 16;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogInputMaxColumnIndex			= 17;

const long DevIOIENapbusActionDiscovery::m_tbcAnalogOutputTableIndex			= 8;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogOutputNameColumnIndex		= 0;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogOutputLevelColumnIndex		= 8;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogOutputValueColumnIndex		= 1;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogOutputAlarmColumnIndex		= 2;

const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputTableIndex			= 6;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputNameColumnIndex		= 0;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputUnitColumnIndex		= 14;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputLevelColumnIndex		= 15;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputTypeColumnIndex		= 13;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputValueColumnIndex		= 1;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputCptTpsColumnIndex		= 28;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputCptImpColumnIndex		= 23;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputAlarmColumnIndex		= 2;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputTypeState				= 1;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputTypeTime				= 2;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalInputTypePulse				= 4;

const long DevIOIENapbusActionDiscovery::m_tbcDigitalOutputTableIndex			= 7;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalOutputNameColumnIndex		= 0;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalOutputLevelColumnIndex		= 9;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalOutputValueColumnIndex		= 1;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalOutputAlarmColumnIndex		= 2;

const long DevIOIENapbusActionDiscovery::m_tbcAnalogUnitTableIndex				= 15;
const long DevIOIENapbusActionDiscovery::m_tbcAnalogUnitNameColumnIndex			= 0;

const long DevIOIENapbusActionDiscovery::m_tbcDigitalUnitTableIndex				= 14;
const long DevIOIENapbusActionDiscovery::m_tbcDigitalUnitNameColumnIndex		= 0;

const long DevIOIENapbusActionDiscovery::m_tbcFileTableIndex					= 18;
const long DevIOIENapbusActionDiscovery::m_tbcFileTypeColumnIndex				= 1;
const long DevIOIENapbusActionDiscovery::m_tbcFileMaxRecordColumnIndex			= 2;
const long DevIOIENapbusActionDiscovery::m_tbcFileTypeDetailed					= 1;
const long DevIOIENapbusActionDiscovery::m_tbcFileTypeSynthesis					= 2;

const long DevIOIENapbusActionDiscovery::m_shortStringColumnMaxSize				= 32;
const long DevIOIENapbusActionDiscovery::m_longStringColumnMaxSize				= 100;

const char * DevIOIENapbusActionDiscovery::m_xflowAlarmNamePrefix				= "A_";
const char * DevIOIENapbusActionDiscovery::m_xflowVarNamePrefix					= "V_";

DevIOIENapbusActionDiscovery::DevIOIENapbusActionDiscovery(
	DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest
	)
	: m_discoveryRequest(discoveryRequest)
	, m_active(FALSE)
	, m_discoveredEquipment( new DevIOIENapbusDiscoveredEquipment(m_discoveryRequest) )
	, m_getXflowTableTableAction(m_xflowTableTableIndex)
	, m_getTbcAnalogInputTableAction(m_tbcAnalogInputTableIndex)
	, m_getTbcAnalogOutputTableAction(m_tbcAnalogOutputTableIndex)
	, m_getTbcDigitalInputTableAction(m_tbcDigitalInputTableIndex)
	, m_getTbcDigitalOutputTableAction(m_tbcDigitalOutputTableIndex)
	, m_getTbcAnalogUnitTableAction(m_tbcAnalogUnitTableIndex)
	, m_getTbcDigitalUnitTableAction(m_tbcDigitalUnitTableIndex)
	, m_getTbcFileTableAction(m_tbcFileTableIndex)
	, m_currentTbcFile(0)
{
}

BOOL DevIOIENapbusActionDiscovery::active()
{
	return m_active;
}

VOID DevIOIENapbusActionDiscovery::clean()
{
	setState( DEVIO_EQUIPMENT_DISCONNECTION );
}

VOID DevIOIENapbusActionDiscovery::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions de lecture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if ( equipment.typeIs("XFLOW") )
	{
		readXflowTables(equipment);
	}
	else if ( equipment.typeIs("TBC") )
	{
		readTbcAnalogInput(equipment);
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: unknown equipment type");
		setState( DEVIO_BAD_CONFIG );
	}
}

VOID DevIOIENapbusActionDiscovery::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Indiquer que l'action est terminée
	m_active = FALSE;

	// Erreur dans la couche basse modbus (déja tracée)
	if ( pModbusEvent->sStatus.usEquipment != DEVIO_OK )
	{
		setState( pModbusEvent->sStatus.usEquipment );
		return;
	}

	// Erreur dans l'équipement distant
	if ( pModbusEvent->byModbusFunction & NAPBUS_ERROR_ON_FCT )
	{
		traceModbusError(pModbusEvent);
		setState( DEVIO_NO_OK );
		return;
	}

	switch ( m_subAction )
	{
		case SubActionXflowTables:
			processXflowTables(equipment, pModbusEvent);
			break;

		case SubActionXflowVariables:
			processXflowVariables(equipment, pModbusEvent);
			break;

		case SubActionXflowAlarms:
			processXflowAlarms(equipment, pModbusEvent);
			break;

		case SubActionXflowFiles:
			processXflowFiles(equipment, pModbusEvent);
			break;

		case SubActionXflowRecords:
			processXflowRecords(equipment, pModbusEvent);
			break;

		case SubActionTbcAnalogInput:
			processTbcAnalogInput(equipment, pModbusEvent);
			break;

		case SubActionTbcAnalogOutput:
			processTbcAnalogOutput(equipment, pModbusEvent);
			break;

		case SubActionTbcDigitalInput:
			processTbcDigitalInput(equipment, pModbusEvent);
			break;

		case SubActionTbcDigitalOutput:
			processTbcDigitalOutput(equipment, pModbusEvent);
			break;

		case SubActionTbcAnalogUnit:
			processTbcAnalogUnit(equipment, pModbusEvent);
			break;

		case SubActionTbcDigitalUnit:
			processTbcDigitalUnit(equipment, pModbusEvent);
			break;

		case SubActionTbcFiles:
			processTbcFiles(equipment, pModbusEvent);
			break;

		case SubActionTbcFileStruct:
			processTbcFileStruct(equipment, pModbusEvent);
			break;
	}
}

VOID DevIOIENapbusActionDiscovery::readXflowTables(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowTables;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading table table");

	// Créer l'action de lecture de la table des tables

	// Colonne Nature
	USHORT tableNature;
	m_getXflowTableTableAction.setCompatibleDataType(m_xflowTableNatureColumnIndex, DevIOIENapbusPduValue::TypeWord, tableNature);

	// Démarrer l'action de lecture de la table des tables
	m_getXflowTableTableAction.start(equipment);
	m_active = m_getXflowTableTableAction.active();

	if ( !m_active )
	{
		setState( m_getXflowTableTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processXflowTables(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des tables
	m_getXflowTableTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getXflowTableTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des variables est terminée
	if ( m_getXflowTableTableAction.getState() != DEVIO_OK )
	{
		setState( m_getXflowTableTableAction.getState() );
		return;
	}

	// Analyser la table des tables
	parseXflowTablesTable(equipment);
}

VOID DevIOIENapbusActionDiscovery::parseXflowTablesTable(DevIOIENapbusEquipment & equipment)
{
	m_xflowVariableTableIndex = findXflowTable( m_xflowVariableTableNature );
	if ( m_xflowVariableTableIndex == m_getXflowTableTableAction.nbLine() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n variables table not found in table table");
		setState( DEVIO_NO_OK );
		return;
	}
	m_getXflowVariableTableAction.setTableIndex( m_xflowVariableTableIndex );

	m_xflowAlarmTableIndex = findXflowTable( m_xflowAlarmTableNature );
	if ( m_xflowAlarmTableIndex == m_getXflowTableTableAction.nbLine() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n alarms table not found in table table");
		setState( DEVIO_NO_OK );
		return;
	}
	m_getXflowAlarmTableAction.setTableIndex( m_xflowAlarmTableIndex );

	m_xflowFileTableIndex = findXflowTable( m_xflowFileTableNature );
	if ( m_xflowFileTableIndex == m_getXflowTableTableAction.nbLine() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n files table not found in table table");
		setState( DEVIO_NO_OK );
		return;
	}
	m_getXflowFileTableAction.setTableIndex( m_xflowFileTableIndex );

	m_xflowRecordTableIndex = findXflowTable( m_xflowRecordTableNature );
	if ( m_xflowRecordTableIndex == m_getXflowTableTableAction.nbLine() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n records table not found in table table");
		setState( DEVIO_NO_OK );
		return;
	}
	m_getXflowRecordTableAction.setTableIndex( m_xflowRecordTableIndex );

	// Lire la table des variables
	readXflowVariables(equipment);
}

VOID DevIOIENapbusActionDiscovery::readXflowVariables(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowVariables;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading variables table");

	// Créer l'action de lecture de la table des variables

	// Colonne Type d'accès
	USHORT varIo;
	m_getXflowVariableTableAction.setCompatibleDataType(m_xflowVariableIoColumnIndex, DevIOIENapbusPduValue::TypeWord, varIo);

	// Colonne Mnémonique
	std::string varName;
	m_getXflowVariableTableAction.setCompatibleDataType(m_xflowVariableNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, varName, m_shortStringColumnMaxSize);

	// Colonne Description
	std::string varDescription;
	m_getXflowVariableTableAction.setCompatibleDataType(m_xflowVariableDescriptionColumnIndex, DevIOIENapbusPduValue::TypePString, varDescription, m_longStringColumnMaxSize);

	// Colonne Type de donnée
	USHORT varType;
	m_getXflowVariableTableAction.setCompatibleDataType(m_xflowVariableTypeColumnIndex, DevIOIENapbusPduValue::TypeWord, varType);

	// Colonne Unité
	std::string varUnit;
	m_getXflowVariableTableAction.setCompatibleDataType(m_xflowVariableUnitColumnIndex, DevIOIENapbusPduValue::TypePString, varUnit, m_longStringColumnMaxSize);

	// Démarrer l'action de lecture de la table des variables
	m_getXflowVariableTableAction.start(equipment);
	m_active = m_getXflowVariableTableAction.active();

	if ( !m_active )
	{
		setState( m_getXflowVariableTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processXflowVariables(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des variables
	m_getXflowVariableTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getXflowVariableTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des variables est terminée
	if ( m_getXflowVariableTableAction.getState() != DEVIO_OK )
	{
		setState( m_getXflowVariableTableAction.getState() );
		return;
	}

	// Lire la table des alarmes
	readXflowAlarms(equipment);
}

VOID DevIOIENapbusActionDiscovery::readXflowAlarms(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowAlarms;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading alarms table");

	// Créer l'action de lecture de la table des alarmes

	// Colonne Mnémonique
	std::string alarmName;
	m_getXflowAlarmTableAction.setCompatibleDataType(m_xflowAlarmNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, alarmName, m_shortStringColumnMaxSize);

	// Colonne Description
	std::string alarmDescription;
	m_getXflowAlarmTableAction.setCompatibleDataType(m_xflowAlarmDescriptionColumnIndex, DevIOIENapbusPduValue::TypePString, alarmDescription, m_longStringColumnMaxSize);

	// Colonne Fichier
	std::string alarmFile;
	m_getXflowAlarmTableAction.setCompatibleDataType(m_xflowAlarmFileColumnIndex, DevIOIENapbusPduValue::TypeStrin0, alarmFile, m_shortStringColumnMaxSize);

	// Colonne Origine
	USHORT alarmOrigin;
	m_getXflowAlarmTableAction.setCompatibleDataType(m_xflowAlarmOriginColumnIndex, DevIOIENapbusPduValue::TypeWord, alarmOrigin);

	// Colonne Variable
	std::string alarmVariable;
	m_getXflowAlarmTableAction.setCompatibleDataType(m_xflowAlarmVariableColumnIndex, DevIOIENapbusPduValue::TypeStrin0, alarmVariable, m_shortStringColumnMaxSize);

	// Démarrer l'action de lecture de la table des alarmes
	m_getXflowAlarmTableAction.start(equipment);
	m_active = m_getXflowAlarmTableAction.active();

	if ( !m_active )
	{
		setState( m_getXflowAlarmTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processXflowAlarms(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des alarmes
	m_getXflowAlarmTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getXflowAlarmTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des alarmes est terminée
	if ( m_getXflowAlarmTableAction.getState() != DEVIO_OK )
	{
		setState( m_getXflowAlarmTableAction.getState() );
		return;
	}

	// Lire la table des fichiers
	readXflowFiles(equipment);
}

VOID DevIOIENapbusActionDiscovery::readXflowFiles(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowFiles;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading files table");

	// Créer l'action de lecture de la table des fichiers

	// Colonne Mnémonique
	std::string fileName;
	m_getXflowFileTableAction.setCompatibleDataType(m_xflowFileNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, fileName, m_shortStringColumnMaxSize);

	// Colonne Type
	USHORT fileType;
	m_getXflowFileTableAction.setCompatibleDataType(m_xflowFileTypeColumnIndex, DevIOIENapbusPduValue::TypeWord, fileType);

	// Démarrer l'action de lecture de la table des fichiers
	m_getXflowFileTableAction.start(equipment);
	m_active = m_getXflowFileTableAction.active();

	if ( !m_active )
	{
		setState( m_getXflowFileTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processXflowFiles(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des fichiers
	m_getXflowFileTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getXflowFileTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des fichiers est terminée
	if ( m_getXflowFileTableAction.getState() != DEVIO_OK )
	{
		setState( m_getXflowFileTableAction.getState() );
		return;
	}

	// Lire la table des variables à enregistrer
	readXflowRecords(equipment);
}

VOID DevIOIENapbusActionDiscovery::readXflowRecords(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowRecords;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading records table");

	// Créer l'action de lecture de la table des variables à enregistrer

	// Colonne Fichier
	std::string recordFile;
	m_getXflowRecordTableAction.setCompatibleDataType(m_xflowRecordFileColumnIndex, DevIOIENapbusPduValue::TypeStrin0, recordFile, m_shortStringColumnMaxSize);

	// Colonne Variable
	std::string recordVariable;
	m_getXflowRecordTableAction.setCompatibleDataType(m_xflowRecordVariableColumnIndex, DevIOIENapbusPduValue::TypeStrin0, recordVariable, m_shortStringColumnMaxSize);

	if (equipment.recordOp())
	{
		// Colonne Operation
		USHORT recordOperation;
		m_getXflowRecordTableAction.setCompatibleDataType(m_xflowRecordOperationColumnIndex, DevIOIENapbusPduValue::TypeInt16, recordOperation);
	}

	// Démarrer l'action de lecture de la table des variables à enregistrer
	m_getXflowRecordTableAction.start(equipment);
	m_active = m_getXflowRecordTableAction.active();

	if ( !m_active )
	{
		setState( m_getXflowRecordTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processXflowRecords(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des variables à enregistrer
	m_getXflowRecordTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getXflowRecordTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des variables à enregistrer est terminée
	if ( m_getXflowRecordTableAction.getState() != DEVIO_OK )
	{
		setState( m_getXflowRecordTableAction.getState() );
		return;
	}

	// Analyser les tables lues
	parseXflowTables(equipment);
}

VOID DevIOIENapbusActionDiscovery::readTbcAnalogInput(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionTbcAnalogInput;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading analog input table");

	// Créer l'action de lecture de la table des entrées analogiques

	// Colonne Mnémonique
	std::string varName;
	m_getTbcAnalogInputTableAction.setCompatibleDataType(m_tbcAnalogInputNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, varName, m_shortStringColumnMaxSize);

	// Colonne Unité
	BYTE varUnit;
	m_getTbcAnalogInputTableAction.setCompatibleDataType(m_tbcAnalogInputUnitColumnIndex, DevIOIENapbusPduValue::TypeByte, varUnit);

	// Colonne Niveau
	BYTE varLevel;
	m_getTbcAnalogInputTableAction.setCompatibleDataType(m_tbcAnalogInputLevelColumnIndex, DevIOIENapbusPduValue::TypeByte, varLevel);

	// Colonne Min
	double varMin;
	m_getTbcAnalogInputTableAction.setCompatibleDataType(m_tbcAnalogInputMinColumnIndex, DevIOIENapbusPduValue::TypeRBCD, varMin);

	// Colonne Max
	double varMax;
	m_getTbcAnalogInputTableAction.setCompatibleDataType(m_tbcAnalogInputMaxColumnIndex, DevIOIENapbusPduValue::TypeRBCD, varMax);

	// Démarrer l'action de lecture de la table des entrées analogiques
	m_getTbcAnalogInputTableAction.start(equipment);
	m_active = m_getTbcAnalogInputTableAction.active();

	if ( !m_active )
	{
		setState( m_getTbcAnalogInputTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processTbcAnalogInput(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des entrées analogiques
	m_getTbcAnalogInputTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getTbcAnalogInputTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des entrées analogiques est terminée
	if ( m_getTbcAnalogInputTableAction.getState() != DEVIO_OK )
	{
		setState( m_getTbcAnalogInputTableAction.getState() );
		return;
	}

	// Lire la table des sorties analogiques
	readTbcAnalogOutput(equipment);
}

VOID DevIOIENapbusActionDiscovery::readTbcAnalogOutput(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionTbcAnalogOutput;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading analog output table");

	// Créer l'action de lecture de la table des sorties analogiques

	// Colonne Mnémonique
	std::string varName;
	m_getTbcAnalogOutputTableAction.setCompatibleDataType(m_tbcAnalogOutputNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, varName, m_shortStringColumnMaxSize);

	// Colonne Niveau
	BYTE varLevel;
	m_getTbcAnalogOutputTableAction.setCompatibleDataType(m_tbcAnalogOutputLevelColumnIndex, DevIOIENapbusPduValue::TypeByte, varLevel);

	// Démarrer l'action de lecture de la table des sorties analogiques
	m_getTbcAnalogOutputTableAction.start(equipment);
	m_active = m_getTbcAnalogOutputTableAction.active();

	if ( !m_active )
	{
		setState( m_getTbcAnalogOutputTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processTbcAnalogOutput(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des sorties analogiques
	m_getTbcAnalogOutputTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getTbcAnalogOutputTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des sorties analogiques est terminée
	if ( m_getTbcAnalogOutputTableAction.getState() != DEVIO_OK )
	{
		setState( m_getTbcAnalogOutputTableAction.getState() );
		return;
	}

	// Lire la table des entrées logiques
	readTbcDigitalInput(equipment);
}

VOID DevIOIENapbusActionDiscovery::readTbcDigitalInput(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionTbcDigitalInput;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading digital input table");

	// Créer l'action de lecture de la table des entrées logiques

	// Colonne Mnémonique
	std::string varName;
	m_getTbcDigitalInputTableAction.setCompatibleDataType(m_tbcDigitalInputNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, varName, m_shortStringColumnMaxSize);

	// Colonne Unité
	BYTE varUnit;
	m_getTbcDigitalInputTableAction.setCompatibleDataType(m_tbcDigitalInputUnitColumnIndex, DevIOIENapbusPduValue::TypeByte, varUnit);

	// Colonne Niveau
	BYTE varLevel;
	m_getTbcDigitalInputTableAction.setCompatibleDataType(m_tbcDigitalInputLevelColumnIndex, DevIOIENapbusPduValue::TypeByte, varLevel);

	// Colonne Type
	BYTE varType;
	m_getTbcDigitalInputTableAction.setCompatibleDataType(m_tbcDigitalInputTypeColumnIndex, DevIOIENapbusPduValue::TypeByte, varType);

	// Démarrer l'action de lecture de la table des entrées logiques
	m_getTbcDigitalInputTableAction.start(equipment);
	m_active = m_getTbcDigitalInputTableAction.active();

	if ( !m_active )
	{
		setState( m_getTbcDigitalInputTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processTbcDigitalInput(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des entrées logiques
	m_getTbcDigitalInputTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getTbcDigitalInputTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des entrées logiques est terminée
	if ( m_getTbcDigitalInputTableAction.getState() != DEVIO_OK )
	{
		setState( m_getTbcDigitalInputTableAction.getState() );
		return;
	}

	// Lire la table des sorties logiques
	readTbcDigitalOutput(equipment);
}

VOID DevIOIENapbusActionDiscovery::readTbcDigitalOutput(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionTbcDigitalOutput;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading digital output table");

	// Créer l'action de lecture de la table des sorties logiques

	// Colonne Mnémonique
	std::string varName;
	m_getTbcDigitalOutputTableAction.setCompatibleDataType(m_tbcDigitalOutputNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, varName, m_shortStringColumnMaxSize);

	// Colonne Niveau
	BYTE varLevel;
	m_getTbcDigitalOutputTableAction.setCompatibleDataType(m_tbcDigitalOutputLevelColumnIndex, DevIOIENapbusPduValue::TypeByte, varLevel);

	// Démarrer l'action de lecture de la table des sorties logiques
	m_getTbcDigitalOutputTableAction.start(equipment);
	m_active = m_getTbcDigitalOutputTableAction.active();

	if ( !m_active )
	{
		setState( m_getTbcDigitalOutputTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processTbcDigitalOutput(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des sorties logiques
	m_getTbcDigitalOutputTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getTbcDigitalOutputTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des sorties logiques est terminée
	if ( m_getTbcDigitalOutputTableAction.getState() != DEVIO_OK )
	{
		setState( m_getTbcDigitalOutputTableAction.getState() );
		return;
	}

	// Lire la table des unités analogiques
	readTbcAnalogUnit(equipment);
}

VOID DevIOIENapbusActionDiscovery::readTbcAnalogUnit(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionTbcAnalogUnit;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading analog unit table");

	// Créer l'action de lecture de la table des unités analogiques

	// Colonne Mnémonique
	std::string unitName;
	m_getTbcAnalogUnitTableAction.setCompatibleDataType(m_tbcAnalogUnitNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, unitName, m_shortStringColumnMaxSize);

	// Démarrer l'action de lecture de la table des unités analogiques
	m_getTbcAnalogUnitTableAction.start(equipment);
	m_active = m_getTbcAnalogUnitTableAction.active();

	if ( !m_active )
	{
		setState( m_getTbcAnalogUnitTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processTbcAnalogUnit(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des unités analogiques
	m_getTbcAnalogUnitTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getTbcAnalogUnitTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des unités analogiques est terminée
	if ( m_getTbcAnalogUnitTableAction.getState() != DEVIO_OK )
	{
		setState( m_getTbcAnalogUnitTableAction.getState() );
		return;
	}

	// Lire la table des unités logiques
	readTbcDigitalUnit(equipment);
}

VOID DevIOIENapbusActionDiscovery::readTbcDigitalUnit(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionTbcDigitalUnit;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading digital unit table");

	// Créer l'action de lecture de la table des unités logiques

	// Colonne Mnémonique
	std::string unitName;
	m_getTbcDigitalUnitTableAction.setCompatibleDataType(m_tbcDigitalUnitNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, unitName, m_shortStringColumnMaxSize);

	// Démarrer l'action de lecture de la table des unités logiques
	m_getTbcDigitalUnitTableAction.start(equipment);
	m_active = m_getTbcDigitalUnitTableAction.active();

	if ( !m_active )
	{
		setState( m_getTbcDigitalUnitTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processTbcDigitalUnit(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des unités logiques
	m_getTbcDigitalUnitTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getTbcDigitalUnitTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des unités logiques est terminée
	if ( m_getTbcDigitalUnitTableAction.getState() != DEVIO_OK )
	{
		setState( m_getTbcDigitalUnitTableAction.getState() );
		return;
	}

	// Lire la table des fichiers
	readTbcFiles(equipment);
}

VOID DevIOIENapbusActionDiscovery::readTbcFiles(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionTbcFiles;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading files table");

	// Créer l'action de lecture de la table des fichiers

	// Colonne Type
	BYTE type;
	m_getTbcFileTableAction.setCompatibleDataType(m_tbcFileTypeColumnIndex, DevIOIENapbusPduValue::TypeByte, type);

	// Colonne Nombre maximum d'enregistrements
	USHORT maxRecord;
	m_getTbcFileTableAction.setCompatibleDataType(m_tbcFileMaxRecordColumnIndex, DevIOIENapbusPduValue::TypeIWord, maxRecord);

	// Démarrer l'action de lecture de la table des fichiers
	m_getTbcFileTableAction.start(equipment);
	m_active = m_getTbcFileTableAction.active();

	if ( !m_active )
	{
		setState( m_getTbcFileTableAction.getState() );
	}
}

VOID DevIOIENapbusActionDiscovery::processTbcFiles(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des fichiers
	m_getTbcFileTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getTbcFileTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des fichiers est terminée
	if ( m_getTbcFileTableAction.getState() != DEVIO_OK )
	{
		setState( m_getTbcFileTableAction.getState() );
		return;
	}

	// Lire la structure du 1er fichier
	readTbcFileStruct(equipment);
}

VOID DevIOIENapbusActionDiscovery::readTbcFileStruct(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionTbcFileStruct;

	// Sauter les fichiers non gérés
	while ( m_currentTbcFile < m_getTbcFileTableAction.nbLine() )
	{
		USHORT maxRecord;
		m_getTbcFileTableAction.getValue(m_tbcFileMaxRecordColumnIndex, m_currentTbcFile, maxRecord);

		BYTE type;
		m_getTbcFileTableAction.getValue(m_tbcFileTypeColumnIndex, m_currentTbcFile, type);

		if ( maxRecord > 0 && (type == m_tbcFileTypeDetailed || type == m_tbcFileTypeSynthesis) )
			break;

		++m_currentTbcFile;
	}

	if ( m_currentTbcFile < m_getTbcFileTableAction.nbLine() )
	{
		DevIOScreenMsg(DEVIO_SCR_BLACK,
			"\n Reading file %d/%d structure",
			m_currentTbcFile + 1,
			m_getTbcFileTableAction.nbLine() );

		// Créer l'action de lecture de la structure du fichier m_currentTbcFile
		m_getTbcFileStructAction = PGetRecordStruct( new DevIOIENapbusActionGetRecordStruct(m_currentTbcFile) );

		// Démarrer l'action de lecture de la structure du fichier m_currentTbcFile
		m_getTbcFileStructAction->start(equipment);
		m_active = m_getTbcFileStructAction->active();

		if ( !m_active )
		{
			setState( m_getTbcFileStructAction->getState() );
		}
	}
	else
	{
		// Detruire la dernière action de lecture de structure
		m_getTbcFileStructAction = PGetRecordStruct();

		// Analyser les tables lues
		parseTbcTables(equipment);
	}
}

VOID DevIOIENapbusActionDiscovery::processTbcFileStruct(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la structure du fichier m_currentTbcFile
	m_getTbcFileStructAction->processEvent(equipment, pModbusEvent);
	m_active = m_getTbcFileStructAction->active();
	if ( m_active ) return;

	// L'action de lecture de la structure du fichier m_currentTbcFile est terminée
	if ( m_getTbcFileStructAction->getState() != DEVIO_OK )
	{
		setState( m_getTbcFileStructAction->getState() );
		return;
	}

	// Obtenir la structure
	m_tbcFileStructs[m_currentTbcFile] = m_getTbcFileStructAction->recordStruct();

	// Lire la structure du fichier suivant
	++m_currentTbcFile;
	readTbcFileStruct(equipment);
}

VOID DevIOIENapbusActionDiscovery::parseXflowTables(const DevIOIENapbusEquipment & equipment)
{
	discoverXflowDataVariables(equipment, DEVIO_INPUT);
	discoverXflowDataVariables(equipment, DEVIO_OUTPUT);
	discoverXflowDataVariables(equipment, DEVIO_INPUT_OUTPUT);
	discoverXflowDataAlarms(equipment);

	if ( DevIOIENapbusInterface::global()
			.parameters[ DevIOIENapbusInterface::ParamDiscoveryItemHistoricalDataCreate ]
			.in( (PCSTR) m_discoveryRequest->achDiscoveryArguments )
			.isSet() )
	{
		// Créer les données correspondant aux liens
		discoverXflowHistoricals(equipment, DiscoverHistoricalData);
	}

	// Créer les fichiers historiques et les liens
	discoverXflowHistoricals(equipment, DiscoverHistoricalLink);
}

VOID DevIOIENapbusActionDiscovery::discoverXflowDataVariables(const DevIOIENapbusEquipment & equipment, e_DEVIO_IOType ioType)
{
	for ( long line = 0; line < m_getXflowVariableTableAction.nbLine(); ++line )
	{
		USHORT varIo;
		m_getXflowVariableTableAction.getValue(m_xflowVariableIoColumnIndex, line, varIo);

		if (ioType == DEVIO_INPUT && varIo == m_xflowVariableIoRead ||
			ioType == DEVIO_OUTPUT && varIo == m_xflowVariableIoWrite ||
			ioType == DEVIO_INPUT_OUTPUT && varIo == m_xflowVariableIoReadWrite)
		{
			USHORT varType;
			m_getXflowVariableTableAction.getValue(m_xflowVariableTypeColumnIndex, line, varType);

			DevIOIENapbusDevioType devioType;
			if ( DevIOIENapbusPduValue::deduceDevioTypeFromPhysicalType(devioType, DevIOIENapbusPduValue::PhysicalDataType(varType)) )
			{
				if ( devioType.type == DEVIO_DATA_ARRAY )
				{
					devioType.bufferLengthMax = DevIOIENapbusPduValue::variantStringSize;
				}

				std::string blocPrefix;
				if ( ioType == DEVIO_INPUT ) blocPrefix = _("VARIABLES_I_");
				if ( ioType == DEVIO_OUTPUT ) blocPrefix = _("VARIABLES_O_");
				if ( ioType == DEVIO_INPUT_OUTPUT ) blocPrefix = _("VARIABLES_IO_");

				std::string varName;
				m_getXflowVariableTableAction.getValue(m_xflowVariableNameColumnIndex, line, varName);

				std::string varDescription;
				m_getXflowVariableTableAction.getValue(m_xflowVariableDescriptionColumnIndex, line, varDescription);

				std::string varUnit;
				m_getXflowVariableTableAction.getValue(m_xflowVariableUnitColumnIndex, line, varUnit);

				m_discoveredEquipment->addRealTimeData(equipment,
					ioType,
					blocPrefix,
					DEVIO_NO_FLAG,			//m_xflowVarNamePrefix + varName,
					DevIOIENapbusDiscoveredOtherParameter( equipment.useDesc() ? varDescription : varName ),
					DevIOIENapbusDiscoveredOtherParameter(varUnit),
					DevIOIENapbusDiscoveredOtherParameter(),
					DevIOIENapbusDiscoveredOtherParameter(),
					m_xflowVariableTableIndex,
					line,
					m_xflowVariableValueColumnIndex,
					DevIOIENapbusPduValue::TypeVariant,
					false,
					false,
					devioType,
					m_variableListNames,
					varName);
			}
		}
	}
}

VOID DevIOIENapbusActionDiscovery::discoverXflowDataAlarms(const DevIOIENapbusEquipment & equipment)
{
	for ( long line = 0; line < m_getXflowAlarmTableAction.nbLine(); ++line )
	{
		std::string alarmName;
		m_getXflowAlarmTableAction.getValue(m_xflowAlarmNameColumnIndex, line, alarmName);

		std::string alarmDescription;
		m_getXflowAlarmTableAction.getValue(m_xflowAlarmDescriptionColumnIndex, line, alarmDescription);

		m_discoveredEquipment->addRealTimeData(equipment,
			DEVIO_INPUT,
			_("ALARMS_"),
			DEVIO_FLAG_ALARM,//m_xflowAlarmNamePrefix + alarmName,
			DevIOIENapbusDiscoveredOtherParameter(equipment.useDesc() ? alarmDescription : alarmName),
			DevIOIENapbusDiscoveredOtherParameter(),
			DevIOIENapbusDiscoveredOtherParameter(),
			DevIOIENapbusDiscoveredOtherParameter(),
			m_xflowAlarmTableIndex,
			line,
			m_xflowAlarmStatusColumnIndex,
			DevIOIENapbusPduValue::TypeDWord,
			false,
			true,
			DevIOIENapbusDevioType(DEVIO_DATA_BOOL),
			m_alarmListNames,
			alarmName);
	}
}

VOID DevIOIENapbusActionDiscovery::discoverXflowHistoricals(const DevIOIENapbusEquipment & equipment,
	DiscoverHistoricalLinkMode discoverHistoricalLinkMode)
{
	for ( long fileLine = 0; fileLine < m_getXflowFileTableAction.nbLine(); ++fileLine )
	{
		USHORT fileType;
		m_getXflowFileTableAction.getValue(m_xflowFileTypeColumnIndex, fileLine, fileType);

		std::string parameters = getXflowHistoricalParameters(fileType);
		if ( parameters.empty() ) continue;

		std::string fileName;
		m_getXflowFileTableAction.getValue(m_xflowFileNameColumnIndex, fileLine, fileName);

		if ( discoverHistoricalLinkMode == DiscoverHistoricalLink )
		{
			// Créer le fichier historique
			m_discoveredEquipment->addHistorical(fileName, fileLine, parameters);
		}

		// Créer les liens ou les données correspondant aux liens
		discoverXflowHistoricalLink(equipment, discoverHistoricalLinkMode, fileName, fileType);
	}
}

VOID DevIOIENapbusActionDiscovery::discoverXflowHistoricalLink(const DevIOIENapbusEquipment & equipment,
	DiscoverHistoricalLinkMode discoverHistoricalLinkMode,
	const std::string & fileName,
	USHORT fileType)
{
	bool bIhdc = DevIOIENapbusInterface::global()
					.parameters[ DevIOIENapbusInterface::ParamDiscoveryItemHistoricalDataCreate ]
					.in( (PCSTR) m_discoveryRequest->achDiscoveryArguments )
					.isSet();

	if ( fileType == m_xflowFileTypeAlarm || fileType == m_xflowFileTypeEvent )
	{
		// Trouver les liens dans la table des alarmes
		for ( long alarmLine = 0; alarmLine < m_getXflowAlarmTableAction.nbLine(); ++alarmLine )
		{
			std::string alarmFile;
			m_getXflowAlarmTableAction.getValue(m_xflowAlarmFileColumnIndex, alarmLine, alarmFile);

			if ( alarmFile != fileName ) continue;

			std::string alarmName;
			m_getXflowAlarmTableAction.getValue(m_xflowAlarmNameColumnIndex, alarmLine, alarmName);

			std::string alarmDescription;
			m_getXflowAlarmTableAction.getValue(m_xflowAlarmDescriptionColumnIndex, alarmLine, alarmDescription);

			USHORT alarmOrigin;
			m_getXflowAlarmTableAction.getValue(m_xflowAlarmOriginColumnIndex, alarmLine, alarmOrigin);

			std::string alarmVariable;
			m_getXflowAlarmTableAction.getValue(m_xflowAlarmVariableColumnIndex, alarmLine, alarmVariable);

			if ( discoverHistoricalLinkMode == DiscoverHistoricalData )
			{
				m_discoveredEquipment->addHistoricalData(equipment,
					_("HISTORICAL_"),
					bIhdc ?  DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM : DEVIO_FLAG_ALARM,
					DevIOIENapbusDiscoveredOtherParameter(equipment.useDesc() ? alarmDescription : alarmName),
					DevIOIENapbusDiscoveredOtherParameter(),
					alarmName,
					4,
					true,
					DevIOIENapbusDevioType(DEVIO_DATA_BOOL),
					bIhdc ? m_historicalListNames : m_alarmListNames,
					alarmName);

				if ( alarmOrigin == m_xflowAlarmOriginVariable )
				{
					long variableLine = findXflowVariable(alarmVariable);
					if ( variableLine == m_getXflowVariableTableAction.nbLine() )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,
							"\n Alarm variable %s not found in table variable",
							alarmVariable.c_str() );
						continue;
					}

					std::string varDescription;
					m_getXflowVariableTableAction.getValue(m_xflowVariableDescriptionColumnIndex, variableLine, varDescription);

					std::string varUnit;
					m_getXflowVariableTableAction.getValue(m_xflowVariableUnitColumnIndex, variableLine, varUnit);

					m_discoveredEquipment->addHistoricalData(equipment,
						_("HISTORICAL_"),
						bIhdc ?  DEVIO_FLAG_HISTORICAL+DEVIO_NO_FLAG : DEVIO_NO_FLAG,
						DevIOIENapbusDiscoveredOtherParameter(equipment.useDesc() ? varDescription : alarmVariable ),
						DevIOIENapbusDiscoveredOtherParameter(varUnit),
						alarmName,
						8,
						false,
						DevIOIENapbusDevioType(DEVIO_DATA_DOUBLE),
						bIhdc ? m_historicalListNames : m_variableListNames,
						alarmVariable);
				}
			}
			else
			{
				m_discoveredEquipment->addHistoricalLink(
					bIhdc ?  DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM : DEVIO_FLAG_ALARM,
					DevIOIENapbusDiscoveredOtherParameter(equipment.useDesc() ? alarmDescription : alarmName),
					alarmName,
					4,
					true,
					bIhdc ? m_historicalListNames : m_alarmListNames,
					alarmName);

				if ( alarmOrigin == m_xflowAlarmOriginVariable )
				{
					long variableLine = findXflowVariable(alarmVariable);
					if ( variableLine == m_getXflowVariableTableAction.nbLine() )
					{
						DevIOScreenMsg(DEVIO_SCR_RED,
							"\n Alarm variable %s not found in table variable",
							alarmVariable.c_str() );
						continue;
					}

					std::string varDescription;
					m_getXflowVariableTableAction.getValue(m_xflowVariableDescriptionColumnIndex, variableLine, varDescription);


					m_discoveredEquipment->addHistoricalLink(
						bIhdc ?  DEVIO_FLAG_HISTORICAL+DEVIO_NO_FLAG : DEVIO_NO_FLAG,
						DevIOIENapbusDiscoveredOtherParameter(equipment.useDesc() ? varDescription : alarmVariable ),
						alarmName,
						8,
						false,
						bIhdc ? m_historicalListNames : m_variableListNames,
						alarmVariable);
				}
			}
		}
	}
	else if ( fileType == m_xflowFileTypeMeasure || fileType == m_xflowFileTypeState )
	{
		// Trouver les liens dans la table des variables à enregistrer
		for ( long recordLine = 0; recordLine < m_getXflowRecordTableAction.nbLine(); ++recordLine )
		{
			std::string recordFile;
			m_getXflowRecordTableAction.getValue(m_xflowRecordFileColumnIndex, recordLine, recordFile);

			if ( recordFile != fileName ) continue;

			std::string recordVariable;
			m_getXflowRecordTableAction.getValue(m_xflowRecordVariableColumnIndex, recordLine, recordVariable);

			long variableLine = findXflowVariable(recordVariable);
			if ( variableLine == m_getXflowVariableTableAction.nbLine() )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\n Record variable %s not found in table variable",
					recordVariable.c_str() );
				continue;
			}

			std::string varDescription = recordVariable;
			if (equipment.useDesc())
				m_getXflowVariableTableAction.getValue(m_xflowVariableDescriptionColumnIndex, variableLine, varDescription);

			USHORT recordOperation = 0;
			if (equipment.recordOp())
			{
				m_getXflowRecordTableAction.getValue(m_xflowRecordOperationColumnIndex, recordLine, recordOperation);
				// 8: Moyenne
				// 2: Minima
				// 4: Maxima
				// 1: Brute
				switch (recordOperation)
				{
				case 2: varDescription += "_Min"; break;
				case 4: varDescription += "_Max"; break;
				case 8: varDescription += "_Avg"; break;
				case 16: varDescription += "_Tg0"; break;
				case 32: varDescription += "_Te0"; break;
				case 64: varDescription += "_Edc"; break;
				case 128: varDescription += "_Dif"; break;
				case 256: varDescription += "_Cti"; break;
				case 512: varDescription += "_StD"; break;
				case 1024: varDescription += "_10"; break;
				case 2048: varDescription += "_11"; break;
				case 4096: varDescription += "_12"; break;
				case 8192: varDescription += "_13"; break;
				case 16384: varDescription += "_14"; break;
				case 32768: varDescription += "_15"; break;
				}
			}
			//std::string historicalVariableName = (bIhdc ? "H_" : m_xflowVarNamePrefix) + recordVariable;

			if ( discoverHistoricalLinkMode == DiscoverHistoricalData )
			{
				USHORT varType;
				m_getXflowVariableTableAction.getValue(m_xflowVariableTypeColumnIndex, variableLine, varType);

				DevIOIENapbusDevioType devioType;
				if ( !DevIOIENapbusPduValue::deduceDevioTypeFromPhysicalType(devioType, DevIOIENapbusPduValue::PhysicalDataType(varType)) )
					continue;

				if ( devioType.type == DEVIO_DATA_ARRAY )
				{
					devioType.bufferLengthMax = DevIOIENapbusPduValue::variantStringSize;
				}

				std::string varUnit;
				m_getXflowVariableTableAction.getValue(m_xflowVariableUnitColumnIndex, variableLine, varUnit);

				m_discoveredEquipment->addHistoricalData(equipment,
					_("HISTORICAL_"),
					bIhdc ?  DEVIO_FLAG_HISTORICAL+DEVIO_NO_FLAG : DEVIO_NO_FLAG,//historicalVariableName,
					DevIOIENapbusDiscoveredOtherParameter(varDescription),
					DevIOIENapbusDiscoveredOtherParameter(varUnit),
					recordVariable,
					m_noValueColumn,
					false,
					devioType,
					bIhdc ? m_historicalListNames : m_variableListNames,
					recordVariable,
					recordOperation);
			}
			else
			{
				m_discoveredEquipment->addHistoricalLink(
					bIhdc ?  DEVIO_FLAG_HISTORICAL+DEVIO_NO_FLAG : DEVIO_NO_FLAG,
					DevIOIENapbusDiscoveredOtherParameter(varDescription),
					recordVariable,
					m_noValueColumn,
					false,
					bIhdc ? m_historicalListNames : m_variableListNames,
					recordVariable,
					recordOperation);
			}
		}
	}
}

std::string DevIOIENapbusActionDiscovery::getXflowHistoricalParameters(USHORT fileType)
{
	DevIOParameters & parameters = DevIOIENapbusInterface::global().parameters;

	if ( fileType == m_xflowFileTypeAlarm )
	{
		return std::string()
			+ parameters[ DevIOIENapbusInterface::ParamHistoTimeIndex ].key + " 0"
			+ " " + parameters[ DevIOIENapbusInterface::ParamHistoNameIndex ].key + " 6"
			+ " " + parameters[ DevIOIENapbusInterface::ParamHistoOffsetInByte ].key
			+ " " + parameters[ DevIOIENapbusInterface::ParamHistoAcknowledgeAlarms ].key
			+ " " + parameters[ DevIOIENapbusInterface::ParamHistoIsAlarm ].key
			+ " " DEVIO_PARAMETER_ALARMS;
	}

	if ( fileType == m_xflowFileTypeEvent )
	{
		return std::string()
			+ parameters[ DevIOIENapbusInterface::ParamHistoTimeIndex ].key + " 0"
			+ " " + parameters[ DevIOIENapbusInterface::ParamHistoNameIndex ].key + " 6"
			+ " " + parameters[ DevIOIENapbusInterface::ParamHistoOffsetInByte ].key;
	}

	if ( fileType == m_xflowFileTypeMeasure )
	{
		return std::string()
			+ parameters[ DevIOIENapbusInterface::ParamHistoTimeIndex ].key + " 0";
	}

	if ( fileType == m_xflowFileTypeState )
	{
		return std::string()
			+ parameters[ DevIOIENapbusInterface::ParamHistoTimeIndex ].key + " 0"
			+ " " + parameters[ DevIOIENapbusInterface::ParamHistoNameIndex ].key + " 1"
			+ " " + parameters[ DevIOIENapbusInterface::ParamHistoValueIndex ].key + " 4"
			+ " " + parameters[ DevIOIENapbusInterface::ParamHistoOffsetInByte ].key;
	}

	return "";
}

long DevIOIENapbusActionDiscovery::findXflowTable(USHORT searchedNature) const
{
	long line = 0;

	for ( line = 0; line < m_getXflowTableTableAction.nbLine(); ++line )
	{
		USHORT tableNature;
		m_getXflowTableTableAction.getValue(m_xflowTableNatureColumnIndex, line, tableNature);

		if ( tableNature == searchedNature ) return line;
	}

	return line; // == m_getXflowTableTableAction.nbLine()
}

long DevIOIENapbusActionDiscovery::findXflowVariable(const std::string & searchedName) const
{
	long line = 0;

	for ( line = 0; line < m_getXflowVariableTableAction.nbLine(); ++line )
	{
		std::string varName;
		m_getXflowVariableTableAction.getValue(m_xflowVariableNameColumnIndex, line, varName);

		if ( varName == searchedName ) return line;
	}

	return line; // == m_getXflowVariableTableAction.nbLine()
}

VOID DevIOIENapbusActionDiscovery::parseTbcTables(const DevIOIENapbusEquipment & equipment)
{
	discoverTbcAnalogInput(equipment);
	discoverTbcAnalogOutput(equipment);
	discoverTbcDigitalInput(equipment);
	discoverTbcDigitalOutput(equipment);

	if ( DevIOIENapbusInterface::global()
			.parameters[ DevIOIENapbusInterface::ParamDiscoveryItemHistoricalDataCreate ]
			.in( (PCSTR) m_discoveryRequest->achDiscoveryArguments )
			.isSet() )
	{
		// Créer les données correspondant aux liens
		discoverTbcHistoricals(equipment, DiscoverHistoricalData);
		discoverTbcUnsolicitedHistorical(equipment, DiscoverHistoricalData);
	}

	// Créer les fichiers historiques et les liens
	discoverTbcHistoricals(equipment, DiscoverHistoricalLink);
	discoverTbcUnsolicitedHistorical(equipment, DiscoverHistoricalLink);
}

VOID DevIOIENapbusActionDiscovery::discoverTbcAnalogInput(const DevIOIENapbusEquipment & equipment)
{
	for ( long line = 1; line < m_getTbcAnalogInputTableAction.nbLine(); ++line )
	{
		std::string varName;
		m_getTbcAnalogInputTableAction.getValue(m_tbcAnalogInputNameColumnIndex, line, varName);

		if ( varName.empty() ) continue;

		BYTE varUnit;
		m_getTbcAnalogInputTableAction.getValue(m_tbcAnalogInputUnitColumnIndex, line, varUnit);

		double varMin;
		m_getTbcAnalogInputTableAction.getValue(m_tbcAnalogInputMinColumnIndex, line, varMin);

		std::ostringstream paramMin;
		paramMin << varMin;

		double varMax;
		m_getTbcAnalogInputTableAction.getValue(m_tbcAnalogInputMaxColumnIndex, line, varMax);

		std::ostringstream paramMax;
		paramMax << varMax;

		m_discoveredEquipment->addRealTimeData(equipment,
			DEVIO_INPUT,
			_("ANALOG_INPUT_VARIABLES_"),
			DEVIO_NO_FLAG, //varName,
			DevIOIENapbusDiscoveredOtherParameter( varName),
			DevIOIENapbusDiscoveredOtherParameter( analogUnit(varUnit) ),
			DevIOIENapbusDiscoveredOtherParameter( paramMin.str() ),
			DevIOIENapbusDiscoveredOtherParameter( paramMax.str() ),
			m_tbcAnalogInputTableIndex,
			line,
			m_tbcAnalogInputValueColumnIndex,
			DevIOIENapbusPduValue::TypeRBCD,
			false,
			false,
			DevIOIENapbusDevioType(DEVIO_DATA_DOUBLE),
			m_variableListNames,
			varName);

		BYTE varLevel;
		m_getTbcAnalogInputTableAction.getValue(m_tbcAnalogInputLevelColumnIndex, line, varLevel);

		if ( varLevel != 0 )
		{
			m_discoveredEquipment->addRealTimeData(equipment,
				DEVIO_INPUT,
				_("ANALOG_INPUT_ALARMS_"),
				DEVIO_FLAG_ALARM,
				DevIOIENapbusDiscoveredOtherParameter( varName ),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				m_tbcAnalogInputTableIndex,
				line,
				m_tbcAnalogInputAlarmColumnIndex,
				DevIOIENapbusPduValue::TypeByte,
				false,
				true,
				DevIOIENapbusDevioType(DEVIO_DATA_BOOL),
				m_alarmListNames,
				varName);
		}
	}
}

VOID DevIOIENapbusActionDiscovery::discoverTbcAnalogOutput(const DevIOIENapbusEquipment & equipment)
{
	for ( long line = 1; line < m_getTbcAnalogOutputTableAction.nbLine(); ++line )
	{
		std::string varName;
		m_getTbcAnalogOutputTableAction.getValue(m_tbcAnalogOutputNameColumnIndex, line, varName);

		if ( varName.empty() ) continue;

		m_discoveredEquipment->addRealTimeData(equipment,
			DEVIO_OUTPUT,
			_("ANALOG_OUTPUT_VARIABLES_"),
			DEVIO_NO_FLAG, //varName,
			DevIOIENapbusDiscoveredOtherParameter( varName ),
			DevIOIENapbusDiscoveredOtherParameter(),
			DevIOIENapbusDiscoveredOtherParameter(),
			DevIOIENapbusDiscoveredOtherParameter(),
			m_tbcAnalogOutputTableIndex,
			line,
			m_tbcAnalogOutputValueColumnIndex,
			DevIOIENapbusPduValue::TypeRBCD,
			false,
			false,
			DevIOIENapbusDevioType(DEVIO_DATA_DOUBLE),
			m_variableListNames,
			varName);

		BYTE varLevel;
		m_getTbcAnalogOutputTableAction.getValue(m_tbcAnalogOutputLevelColumnIndex, line, varLevel);

		if ( varLevel != 0 )
		{
			m_discoveredEquipment->addRealTimeData(equipment,
				DEVIO_INPUT,
				_("ANALOG_OUTPUT_ALARMS_"),
				DEVIO_FLAG_ALARM, //varName + "_ALM",
				DevIOIENapbusDiscoveredOtherParameter( varName ),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				m_tbcAnalogOutputTableIndex,
				line,
				m_tbcAnalogOutputAlarmColumnIndex,
				DevIOIENapbusPduValue::TypeByte,
				false,
				true,
				DevIOIENapbusDevioType(DEVIO_DATA_BOOL),
				m_alarmListNames,
				varName);
		}
	}
}

VOID DevIOIENapbusActionDiscovery::discoverTbcDigitalInput(const DevIOIENapbusEquipment & equipment)
{
	for ( long line = 1; line < m_getTbcDigitalInputTableAction.nbLine(); ++line )
	{
		std::string varName;
		m_getTbcDigitalInputTableAction.getValue(m_tbcDigitalInputNameColumnIndex, line, varName);

		if ( varName.empty() ) continue;

		BYTE varType;
		m_getTbcDigitalInputTableAction.getValue(m_tbcDigitalInputTypeColumnIndex, line, varType);

		if ( varType & m_tbcDigitalInputTypeState )
		{
			BYTE varUnit;
			m_getTbcDigitalInputTableAction.getValue(m_tbcDigitalInputUnitColumnIndex, line, varUnit);

			m_discoveredEquipment->addRealTimeData(equipment,
				DEVIO_INPUT,
				_("DIGITAL_INPUT_VARIABLES_"),
				DEVIO_NO_FLAG, //varName,
				DevIOIENapbusDiscoveredOtherParameter( varName ),
				DevIOIENapbusDiscoveredOtherParameter( digitalUnit(varUnit) ),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				m_tbcDigitalInputTableIndex,
				line,
				m_tbcDigitalInputValueColumnIndex,
				DevIOIENapbusPduValue::TypeByte,
				varUnit & 1, // true si varUnit est impaire
				false,
				DevIOIENapbusDevioType(DEVIO_DATA_BOOL),
				m_variableListNames,
				varName);
		}

		if ( varType & m_tbcDigitalInputTypeTime )
		{
			m_discoveredEquipment->addRealTimeData(equipment,
				DEVIO_INPUT,
				_("DIGITAL_INPUT_CPT_TPS_"),
				DEVIO_NO_FLAG, //varName + "_TPS",
				DevIOIENapbusDiscoveredOtherParameter(varName + "_TPS" ),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				m_tbcDigitalInputTableIndex,
				line,
				m_tbcDigitalInputCptTpsColumnIndex,
				DevIOIENapbusPduValue::TypeRBCD,
				false,
				false,
				DevIOIENapbusDevioType(DEVIO_DATA_DOUBLE),
				m_variableListNames,
				varName + "_TPS");
		}

		if ( varType & m_tbcDigitalInputTypePulse )
		{
			m_discoveredEquipment->addRealTimeData(equipment,
				DEVIO_INPUT,
				_("DIGITAL_INPUT_CPT_IMP_"),
				DEVIO_NO_FLAG, //varName + "_IMP",
				DevIOIENapbusDiscoveredOtherParameter( varName + "_IMP" ),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				m_tbcDigitalInputTableIndex,
				line,
				m_tbcDigitalInputCptImpColumnIndex,
				DevIOIENapbusPduValue::TypeRBCD,
				false,
				false,
				DevIOIENapbusDevioType(DEVIO_DATA_DOUBLE),
				m_variableListNames,
				varName + "_IMP");
		}

		BYTE varLevel;
		m_getTbcDigitalInputTableAction.getValue(m_tbcDigitalInputLevelColumnIndex, line, varLevel);

		if ( varLevel != 0 )
		{
			m_discoveredEquipment->addRealTimeData(equipment,
				DEVIO_INPUT,
				_("DIGITAL_INPUT_ALARMS_"),
				DEVIO_FLAG_ALARM, //varName + "_ALM",
				DevIOIENapbusDiscoveredOtherParameter(varName),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				m_tbcDigitalInputTableIndex,
				line,
				m_tbcDigitalInputAlarmColumnIndex,
				DevIOIENapbusPduValue::TypeByte,
				false,
				true,
				DevIOIENapbusDevioType(DEVIO_DATA_BOOL),
				m_alarmListNames,
				varName);
		}
	}
}

VOID DevIOIENapbusActionDiscovery::discoverTbcDigitalOutput(const DevIOIENapbusEquipment & equipment)
{
	for ( long line = 1; line < m_getTbcDigitalOutputTableAction.nbLine(); ++line )
	{
		std::string varName;
		m_getTbcDigitalOutputTableAction.getValue(m_tbcDigitalOutputNameColumnIndex, line, varName);

		if ( varName.empty() ) continue;

		m_discoveredEquipment->addRealTimeData(equipment,
			DEVIO_OUTPUT,
			_("DIGITAL_OUTPUT_VARIABLES_"),
			DEVIO_NO_FLAG, //varName,
			DevIOIENapbusDiscoveredOtherParameter( varName ),
			DevIOIENapbusDiscoveredOtherParameter(),
			DevIOIENapbusDiscoveredOtherParameter(),
			DevIOIENapbusDiscoveredOtherParameter(),
			m_tbcDigitalOutputTableIndex,
			line,
			m_tbcDigitalOutputValueColumnIndex,
			DevIOIENapbusPduValue::TypeByte,
			false,
			false,
			DevIOIENapbusDevioType(DEVIO_DATA_BOOL),
			m_variableListNames,
			varName);

		BYTE varLevel;
		m_getTbcDigitalOutputTableAction.getValue(m_tbcDigitalOutputLevelColumnIndex, line, varLevel);

		if ( varLevel != 0 )
		{
			m_discoveredEquipment->addRealTimeData(equipment,
				DEVIO_INPUT,
				_("DIGITAL_OUTPUT_ALARMS_"),
				DEVIO_FLAG_ALARM, //varName + "_ALM",
				DevIOIENapbusDiscoveredOtherParameter( varName ),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				DevIOIENapbusDiscoveredOtherParameter(),
				m_tbcDigitalOutputTableIndex,
				line,
				m_tbcDigitalOutputAlarmColumnIndex,
				DevIOIENapbusPduValue::TypeByte,
				false,
				true,
				DevIOIENapbusDevioType(DEVIO_DATA_BOOL),
				m_alarmListNames,
				varName);
		}
	}
}

VOID DevIOIENapbusActionDiscovery::discoverTbcHistoricals(const DevIOIENapbusEquipment & equipment,
	DiscoverHistoricalLinkMode discoverHistoricalLinkMode)
{
	for ( long fileLine = 0; fileLine < m_getTbcFileTableAction.nbLine(); ++fileLine )
	{
		USHORT maxRecord;
		m_getTbcFileTableAction.getValue(m_tbcFileMaxRecordColumnIndex, fileLine, maxRecord);

		if ( maxRecord == 0 ) continue;

		std::string fileName;

		BYTE type;
		m_getTbcFileTableAction.getValue(m_tbcFileTypeColumnIndex, fileLine, type);

		switch ( type )
		{
			case m_tbcFileTypeDetailed:		fileName = _("Detailed"); break;
			case m_tbcFileTypeSynthesis:	fileName = _("Synthesis"); break;
			default: continue;
		}

		if ( discoverHistoricalLinkMode == DiscoverHistoricalLink )
		{
			DevIOParameters & parameters = DevIOIENapbusInterface::global().parameters;

			// Créer le fichier historique
			m_discoveredEquipment->addHistorical(fileName,
				fileLine,
				std::string()
					+ parameters[ DevIOIENapbusInterface::ParamHistoTimeIndex ].key + " 0"
					+ " " + parameters[ DevIOIENapbusInterface::ParamHistoOffsetInByte ].key);
		}

		// Créer les liens ou les données correspondant aux liens
		discoverTbcHistoricalLink(equipment, discoverHistoricalLinkMode, fileLine);
	}
}

VOID DevIOIENapbusActionDiscovery::discoverTbcHistoricalLink(const DevIOIENapbusEquipment & equipment,
	DiscoverHistoricalLinkMode discoverHistoricalLinkMode,
	long fileLine)
{
	bool bIhdc = DevIOIENapbusInterface::global()
					.parameters[ DevIOIENapbusInterface::ParamDiscoveryItemHistoricalDataCreate ]
					.in( (PCSTR) m_discoveryRequest->achDiscoveryArguments )
					.isSet();

	const DevIOIENapbusRecordStruct & tbcFileStruct = m_tbcFileStructs[static_cast<BYTE>(fileLine)];

	for (	DevIOIENapbusRecordStruct::const_iterator it = tbcFileStruct.begin();
			it != tbcFileStruct.end();
			++it )
	{
		if ( it->logicalDataName().empty() ) continue;

		std::string historicalVariableName = (bIhdc ? "H_" : "") + it->logicalDataName();

		if ( discoverHistoricalLinkMode == DiscoverHistoricalData )
		{
			DevIOIENapbusPduValue::PhysicalDataType physicalDataType
				= static_cast<DevIOIENapbusPduValue::PhysicalDataType>( it->storageType() );

			DevIOIENapbusDevioType devioType;
			if ( !DevIOIENapbusPduValue::deduceDevioTypeFromPhysicalType(devioType, physicalDataType) )
				continue;

			m_discoveredEquipment->addHistoricalData(equipment,
				_("HISTORICAL_"),
				bIhdc ?  DEVIO_FLAG_HISTORICAL+DEVIO_NO_FLAG : DEVIO_NO_FLAG,
				DevIOIENapbusDiscoveredOtherParameter(it->logicalDataName()),
				DevIOIENapbusDiscoveredOtherParameter(),
				it->logicalDataName(),
				m_noValueColumn,
				false,
				devioType,
				bIhdc ? m_historicalListNames : m_variableListNames,
				it->logicalDataName());
		}
		else
		{
			m_discoveredEquipment->addHistoricalLink(
				bIhdc ?  DEVIO_FLAG_HISTORICAL+DEVIO_NO_FLAG : DEVIO_NO_FLAG,
				DevIOIENapbusDiscoveredOtherParameter(it->logicalDataName()),
				it->logicalDataName(),
				m_noValueColumn,
				false,
				bIhdc ? m_historicalListNames : m_variableListNames,
				it->logicalDataName());
		}
	}
}

VOID DevIOIENapbusActionDiscovery::discoverTbcUnsolicitedHistorical(const DevIOIENapbusEquipment & equipment,
	DiscoverHistoricalLinkMode discoverHistoricalLinkMode)
{
	if ( discoverHistoricalLinkMode == DiscoverHistoricalLink )
	{
		DevIOParameters & parameters = DevIOIENapbusInterface::global().parameters;

		// Créer le fichier historique
		m_discoveredEquipment->addHistorical( _("Alarms"), m_UnsolicitedAlarmHistoAddress );
	}

	// Créer les liens ou les données correspondant aux liens
	discoverTbcUnsolicitedHistoricalLink(equipment,
		discoverHistoricalLinkMode,
		m_getTbcAnalogInputTableAction,
		m_tbcAnalogInputNameColumnIndex,
		m_tbcAnalogInputLevelColumnIndex,
		'A');

	discoverTbcUnsolicitedHistoricalLink(equipment,
		discoverHistoricalLinkMode,
		m_getTbcAnalogOutputTableAction,
		m_tbcAnalogOutputNameColumnIndex,
		m_tbcAnalogOutputLevelColumnIndex,
		'X');

	discoverTbcUnsolicitedHistoricalLink(equipment,
		discoverHistoricalLinkMode,
		m_getTbcDigitalInputTableAction,
		m_tbcDigitalInputNameColumnIndex,
		m_tbcDigitalInputLevelColumnIndex,
		'L');

	discoverTbcUnsolicitedHistoricalLink(equipment,
		discoverHistoricalLinkMode,
		m_getTbcDigitalOutputTableAction,
		m_tbcDigitalOutputNameColumnIndex,
		m_tbcDigitalOutputLevelColumnIndex,
		'T');
}

VOID DevIOIENapbusActionDiscovery::discoverTbcUnsolicitedHistoricalLink(
	const DevIOIENapbusEquipment & equipment,
	DiscoverHistoricalLinkMode discoverHistoricalLinkMode,
	DevIOIENapbusActionGetTableData & actionGetTableData,
	long nameColumnIndex,
	long levelColumnIndex,
	char alarmType)
{
	bool bIhdc = DevIOIENapbusInterface::global()
					.parameters[ DevIOIENapbusInterface::ParamDiscoveryItemHistoricalDataCreate ]
					.in( (PCSTR) m_discoveryRequest->achDiscoveryArguments )
					.isSet();

	for ( long line = 1; line < actionGetTableData.nbLine(); ++line )
	{
		std::string varName;
		actionGetTableData.getValue(nameColumnIndex, line, varName);

		if ( varName.empty() ) continue;

		BYTE varLevel;
		actionGetTableData.getValue(levelColumnIndex, line, varLevel);

		if ( varLevel != 0 )
		{

			if ( discoverHistoricalLinkMode == DiscoverHistoricalData )
			{
				m_discoveredEquipment->addUnsolicitedHistoricalData(equipment,
					_("HISTORICAL_"),
					bIhdc ?  DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM : DEVIO_FLAG_ALARM,
					DevIOIENapbusDiscoveredOtherParameter( varName ),
					alarmType,
					line,
					DevIOIENapbusDevioType(DEVIO_DATA_BOOL),
					bIhdc ? m_historicalListNames : m_alarmListNames,
					varName);
			}
			else
			{
				m_discoveredEquipment->addUnsolicitedHistoricalLink(
					bIhdc ?  DEVIO_FLAG_HISTORICAL+DEVIO_FLAG_ALARM : DEVIO_FLAG_ALARM,
					DevIOIENapbusDiscoveredOtherParameter(varName),
					alarmType,
					line,
					bIhdc ? m_historicalListNames : m_variableListNames,
					varName);
			}
		}
	}
}

std::string DevIOIENapbusActionDiscovery::analogUnit(BYTE unitIndex) const
{
	if ( unitIndex >= m_getTbcAnalogUnitTableAction.nbLine() ) return "";

	std::string unitName;
	m_getTbcAnalogUnitTableAction.getValue(m_tbcDigitalUnitNameColumnIndex, unitIndex, unitName);

	return unitName;
}

std::string DevIOIENapbusActionDiscovery::digitalUnit(BYTE falseUnitIndex) const
{
	BYTE trueUnitIndex = (falseUnitIndex & 1 ? falseUnitIndex - 1 : falseUnitIndex + 1 );

	if ( falseUnitIndex >= m_getTbcDigitalUnitTableAction.nbLine() ) return "";
	if ( trueUnitIndex >= m_getTbcDigitalUnitTableAction.nbLine() ) return "";

	std::string falseUnitName;
	m_getTbcDigitalUnitTableAction.getValue(m_tbcDigitalUnitNameColumnIndex, falseUnitIndex, falseUnitName);

	std::string trueUnitName;
	m_getTbcDigitalUnitTableAction.getValue(m_tbcDigitalUnitNameColumnIndex, trueUnitIndex, trueUnitName);

	return falseUnitName + "/" + trueUnitName;
}

VOID DevIOIENapbusActionDiscovery::setState(USHORT usState)
{
	m_discoveredEquipment->setState(usState);
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusDiscoveredObject
//-----------------------------------------------------------------------------
DevIOIENapbusDiscoveredObject::DevIOIENapbusDiscoveredObject(const std::string & name)
	: m_name(name)
	, m_doStop(true)
	, m_usState(DEVIO_OK)
{
}

DevIOIENapbusDiscoveredObject::~DevIOIENapbusDiscoveredObject()
{
	if ( m_doStop ) DevIOStopDiscovery( m_handle, m_usState, 0 );
}

VOID DevIOIENapbusDiscoveredObject::setState(USHORT usState)
{
	m_usState = usState;
}

DEVIO_DISCOVERY_OBJECT_HANDLE DevIOIENapbusDiscoveredObject::handle() const
{
	return m_handle;
}

const std::string & DevIOIENapbusDiscoveredObject::name() const
{
	return m_name;
}

bool DevIOIENapbusDiscoveredObject::containSpace(std::string text)
{
	for ( std::string::const_iterator it = text.begin(); it != text.end(); ++it )
	{
		if ( isspace(*it) ) return true;
	}

	return false;
}

std::string DevIOIENapbusDiscoveredObject::fullHistoricalAddress(const std::string & address, long valueColumn, bool isAlarm, unsigned short op)
{
	char * optionalQuote = containSpace(address) ? "\"" : "";

	std::ostringstream fullAddress;
	fullAddress	<< DevIOIENapbusInterface::global()
					.parameters[ DevIOIENapbusInterface::ParamHistoValueName ].key
				<< " "
				<< optionalQuote
				<< address
				<< optionalQuote;

	if (op != DevIOIENapbusActionDiscovery::m_noValueOperation)
	{
		fullAddress	<< " "
					<< DevIOIENapbusInterface::global()
						.parameters[ DevIOIENapbusInterface::ParamHistoValueOp ].key
					<< " "
					<< op;
	}

	if ( valueColumn != DevIOIENapbusActionDiscovery::m_noValueColumn )
	{
		fullAddress	<< " "
					<< DevIOIENapbusInterface::global()
						.parameters[ DevIOIENapbusInterface::ParamHistoValueIndex ].key
					<< " "
					<< valueColumn;
	}

	if ( isAlarm )
	{
		fullAddress	<< " "
					<< DevIOIENapbusInterface::global()
						.parameters[ DevIOIENapbusInterface::ParamConvertAlarm ].key;
	}

	return fullAddress.str();
}

std::string DevIOIENapbusDiscoveredObject::fullUnsolicitedHistoricalAddress(char alarmType, long numVoie)
{
	std::ostringstream fullAddress;
	fullAddress	<< DevIOIENapbusInterface::global()
					.parameters[ DevIOIENapbusInterface::ParamUnsolicitedAlarmType ].key
				<< " "
				<< alarmType
				<< " "
				<< DevIOIENapbusInterface::global()
					.parameters[ DevIOIENapbusInterface::ParamUnsolicitedAlarmNature ].key
				<< " "
				<< numVoie
				<< " "
				<< DevIOIENapbusInterface::global()
					.parameters[ DevIOIENapbusInterface::ParamConvertAlarm ].key;

	return fullAddress.str();
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusDiscoveredEquipment
//-----------------------------------------------------------------------------
DevIOIENapbusDiscoveredEquipment::DevIOIENapbusDiscoveredEquipment(
	DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest
	)
	: DevIOIENapbusDiscoveredObject( (PCSTR) discoveryRequest->sHeader.sPassport.sId.aucName )
	, m_discoveryRequest(discoveryRequest)
{
	m_discoveredPlanning = PDiscoveredPlanning( new DevIOIENapbusDiscoveredPlanning(*this) );
	m_discoveredTime = PDiscoveredTime( new DevIOIENapbusDiscoveredTime(*this) );
}

DevIOIENapbusDiscoveredEquipment::~DevIOIENapbusDiscoveredEquipment()
{
	_DEVIO_EQUIPMENT sEquipment;
	memset( &sEquipment, 0, sizeof(sEquipment) );

	memcpy( sEquipment.aucAddress, m_discoveryRequest->aucEquipmentAddress, DEVIO_LEN_ADDRESS_EQUIPMENT + 1 );
	memcpy( sEquipment.aucParameters, m_discoveryRequest->aucEquipmentParameters, DEVIO_LEN_PARAMETERS + 1 );

	_DEVIO_PSTRUCT pstruct;
	pstruct.psEquipment = &sEquipment;

	DevIOStartDiscovery( m_discoveryRequest.data(),
		DEVIO_EQUIPMENT,
		pstruct,
		0,
		0,
		& m_handle ,DEVIO_NO_FLAG);
}

VOID DevIOIENapbusDiscoveredEquipment::addRealTimeData(const DevIOIENapbusEquipment & equipment,
	e_DEVIO_IOType ioType,
	const std::string & blocPrefix,
	const ULONG ulInfoFlags,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	const DevIOIENapbusDiscoveredOtherParameter & unit,
	const DevIOIENapbusDiscoveredOtherParameter & min,
	const DevIOIENapbusDiscoveredOtherParameter & max,
	long table,
	long line,
	long column,
	DevIOIENapbusPduValue::PhysicalDataType physicalDataType,
	bool booleanInverse,
	bool isAlarm,
	const DevIOIENapbusDevioType & devioType,
	DevIOIENapbusActionDiscovery::ListNames & listNames,
	const std::string & name)
{
	// Calculer la chaine d'adresse du bloc
	std::ostringstream blocAddress;
	blocAddress	<< DevIOIENapbusInterface::global()
					.parameters[ DevIOIENapbusInterface::ParamDataTableIndex ].key
				<< " "
				<< table
				<< " "
				<< DevIOIENapbusInterface::global()
					.parameters[ DevIOIENapbusInterface::ParamDataColumnIndex ].key
				<< " "
				<< column;

	// Calculer la chaine de parametres du bloc
	std::ostringstream blocParameters;
	blocParameters	<< DevIOIENapbusInterface::global()
						.parameters[ DevIOIENapbusInterface::ParamDataColumnType ].key
					<< " "
					<< physicalDataType;

	if ( ioType == DEVIO_OUTPUT || ioType == DEVIO_INPUT_OUTPUT )
	{
		blocParameters << " -SINGLEWRITE";
	}

	if ( isAlarm )
	{
		blocParameters	<< " "
						<< DevIOIENapbusInterface::global()
							.parameters[ DevIOIENapbusInterface::ParamConvertAlarm ].key;
	}

	// Calculer la chaine d'adresse de la donnée
	std::ostringstream dataAddress;
	dataAddress	<< DevIOIENapbusInterface::global()
					.parameters[ DevIOIENapbusInterface::ParamDataLineIndex ].key
				<< " "
				<< line;

	addData(equipment,
		ioType,
		blocPrefix,
		true,
		ulInfoFlags,
		description,
		unit,
		min,
		max,
		blocAddress.str(),
		blocParameters.str(),
		dataAddress.str(),
		physicalDataType,
		booleanInverse,
		devioType,
		listNames,
		name);
}

VOID DevIOIENapbusDiscoveredEquipment::addHistoricalData(const DevIOIENapbusEquipment & equipment,
	const std::string & blocPrefix,
	const ULONG ulInfoFlags,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	const DevIOIENapbusDiscoveredOtherParameter & unit,
	const std::string & address,
	long valueColumn,
	bool isAlarm,
	const DevIOIENapbusDevioType & devioType,
	DevIOIENapbusActionDiscovery::ListNames & listNames,
	const std::string & name,
	unsigned short valueOp)
{
	addData(equipment,
		DEVIO_INPUT,
		blocPrefix,
		false,
		ulInfoFlags,
		description,
		unit,
		DevIOIENapbusDiscoveredOtherParameter(),
		DevIOIENapbusDiscoveredOtherParameter(),
		"NO_ADDRESS_NEEDED",
		"",
		fullHistoricalAddress(address, valueColumn, isAlarm, valueOp),
		DevIOIENapbusPduValue::TypeBoolean, // Non utilisé
		FALSE,
		devioType,
		listNames,
		name,
		valueOp);
}

VOID DevIOIENapbusDiscoveredEquipment::addUnsolicitedHistoricalData(const DevIOIENapbusEquipment & equipment,
	const std::string & blocPrefix,
	const ULONG ulInfoFlags,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	char alarmType,
	long numVoie,
	const DevIOIENapbusDevioType & devioType,
	DevIOIENapbusActionDiscovery::ListNames & listNames,
	const std::string & name)
{
	addData(equipment,
		DEVIO_INPUT,
		blocPrefix,
		false,
		ulInfoFlags,
		DevIOIENapbusDiscoveredOtherParameter(description),
		DevIOIENapbusDiscoveredOtherParameter(),
		DevIOIENapbusDiscoveredOtherParameter(),
		DevIOIENapbusDiscoveredOtherParameter(),
		"NO_ADDRESS_NEEDED",
		"",
		fullUnsolicitedHistoricalAddress(alarmType, numVoie),
		DevIOIENapbusPduValue::TypeBoolean, // Non utilisé
		FALSE,
		devioType,
		listNames,
		name);
}

VOID DevIOIENapbusDiscoveredEquipment::addData(const DevIOIENapbusEquipment & equipment,
	e_DEVIO_IOType ioType,
	const std::string & blocPrefix,
	bool checkFullness,
	const ULONG ulInfoFlags,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	const DevIOIENapbusDiscoveredOtherParameter & unit,
	const DevIOIENapbusDiscoveredOtherParameter & min,
	const DevIOIENapbusDiscoveredOtherParameter & max,
	const std::string & blocAddress,
	const std::string & blocParameters,
	const std::string & dataAddress,
	DevIOIENapbusPduValue::PhysicalDataType physicalDataType,
	BOOL booleanInverse,
	const DevIOIENapbusDevioType & devioType,
	DevIOIENapbusActionDiscovery::ListNames & listNames,
	const std::string &name,
	unsigned short op)
{
	// Si la donnée existe déja, on ne fait rien
	DevIOIENapbusActionDiscovery::ListNames::const_iterator listNameIt;
	if ( (listNameIt = listNames.find(name)) != listNames.end() && listNameIt->second.find(op) != listNameIt->second.end()) return;

	DevIOIENapbusDiscoveredBloc::CompatibilityId blocCompatibilityId(ioType,
		blocPrefix,
		blocAddress,
		blocParameters);

	DiscoveredBlocs & compatibleBlocs = m_discoveredBlocLists[blocCompatibilityId];

	if (compatibleBlocs.empty() ||
		checkFullness && compatibleBlocs.back()->isFull(equipment, physicalDataType) )
	{
		// Si le bloc n'existe pas, ou s'il est plein, on en crée un nouveau

		// Construire le nouveau bloc
		compatibleBlocs.push_back(PDiscoveredBloc( new DevIOIENapbusDiscoveredBloc(
			*this,
			equipment,
			blocCompatibilityId,
			++m_blocIndexes[blocPrefix] )));
	}

	// Ajouter la donnée au bloc
	compatibleBlocs.back()->addData(equipment,
		ulInfoFlags,
		description,
		unit,
		min,
		max,
		dataAddress,
		physicalDataType,
		booleanInverse,
		devioType,
		listNames,
		name,
		op);
}

VOID DevIOIENapbusDiscoveredEquipment::addHistorical(
	const std::string & name,
	long line,
	const std::string & parameters)
{
	// Calculer la chaine d'adresse du fichier historique
	std::ostringstream address;
	address	<< line;

	addHistorical(name, address.str(), parameters);
}

VOID DevIOIENapbusDiscoveredEquipment::addHistorical(
	const std::string & name,
	const std::string & address,
	const std::string & parameters)
{
	// Construire le nouveau fichier historique

	m_discoveredHistoricals.push_back(PDiscoveredHistorical( new DevIOIENapbusDiscoveredHistorical(
		*this,
		name,
		address,
		parameters )));
}

VOID DevIOIENapbusDiscoveredEquipment::addHistoricalLink(
	const ULONG ulInfoFlags,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	const std::string & address,
	long valueColumn,
	bool isAlarm,
	const DevIOIENapbusActionDiscovery::ListNames & listNames,
	const std::string & name,
	unsigned short valueOp)
{
	m_discoveredHistoricals.back()->addHistoricalLink(ulInfoFlags,description, address, valueColumn, isAlarm, listNames, name, valueOp);
}

VOID DevIOIENapbusDiscoveredEquipment::addUnsolicitedHistoricalLink(
	const ULONG ulInfoFlags,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	char alarmType,
	long numVoie,
	const DevIOIENapbusActionDiscovery::ListNames & listNames,
	const std::string & name)
{
	m_discoveredHistoricals.back()->addUnsolicitedHistoricalLink(ulInfoFlags, description, alarmType, numVoie, listNames, name);
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusDiscoveredPlanning
//-----------------------------------------------------------------------------
DevIOIENapbusDiscoveredPlanning::DevIOIENapbusDiscoveredPlanning(const DevIOIENapbusDiscoveredEquipment & discoveredEquipment)
	: DevIOIENapbusDiscoveredObject( _("Planning") )
	, m_discoveredEquipment(discoveredEquipment)
{
}

DevIOIENapbusDiscoveredPlanning::~DevIOIENapbusDiscoveredPlanning()
{
	// Début de découverte du fichier planning
	_DEVIO_FILE_DATA sFile;
	memset( &sFile, 0, sizeof(sFile) );

	sFile.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	m_name.copy( (PSZ) sFile.sHeader.aucName, DEVIO_LEN_OBJECT_NAME );
	strcpy( (PSZ) sFile.sHeaderIO.aucAddress, "PLANNING" );

	_DEVIO_PSTRUCT pstruct;
	pstruct.psFile = &sFile;

	DevIOStartDiscovery( m_discoveredEquipment.handle(),
		DEVIO_DATA_FILE,
		pstruct,
		0,
		0,
		& m_handle ,DEVIO_NO_FLAG);
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusDiscoveredTime
//-----------------------------------------------------------------------------
DevIOIENapbusDiscoveredTime::DevIOIENapbusDiscoveredTime(const DevIOIENapbusDiscoveredEquipment & discoveredEquipment)
	: DevIOIENapbusDiscoveredObject( _("Time") )
	, m_discoveredEquipment(discoveredEquipment)
{
}

DevIOIENapbusDiscoveredTime::~DevIOIENapbusDiscoveredTime()
{
	// Début de découverte de l'heure équipement
	_DEVIO_DAY_TIME_DATA sDayTime;
	memset( &sDayTime, 0, sizeof(sDayTime) );

	sDayTime.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
	m_name.copy( (PSZ) sDayTime.sHeader.aucName, DEVIO_LEN_OBJECT_NAME );
	strcpy((PSZ)sDayTime.aucYearAddress, "yy");
	strcpy((PSZ)sDayTime.aucMonthAddress, "mo");
	strcpy((PSZ)sDayTime.aucDayAddress, "dd");
	strcpy((PSZ)sDayTime.aucHourAddress, "hh");
	strcpy((PSZ)sDayTime.aucMinuteAddress, "mi");
	strcpy((PSZ)sDayTime.aucSecondAddress, "ss");
	strcpy((PSZ)sDayTime.aucNumDayInWeek, "wd");
	strcpy((PSZ)sDayTime.aucNumWeekAddress, "wn");

	_DEVIO_PSTRUCT pstruct;
	pstruct.psDayTime = &sDayTime;

	DevIOStartDiscovery( m_discoveredEquipment.handle(),
		DEVIO_DATA_DAY_TIME,
		pstruct,
		0,
		0,
		& m_handle ,DEVIO_NO_FLAG);
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusDiscoveredBloc::CompatibilityId
//-----------------------------------------------------------------------------
DevIOIENapbusDiscoveredBloc::CompatibilityId::CompatibilityId(e_DEVIO_IOType aIoType,
	const std::string & aBlocPrefix,
	const std::string & aAddress,
	const std::string & aParameters)
	: ioType(aIoType)
	, blocPrefix(aBlocPrefix)
	, address(aAddress)
	, parameters(aParameters)
{
}

bool DevIOIENapbusDiscoveredBloc::CompatibilityId::operator<(const CompatibilityId & rhs) const
{
	if ( blocPrefix < rhs.blocPrefix ) return true;
	if ( blocPrefix > rhs.blocPrefix ) return false;
	if ( ioType < rhs.ioType ) return true;
	if ( ioType > rhs.ioType ) return false;
	if ( address < rhs.address ) return true;
	if ( address > rhs.address ) return false;
	if ( parameters < rhs.parameters ) return true;
	return false;
}

bool DevIOIENapbusDiscoveredBloc::CompatibilityId::operator==(const CompatibilityId & rhs) const
{
	return !(*this < rhs) && !(rhs < *this);
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusDiscoveredBloc
//-----------------------------------------------------------------------------
DevIOIENapbusDiscoveredBloc::DevIOIENapbusDiscoveredBloc(
	const DevIOIENapbusDiscoveredEquipment & discoveredEquipment,
	const DevIOIENapbusEquipment & equipment,
	const CompatibilityId & compatibilityId,
	unsigned int index
	)
	: DevIOIENapbusDiscoveredObject( blocName(compatibilityId.blocPrefix, index) )
	, m_discoveredEquipment(discoveredEquipment)
	, m_compatibilityId(compatibilityId)
{
	// Calculer la longueur des trames
	m_readRequestFrameSize = equipment.modbusAdrFctAndBccSize
		+ DevIOIENapbusActionReadData::requestFrameFixedPartSize(equipment);
	m_readAnsFrameSize = equipment.modbusAdrFctAndBccSize
		+ DevIOIENapbusActionReadData::answerFrameFixedPartSize(equipment);

	if ( m_compatibilityId.ioType == DEVIO_OUTPUT || m_compatibilityId.ioType == DEVIO_INPUT_OUTPUT )
	{
		m_writeRequestFrameSize = equipment.modbusAdrFctAndBccSize
			+ DevIOIENapbusActionWriteData::requestFrameFixedPartSize(equipment);
	}
}

DevIOIENapbusDiscoveredBloc::~DevIOIENapbusDiscoveredBloc()
{
	// Début de découverte du bloc
	_DEVIO_BLOC sBloc;
	memset( &sBloc, 0, sizeof(sBloc) );

	sBloc.sHeaderIO.usIOType = m_compatibilityId.ioType == DEVIO_OUTPUT ? DEVIO_INPUT_OUTPUT : m_compatibilityId.ioType;
	PDEVIO_DISCOVERY_OTHERS_PARAMETERS psOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
	USHORT usNumberOfOthersParameters = 1;
	psOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
	psOthersParameters[0].pszValue = m_name.c_str();
	m_compatibilityId.address.copy( (PSZ) sBloc.sHeaderIO.aucAddress, DEVIO_LEN_ADDRESS );
	m_compatibilityId.parameters.copy( (PSZ) sBloc.sHeaderIO.aucParameters, DEVIO_LEN_OBJECT_PARAMETERS );

	if ( m_compatibilityId.address != "NO_ADDRESS_NEEDED" )
	{
		// Les blocs temps réels peuvent être scrutés périodiquement
		sBloc.sHeaderIO.ulPeriodicity = 1000;
	}

	_DEVIO_PSTRUCT pstruct;
	pstruct.psBloc = &sBloc;
	

	DevIOStartDiscovery( m_discoveredEquipment.handle(),
		DEVIO_BLOC,
		pstruct,
		usNumberOfOthersParameters,
		psOthersParameters,
		& m_handle ,DEVIO_NO_FLAG);

	delete psOthersParameters;
}

BOOL DevIOIENapbusDiscoveredBloc::isFull(const DevIOIENapbusEquipment & equipment,
	DevIOIENapbusPduValue::PhysicalDataType physicalDataType) const
{
	USHORT readRequestFrameSize = m_readRequestFrameSize;
	USHORT readAnswerFrameSize = m_readAnsFrameSize;
	USHORT writeRequestFrameSize = m_writeRequestFrameSize;

	updateFramesSize(equipment,
		physicalDataType,
		readRequestFrameSize,
		readAnswerFrameSize,
		writeRequestFrameSize);

	if ( readRequestFrameSize > DevIOIENapbusActionReadData::maxFrameSizeMargin(equipment) ) return TRUE;
	if ( readAnswerFrameSize > DevIOIENapbusActionReadData::maxFrameSizeMargin(equipment) ) return TRUE;

	if ( m_compatibilityId.ioType == DEVIO_OUTPUT || m_compatibilityId.ioType == DEVIO_INPUT_OUTPUT  )
	{
		if ( writeRequestFrameSize > DevIOIENapbusActionWriteData::maxFrameSizeMargin(equipment) ) return TRUE;
	}

	return FALSE;
}

VOID DevIOIENapbusDiscoveredBloc::addData(const DevIOIENapbusEquipment & equipment,
	const ULONG ulInfoFlags,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	const DevIOIENapbusDiscoveredOtherParameter & unit,
	const DevIOIENapbusDiscoveredOtherParameter & min,
	const DevIOIENapbusDiscoveredOtherParameter & max,
	const std::string & dataAddress,
	DevIOIENapbusPduValue::PhysicalDataType physicalDataType,
	BOOL booleanInverse,
	const DevIOIENapbusDevioType & devioType,
	DevIOIENapbusActionDiscovery::ListNames & listNames,
	const std::string &name,
	unsigned short op)
{
	// Calculer la longueur des trames
	updateFramesSize(equipment,
		physicalDataType,
		m_readRequestFrameSize,
		m_readAnsFrameSize,
		m_writeRequestFrameSize);

	// Construire la nouvelle donnée
	m_discoveredDatas.push_back(PDiscoveredData( new DevIOIENapbusDiscoveredData(
		*this,
		m_compatibilityId.ioType,
		ulInfoFlags,
		description,
		unit,
		min,
		max,
		dataAddress,
		booleanInverse,
		devioType )));

	// besoin de l'adresse de la donné temps réel ou IHDC pour le lien de l'historique
	listNames[name][op] = dataAddress;
}

std::string DevIOIENapbusDiscoveredBloc::blocName(const std::string & prefix, unsigned int index)
{
	std::ostringstream blocName;
	blocName << prefix << index;
	return blocName.str();
}

VOID DevIOIENapbusDiscoveredBloc::updateFramesSize(const DevIOIENapbusEquipment & equipment,
	DevIOIENapbusPduValue::PhysicalDataType physicalDataType,
	USHORT & readRequestFrameSize,
	USHORT & readAnswerFrameSize,
	USHORT & writeRequestFrameSize) const
{
	// Calculer la longueur des trames
	readRequestFrameSize += DevIOIENapbusActionReadData::requestFrameBlocPartSize(equipment);
	readAnswerFrameSize += DevIOIENapbusActionReadData::answerFrameBlocPartSize(equipment, physicalDataType);

	if ( m_compatibilityId.ioType == DEVIO_OUTPUT || m_compatibilityId.ioType == DEVIO_INPUT_OUTPUT  )
	{
		writeRequestFrameSize += DevIOIENapbusActionWriteData::requestFrameBlocPartSize(equipment, physicalDataType);
	}
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusDiscoveredData
//-----------------------------------------------------------------------------
DevIOIENapbusDiscoveredData::DevIOIENapbusDiscoveredData(
	const DevIOIENapbusDiscoveredBloc & discoveredBloc,
	e_DEVIO_IOType ioType,
	const ULONG ulInfoFlag,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	const DevIOIENapbusDiscoveredOtherParameter & unit,
	const DevIOIENapbusDiscoveredOtherParameter & min,
	const DevIOIENapbusDiscoveredOtherParameter & max,
	const std::string & address,
	BOOL booleanInverse,
	const DevIOIENapbusDevioType & devioType
	)
	: m_ulInfoFlag(ulInfoFlag)
	, m_discoveredBloc(discoveredBloc)
	, m_ioType(ioType)
	, m_description(description)
	, m_unit(unit)
	, m_min(min)
	, m_max(max)
	, m_address(address)
	, m_booleanInverse(booleanInverse)
	, m_devioType(devioType)
{
}

DevIOIENapbusDiscoveredData::~DevIOIENapbusDiscoveredData()
{
	_DEVIO_DATA sData;
	memset( &sData, 0, sizeof(sData) );

	sData.sHeaderIO.usIOType = m_ioType == DEVIO_OUTPUT ? DEVIO_INPUT_OUTPUT : m_ioType;
	m_address.copy( (PSZ) sData.sHeaderIO.aucAddress, DEVIO_LEN_ADDRESS );

	if ( m_booleanInverse )
	{
		std::string parameters = DevIOIENapbusInterface::global()
			.parameters[ DevIOIENapbusInterface::ParamDataBooleanInverse ].key;

		parameters.copy( (PSZ) sData.sHeaderIO.aucParameters, DEVIO_LEN_OBJECT_PARAMETERS );
	}
	
	if ( m_devioType.type == DEVIO_DATA_ARRAY )
	{
		sData.sElectricalValue.sBuffer.usObjectType = m_devioType.bufferType;
		sData.sElectricalValue.sBuffer.usLengthMax = m_devioType.bufferLengthMax;
	}

	_DEVIO_PSTRUCT pstruct;
	pstruct.psData = &sData;

	PDEVIO_DISCOVERY_OTHERS_PARAMETERS pOthersParameters = 0;
	USHORT othersParametersSize
		= (m_description.isDefined() ? 1 : 0)
		+ (m_unit.isDefined() ? 1 : 0)
		+ (m_min.isDefined() ? 1 : 0)
		+ (m_max.isDefined() ? 1 : 0);

	if ( othersParametersSize )
	{
		pOthersParameters = new DEVIO_DISCOVERY_OTHERS_PARAMETERS[othersParametersSize];
		size_t index = 0;

		if ( m_description.isDefined() )
		{
			pOthersParameters[index].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
			pOthersParameters[index].pszValue = m_description.c_str();
			++index;
		}

		if ( m_unit.isDefined() )
		{
			pOthersParameters[index].usID = DEVIO_ID_PARAMETER_UNIT;
			pOthersParameters[index].pszValue = m_unit.c_str();
			++index;
		}

		if ( m_min.isDefined() )
		{
			pOthersParameters[index].usID = DEVIO_ID_PARAMETER_MINIMUM_PHYS;
			pOthersParameters[index].pszValue = m_min.c_str();
			++index;
		}

		if ( m_max.isDefined() )
		{
			pOthersParameters[index].usID = DEVIO_ID_PARAMETER_MAXIMUM_PHYS;
			pOthersParameters[index].pszValue = m_max.c_str();
			++index;
		}
	}

	DevIOStartDiscovery( m_discoveredBloc.handle(),
		m_devioType.type,
		pstruct,
		othersParametersSize,
		pOthersParameters,
		& m_handle ,m_ulInfoFlag);

	if ( pOthersParameters ) delete pOthersParameters;
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusDiscoveredHistorical
//-----------------------------------------------------------------------------
DevIOIENapbusDiscoveredHistorical::DevIOIENapbusDiscoveredHistorical(
	const DevIOIENapbusDiscoveredEquipment & discoveredEquipment,
	const std::string & name,
	const std::string & address,
	const std::string & parameters
	)
	: DevIOIENapbusDiscoveredObject(name)
	, m_discoveredEquipment(discoveredEquipment)
	, m_address(address)
	, m_parameters(parameters)
{
}

DevIOIENapbusDiscoveredHistorical::~DevIOIENapbusDiscoveredHistorical()
{
	if ( m_discoveredHistoricalLinks.empty() )
	{
		m_doStop = false;
		return;
	}

	_DEVIO_HISTORICAL_DATA sHistorical;
	memset( &sHistorical, 0, sizeof(sHistorical) );

	m_name.copy( (PSZ) sHistorical.sHeader.aucName, DEVIO_LEN_OBJECT_NAME );
	m_address.copy( (PSZ) sHistorical.sHeaderIO.aucAddress, DEVIO_LEN_ADDRESS );
	m_parameters.copy( (PSZ) sHistorical.sHeaderIO.aucParameters, DEVIO_LEN_OBJECT_PARAMETERS );

	
	_DEVIO_PSTRUCT pstruct;
	pstruct.psHistorical = &sHistorical;


	DevIOStartDiscovery( m_discoveredEquipment.handle(),
		DEVIO_DATA_HISTORICAL,
		pstruct,
		0,
		0,
		& m_handle ,DEVIO_NO_FLAG);
}

VOID DevIOIENapbusDiscoveredHistorical::addHistoricalLink(
	const ULONG ulInfoFlags,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	const std::string & address,
	long valueColumn,
	bool isAlarm,
	const DevIOIENapbusActionDiscovery::ListNames & listNames,
	const std::string & name,
	unsigned short valueOp)
{
	// Si la donnée d'historique n'existe pas, on ne fait pas le lien
	DevIOIENapbusActionDiscovery::ListNames::const_iterator listNameIt = listNames.find(name);
	if ( listNameIt == listNames.end() )
	{
		setState( DEVIO_NO_OK );
		return;
	}
	DevIOIENapbusActionDiscovery::ListOps::const_iterator listOpIt = listNameIt->second.find(valueOp);
	if ( listOpIt == listNameIt->second.end() )
	{
		setState( DEVIO_NO_OK );
		return;
	}

	m_discoveredHistoricalLinks.push_back(PDiscoveredHistoricalLink( new DevIOIENapbusDiscoveredHistoricalLink(
		*this,
		listOpIt->second,
		fullHistoricalAddress(address, valueColumn, isAlarm, valueOp),
		description,
		ulInfoFlags)));
}

VOID DevIOIENapbusDiscoveredHistorical::addUnsolicitedHistoricalLink(
	const ULONG ulInfoFlags,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	char alarmType,
	long numVoie,
	const DevIOIENapbusActionDiscovery::ListNames & listNames,
	const std::string & name)
{
	// Si la donnée d'historique n'existe pas, on ne fait pas le lien
	DevIOIENapbusActionDiscovery::ListNames::const_iterator listNameIt = listNames.find(name);
	if ( listNameIt == listNames.end() )
	{
		setState( DEVIO_NO_OK );
		return;
	}
	DevIOIENapbusActionDiscovery::ListOps::const_iterator listOpIt = listNameIt->second.find(0);
	if ( listOpIt == listNameIt->second.end() )
	{
		setState( DEVIO_NO_OK );
		return;
	}

	m_discoveredHistoricalLinks.push_back(PDiscoveredHistoricalLink( new DevIOIENapbusDiscoveredHistoricalLink(
		*this,
		listOpIt->second,
		fullUnsolicitedHistoricalAddress(alarmType, numVoie),
		description,
		ulInfoFlags)));
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusDiscoveredHistoricalLink
//-----------------------------------------------------------------------------
DevIOIENapbusDiscoveredHistoricalLink::DevIOIENapbusDiscoveredHistoricalLink(
	const DevIOIENapbusDiscoveredHistorical & discoveredHistorical,
	const std::string & lnkAddress,
	const std::string & address,
	const DevIOIENapbusDiscoveredOtherParameter & description,
	const ULONG ulInfoFlag
	)
	: m_discoveredHistorical(discoveredHistorical)
	, m_lnkAddress(lnkAddress)
	, m_address(address)
	, m_description(description)
	, m_ulInfoFlag(ulInfoFlag)
{
}

DevIOIENapbusDiscoveredHistoricalLink::~DevIOIENapbusDiscoveredHistoricalLink()
{
	_DEVIO_HISTORICAL_LINK sHistoricalLink;
	memset( &sHistoricalLink, 0, sizeof(sHistoricalLink) );

	sHistoricalLink.bLongName = FALSE;
	m_lnkAddress.copy( (PSZ) sHistoricalLink.aucLinkAddress, DEVIO_LEN_ADDRESS );
	m_address.copy( (PSZ) sHistoricalLink.aucDataAddress, DEVIO_LEN_ADDRESS );
	
	_DEVIO_PSTRUCT pstruct;
	pstruct.psHistoricalLink = &sHistoricalLink;

	PDEVIO_DISCOVERY_OTHERS_PARAMETERS pOthersParameters = (DEVIO_DISCOVERY_OTHERS_PARAMETERS* )new char[sizeof(DEVIO_DISCOVERY_OTHERS_PARAMETERS)* (USHORT) DEVIO_ID_PARAMETER_MAX];
	USHORT othersParametersSize	= 1;

	pOthersParameters[0].usID = DEVIO_ID_PARAMETER_DESCRIPTION;
	pOthersParameters[0].pszValue = m_description.c_str();
	

	DevIOStartDiscovery( m_discoveredHistorical.handle(),
		DEVIO_LINK_HISTORICAL,
		pstruct,
		othersParametersSize,
		pOthersParameters,
		& m_handle,m_ulInfoFlag);

	delete pOthersParameters;
}
