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

#ifndef DevIOIENapbusActionDiscovery_h
#define DevIOIENapbusActionDiscovery_h

#include "DevIoKitAutoRequest.h"
#include "DevIoKitMemory.h"
#include "DevIOIENapbusAction.h"
#include "DevIOIENapbusActionGetTableData.h"
#include "DevIOIENapbusActionHistorical.h"

#include <list>

class DevIOIENapbusDiscoveredEquipment;

//-----------------------------------------------------------------------------
/// @brief Représente une action d'auto-découverte
class DevIOIENapbusActionDiscovery : public DevIOIENapbusAction
{
	public:
		typedef std::map<unsigned short, std::string> ListOps;
		typedef std::map<std::string, ListOps> ListNames;

		DevIOIENapbusActionDiscovery(
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest
			);
		
		virtual BOOL active();
		virtual VOID clean();
		virtual VOID start(DevIOIENapbusEquipment & equipment);
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		static const long m_noValueColumn;
		static const unsigned short m_noValueOperation;

	private:
		enum SubAction
		{
			SubActionXflowTables,
			SubActionXflowVariables,
			SubActionXflowAlarms,
			SubActionXflowFiles,
			SubActionXflowRecords,
			SubActionTbcAnalogInput,
			SubActionTbcAnalogOutput,
			SubActionTbcDigitalInput,
			SubActionTbcDigitalOutput,
			SubActionTbcAnalogUnit,
			SubActionTbcDigitalUnit,
			SubActionTbcFiles,
			SubActionTbcFileStruct
		};

		enum DiscoverHistoricalLinkMode { DiscoverHistoricalLink, DiscoverHistoricalData };

		VOID readXflowTables(DevIOIENapbusEquipment & equipment);
		VOID processXflowTables(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID parseXflowTablesTable(DevIOIENapbusEquipment & equipment);

		VOID readXflowVariables(DevIOIENapbusEquipment & equipment);
		VOID processXflowVariables(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readXflowAlarms(DevIOIENapbusEquipment & equipment);
		VOID processXflowAlarms(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readXflowFiles(DevIOIENapbusEquipment & equipment);
		VOID processXflowFiles(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readXflowRecords(DevIOIENapbusEquipment & equipment);
		VOID processXflowRecords(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readTbcAnalogInput(DevIOIENapbusEquipment & equipment);
		VOID processTbcAnalogInput(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readTbcAnalogOutput(DevIOIENapbusEquipment & equipment);
		VOID processTbcAnalogOutput(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readTbcDigitalInput(DevIOIENapbusEquipment & equipment);
		VOID processTbcDigitalInput(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readTbcDigitalOutput(DevIOIENapbusEquipment & equipment);
		VOID processTbcDigitalOutput(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readTbcAnalogUnit(DevIOIENapbusEquipment & equipment);
		VOID processTbcAnalogUnit(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readTbcDigitalUnit(DevIOIENapbusEquipment & equipment);
		VOID processTbcDigitalUnit(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readTbcFiles(DevIOIENapbusEquipment & equipment);
		VOID processTbcFiles(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readTbcFileStruct(DevIOIENapbusEquipment & equipment);
		VOID processTbcFileStruct(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID parseXflowTables(const DevIOIENapbusEquipment & equipment);
		VOID discoverXflowDataVariables(const DevIOIENapbusEquipment & equipment, e_DEVIO_IOType ioType);
		VOID discoverXflowDataAlarms(const DevIOIENapbusEquipment & equipment);
		VOID discoverXflowHistoricals(const DevIOIENapbusEquipment & equipment,
			DiscoverHistoricalLinkMode discoverHistoricalLinkMode);
		VOID discoverXflowHistoricalLink(const DevIOIENapbusEquipment & equipment,
			DiscoverHistoricalLinkMode discoverHistoricalLinkMode,
			const std::string & fileName,
			USHORT fileType);
		static std::string getXflowHistoricalParameters(USHORT fileType);
		long findXflowTable(USHORT searchedNature) const;
		long findXflowVariable(const std::string & searchedName) const;

		VOID parseTbcTables(const DevIOIENapbusEquipment & equipment);
		VOID discoverTbcAnalogInput(const DevIOIENapbusEquipment & equipment);
		VOID discoverTbcAnalogOutput(const DevIOIENapbusEquipment & equipment);
		VOID discoverTbcDigitalInput(const DevIOIENapbusEquipment & equipment);
		VOID discoverTbcDigitalOutput(const DevIOIENapbusEquipment & equipment);
		VOID discoverTbcHistoricals(const DevIOIENapbusEquipment & equipment,
			DiscoverHistoricalLinkMode discoverHistoricalLinkMode);
		VOID discoverTbcHistoricalLink(const DevIOIENapbusEquipment & equipment,
			DiscoverHistoricalLinkMode discoverHistoricalLinkMode,
			long fileLine);
		VOID discoverTbcUnsolicitedHistorical(const DevIOIENapbusEquipment & equipment,
			DiscoverHistoricalLinkMode discoverHistoricalLinkMode);
		VOID discoverTbcUnsolicitedHistoricalLink(const DevIOIENapbusEquipment & equipment,
			DiscoverHistoricalLinkMode discoverHistoricalLinkMode,
			DevIOIENapbusActionGetTableData & actionGetTableData,
			long nameColumnIndex,
			long levelColumnIndex,
			char alarmType);
		std::string analogUnit(BYTE unitIndex) const;
		std::string digitalUnit(BYTE unitIndex) const;

		VOID setState(USHORT usState);

		DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
		BOOL m_active;

		SubAction m_subAction;

		typedef std::auto_ptr<DevIOIENapbusDiscoveredEquipment> PDiscoveredEquipment;
		PDiscoveredEquipment m_discoveredEquipment;

		DevIOIENapbusActionGetTableData m_getXflowTableTableAction;
		DevIOIENapbusActionGetTableData m_getXflowVariableTableAction;
		DevIOIENapbusActionGetTableData m_getXflowAlarmTableAction;
		DevIOIENapbusActionGetTableData m_getXflowFileTableAction;
		DevIOIENapbusActionGetTableData m_getXflowRecordTableAction;
		DevIOIENapbusActionGetTableData m_getTbcAnalogInputTableAction;
		DevIOIENapbusActionGetTableData m_getTbcAnalogOutputTableAction;
		DevIOIENapbusActionGetTableData m_getTbcDigitalInputTableAction;
		DevIOIENapbusActionGetTableData m_getTbcDigitalOutputTableAction;
		DevIOIENapbusActionGetTableData m_getTbcAnalogUnitTableAction;
		DevIOIENapbusActionGetTableData m_getTbcDigitalUnitTableAction;
		DevIOIENapbusActionGetTableData m_getTbcFileTableAction;

		typedef std::auto_ptr<DevIOIENapbusActionGetRecordStruct> PGetRecordStruct;
		PGetRecordStruct m_getTbcFileStructAction;

		BYTE m_currentTbcFile;

		typedef std::map<BYTE, DevIOIENapbusRecordStruct> RecordStructs;
		RecordStructs m_tbcFileStructs;

		ListNames m_variableListNames;
		ListNames m_alarmListNames;
		ListNames m_historicalListNames;

		static const long m_xflowTableTableIndex;
		static const long m_xflowTableNatureColumnIndex;

		long m_xflowVariableTableIndex;
		static const USHORT m_xflowVariableTableNature;
		static const long m_xflowVariableIoColumnIndex;
		static const long m_xflowVariableNameColumnIndex;
		static const long m_xflowVariableDescriptionColumnIndex;
		static const long m_xflowVariableTypeColumnIndex;
		static const long m_xflowVariableUnitColumnIndex;
		static const long m_xflowVariableValueColumnIndex;
		static const long m_xflowVariableIoRead;
		static const long m_xflowVariableIoWrite;
		static const long m_xflowVariableIoReadWrite;

		long m_xflowAlarmTableIndex;
		static const USHORT m_xflowAlarmTableNature;
		static const long m_xflowAlarmNameColumnIndex;
		static const long m_xflowAlarmDescriptionColumnIndex;
		static const long m_xflowAlarmFileColumnIndex;
		static const long m_xflowAlarmOriginColumnIndex;
		static const long m_xflowAlarmVariableColumnIndex;
		static const long m_xflowAlarmStatusColumnIndex;
		static const long m_xflowAlarmOriginVariable;

		long m_xflowFileTableIndex;
		static const USHORT m_xflowFileTableNature;
		static const long m_xflowFileNameColumnIndex;
		static const long m_xflowFileTypeColumnIndex;
		static const long m_xflowFileTypeAlarm;
		static const long m_xflowFileTypeEvent;
		static const long m_xflowFileTypeMeasure;
		static const long m_xflowFileTypeState;

		long m_xflowRecordTableIndex;
		static const USHORT m_xflowRecordTableNature;
		static const long m_xflowRecordFileColumnIndex;
		static const long m_xflowRecordVariableColumnIndex;
		static const long m_xflowRecordOperationColumnIndex;

		static const long m_tbcAnalogInputTableIndex;
		static const long m_tbcAnalogInputNameColumnIndex;
		static const long m_tbcAnalogInputUnitColumnIndex;
		static const long m_tbcAnalogInputLevelColumnIndex;
		static const long m_tbcAnalogInputValueColumnIndex;
		static const long m_tbcAnalogInputAlarmColumnIndex;
		static const long m_tbcAnalogInputMinColumnIndex;
		static const long m_tbcAnalogInputMaxColumnIndex;
		static const long m_tbcAnalogInputNumVoieColumnIndex;

		static const long m_tbcAnalogOutputTableIndex;
		static const long m_tbcAnalogOutputNameColumnIndex;
		static const long m_tbcAnalogOutputLevelColumnIndex;
		static const long m_tbcAnalogOutputValueColumnIndex;
		static const long m_tbcAnalogOutputAlarmColumnIndex;

		static const long m_tbcDigitalInputTableIndex;
		static const long m_tbcDigitalInputNameColumnIndex;
		static const long m_tbcDigitalInputUnitColumnIndex;
		static const long m_tbcDigitalInputLevelColumnIndex;
		static const long m_tbcDigitalInputTypeColumnIndex;
		static const long m_tbcDigitalInputValueColumnIndex;
		static const long m_tbcDigitalInputCptTpsColumnIndex;
		static const long m_tbcDigitalInputCptImpColumnIndex;
		static const long m_tbcDigitalInputAlarmColumnIndex;
		static const long m_tbcDigitalInputTypeState;
		static const long m_tbcDigitalInputTypeTime;
		static const long m_tbcDigitalInputTypePulse;

		static const long m_tbcDigitalOutputTableIndex;
		static const long m_tbcDigitalOutputNameColumnIndex;
		static const long m_tbcDigitalOutputLevelColumnIndex;
		static const long m_tbcDigitalOutputValueColumnIndex;
		static const long m_tbcDigitalOutputAlarmColumnIndex;

		static const long m_tbcAnalogUnitTableIndex;
		static const long m_tbcAnalogUnitNameColumnIndex;

		static const long m_tbcDigitalUnitTableIndex;
		static const long m_tbcDigitalUnitNameColumnIndex;

		static const long m_tbcFileTableIndex;
		static const long m_tbcFileTypeColumnIndex;
		static const long m_tbcFileMaxRecordColumnIndex;
		static const long m_tbcFileTypeDetailed;
		static const long m_tbcFileTypeSynthesis;

		static const long m_shortStringColumnMaxSize;
		static const long m_longStringColumnMaxSize;

		static const char * m_xflowAlarmNamePrefix;
		static const char * m_xflowVarNamePrefix;
};

//-----------------------------------------------------------------------------
/// @brief Représente un paramètre en cours de découverte
class DevIOIENapbusDiscoveredOtherParameter
{
	public:
		DevIOIENapbusDiscoveredOtherParameter()
			: m_defined(false) {}

		DevIOIENapbusDiscoveredOtherParameter(std::string value)
			: m_defined(true), m_value(value) {}

		bool isDefined() const
			{ return m_defined; }

		const char * c_str() const
			{ return m_value.c_str(); }

	private:
		bool m_defined;
		std::string m_value;
};

//-----------------------------------------------------------------------------
/// @brief Représente un objet en cours de découverte
class DevIOIENapbusDiscoveredObject
{
	public:
		~DevIOIENapbusDiscoveredObject();
		VOID setState(USHORT usState);
		DEVIO_DISCOVERY_OBJECT_HANDLE handle() const;
		const std::string & name() const;

	protected:
		DevIOIENapbusDiscoveredObject(const std::string & name = "");
		static bool containSpace(std::string text);
		static std::string fullHistoricalAddress(const std::string & address, long valueColumn, bool isAlarm, unsigned short op);
		static std::string fullUnsolicitedHistoricalAddress(char alarmType, long numVoie);

		DEVIO_DISCOVERY_OBJECT_HANDLE m_handle;
		std::string m_name;
		bool m_doStop;

	private:
		USHORT m_usState;
};

class DevIOIENapbusDiscoveredEquipment;
class DevIOIENapbusDiscoveredData;

//-----------------------------------------------------------------------------
/// @brief Représente un fichier planning en cours de découverte
class DevIOIENapbusDiscoveredPlanning : public DevIOIENapbusDiscoveredObject
{
	public:
		DevIOIENapbusDiscoveredPlanning(const DevIOIENapbusDiscoveredEquipment & discoveredEquipment);
		~DevIOIENapbusDiscoveredPlanning();

	private:
		const DevIOIENapbusDiscoveredEquipment & m_discoveredEquipment;
};

//-----------------------------------------------------------------------------
/// @brief Représente l'heure équipement en cours de découverte
class DevIOIENapbusDiscoveredTime : public DevIOIENapbusDiscoveredObject
{
	public:
		DevIOIENapbusDiscoveredTime(const DevIOIENapbusDiscoveredEquipment & discoveredEquipment);
		~DevIOIENapbusDiscoveredTime();

	private:
		const DevIOIENapbusDiscoveredEquipment & m_discoveredEquipment;
};

//-----------------------------------------------------------------------------
/// @brief Représente un bloc de données en cours de découverte
class DevIOIENapbusDiscoveredBloc : public DevIOIENapbusDiscoveredObject
{
	public:
		class CompatibilityId
		{
			public:
				CompatibilityId(e_DEVIO_IOType aIoType,
					const std::string & aBlocPrefix,
					const std::string & aAddress,
					const std::string & aParameters);

				bool operator<(const CompatibilityId & rhs) const;
				bool operator==(const CompatibilityId & rhs) const;

				e_DEVIO_IOType ioType;
				std::string blocPrefix;
				std::string address;
				std::string parameters;
		};

		DevIOIENapbusDiscoveredBloc(const DevIOIENapbusDiscoveredEquipment & discoveredEquipment,
			const DevIOIENapbusEquipment & equipment,
			const CompatibilityId & compatibilityId,
			unsigned int index);

		~DevIOIENapbusDiscoveredBloc();

		BOOL isFull(const DevIOIENapbusEquipment & equipment,
			DevIOIENapbusPduValue::PhysicalDataType physicalDataType) const;

		VOID addData(const DevIOIENapbusEquipment & equipment,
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
			unsigned short op);

	private:
		static std::string blocName(const std::string & prefix, unsigned int index);

		VOID updateFramesSize(
			const DevIOIENapbusEquipment & equipment,
			DevIOIENapbusPduValue::PhysicalDataType physicalDataType,
			USHORT & readRequestFrameSize,
			USHORT & readAnswerFrameSize,
			USHORT & writeRequestFrameSize) const;

		const DevIOIENapbusDiscoveredEquipment & m_discoveredEquipment;
		CompatibilityId m_compatibilityId;
		unsigned int m_index;

		USHORT m_readRequestFrameSize;
		USHORT m_readAnsFrameSize;
		USHORT m_writeRequestFrameSize;

		typedef DevIOSharedPtr<DevIOIENapbusDiscoveredData> PDiscoveredData;
		typedef std::list<PDiscoveredData> DiscoveredDatas;
		DiscoveredDatas m_discoveredDatas;
};

class DevIOIENapbusDiscoveredHistorical;

//-----------------------------------------------------------------------------
/// @brief Représente un équipement en cours de découverte
class DevIOIENapbusDiscoveredEquipment : public DevIOIENapbusDiscoveredObject
{
	public:
		DevIOIENapbusDiscoveredEquipment(
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest
			);
		~DevIOIENapbusDiscoveredEquipment();

		VOID addRealTimeData(const DevIOIENapbusEquipment & equipment,
			e_DEVIO_IOType ioType,
			const std::string & blocPrefix,
			const ULONG ulInfoFlags,            //informations complementaire: ALARME, HISTORIQUE, SEUIL MAX...,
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
			const std::string & name);

		VOID addHistoricalData(const DevIOIENapbusEquipment & equipment,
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
			unsigned short valueOp = DevIOIENapbusActionDiscovery::m_noValueOperation);

		VOID addUnsolicitedHistoricalData(const DevIOIENapbusEquipment & equipment,
			const std::string & blocPrefix,
			const ULONG ulInfoFlags,
			const DevIOIENapbusDiscoveredOtherParameter & description,
			char alarmType,
			long numVoie,
			const DevIOIENapbusDevioType & devioType,
			DevIOIENapbusActionDiscovery::ListNames & listNames,
			const std::string & name);

		VOID addHistorical(const std::string & name,
			long line,
			const std::string & parameters);

		VOID addHistorical(const std::string & name,
			const std::string & address,
			const std::string & parameters = "");

		VOID addHistoricalLink(const ULONG ulInfoFlags,
			const DevIOIENapbusDiscoveredOtherParameter & description,
			const std::string & address,
			long valueColumn,
			bool isAlarm,
			const DevIOIENapbusActionDiscovery::ListNames & listNames,
			const std::string & name,
			unsigned short valueOp = DevIOIENapbusActionDiscovery::m_noValueOperation);

		VOID addUnsolicitedHistoricalLink(const ULONG ulInfoFlags,
			const DevIOIENapbusDiscoveredOtherParameter & description,
			char alarmType,
			long numVoie,
			const DevIOIENapbusActionDiscovery::ListNames & listNames,
			const std::string & name);

	private:
		VOID addData(const DevIOIENapbusEquipment & equipment,
			e_DEVIO_IOType ioType,
			const std::string & blocPrefix,
			bool checkFullness,
			ULONG ulInfoFlags,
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
			unsigned short op = DevIOIENapbusActionDiscovery::m_noValueOperation);

		DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

		typedef DevIOSharedPtr<DevIOIENapbusDiscoveredHistorical> PDiscoveredHistorical;
		typedef std::list<PDiscoveredHistorical> DiscoveredHistoricals;
		DiscoveredHistoricals m_discoveredHistoricals;

		typedef DevIOSharedPtr<DevIOIENapbusDiscoveredBloc> PDiscoveredBloc;
		typedef std::list<PDiscoveredBloc> DiscoveredBlocs;
		typedef std::map<DevIOIENapbusDiscoveredBloc::CompatibilityId, DiscoveredBlocs> DiscoveredBlocLists;
		DiscoveredBlocLists m_discoveredBlocLists;

		typedef DevIOSharedPtr<DevIOIENapbusDiscoveredPlanning> PDiscoveredPlanning;
		PDiscoveredPlanning m_discoveredPlanning;

		typedef DevIOSharedPtr<DevIOIENapbusDiscoveredTime> PDiscoveredTime;
		PDiscoveredTime m_discoveredTime;

		class AutoCounter
		{
			public:
				AutoCounter() : m_count(0) {}
				operator unsigned int() const { return m_count;}
				AutoCounter & operator++() { ++m_count; return *this; }

			private:
				unsigned int m_count;
		};

		typedef std::map<std::string, AutoCounter> BlocIndexes;
		BlocIndexes m_blocIndexes;
};

//-----------------------------------------------------------------------------
/// @brief Représente une données en cours de découverte
class DevIOIENapbusDiscoveredData : public DevIOIENapbusDiscoveredObject
{
	public:
		DevIOIENapbusDiscoveredData(const DevIOIENapbusDiscoveredBloc & discoveredBloc,
			e_DEVIO_IOType ioType,
			const ULONG ulInfoFlag,
			const DevIOIENapbusDiscoveredOtherParameter & description,
			const DevIOIENapbusDiscoveredOtherParameter & unit,
			const DevIOIENapbusDiscoveredOtherParameter & min,
			const DevIOIENapbusDiscoveredOtherParameter & max,
			const std::string & address,
			BOOL booleanInverse,
			const DevIOIENapbusDevioType & devioType);
		~DevIOIENapbusDiscoveredData();

	private:
		const DevIOIENapbusDiscoveredBloc & m_discoveredBloc;
		e_DEVIO_IOType m_ioType;
		const DevIOIENapbusDiscoveredOtherParameter m_description;
		const DevIOIENapbusDiscoveredOtherParameter m_unit;
		const DevIOIENapbusDiscoveredOtherParameter m_min;
		const DevIOIENapbusDiscoveredOtherParameter m_max;
		const ULONG m_ulInfoFlag;
		const std::string m_address;
		const BOOL m_booleanInverse;
		const DevIOIENapbusDevioType m_devioType;
};

class DevIOIENapbusDiscoveredHistoricalLink;

//-----------------------------------------------------------------------------
/// @brief Représente un fichier historique en cours de découverte
class DevIOIENapbusDiscoveredHistorical : public DevIOIENapbusDiscoveredObject
{
	public:
		DevIOIENapbusDiscoveredHistorical(const DevIOIENapbusDiscoveredEquipment & discoveredEquipment,
			const std::string & name,
			const std::string & address,
			const std::string & parameters);
		~DevIOIENapbusDiscoveredHistorical();

		VOID addHistoricalLink(const ULONG ulInfoFlags,
			const DevIOIENapbusDiscoveredOtherParameter & description,
			const std::string & address,
			long valueColumn,
			bool isAlarm,
			const DevIOIENapbusActionDiscovery::ListNames & listNames,
			const std::string & name,
			unsigned short valueOp = DevIOIENapbusActionDiscovery::m_noValueOperation);

		VOID addUnsolicitedHistoricalLink(const ULONG ulInfoFlags,
			const DevIOIENapbusDiscoveredOtherParameter & description,
			char alarmType,
			long numVoie,
			const DevIOIENapbusActionDiscovery::ListNames & listNames,
			const std::string & name);

	private:
		const DevIOIENapbusDiscoveredEquipment & m_discoveredEquipment;
		const std::string m_address;
		const std::string m_parameters;

		typedef DevIOSharedPtr<DevIOIENapbusDiscoveredHistoricalLink> PDiscoveredHistoricalLink;
		typedef std::list<PDiscoveredHistoricalLink> DiscoveredHistoricalLinks;
		DiscoveredHistoricalLinks m_discoveredHistoricalLinks;
};

//-----------------------------------------------------------------------------
/// @brief Représente un lien d'historique en cours de découverte
class DevIOIENapbusDiscoveredHistoricalLink : public DevIOIENapbusDiscoveredObject
{
	public:
		DevIOIENapbusDiscoveredHistoricalLink(
			const DevIOIENapbusDiscoveredHistorical & discoveredHistorical,
			const std::string & lnkAddress,
			const std::string & address,
			const DevIOIENapbusDiscoveredOtherParameter & description,
			const ULONG ulInfoFlag);
		~DevIOIENapbusDiscoveredHistoricalLink();

	private:
		const DevIOIENapbusDiscoveredHistorical & m_discoveredHistorical;
		const std::string m_lnkAddress;
		const std::string m_address;
		const DevIOIENapbusDiscoveredOtherParameter m_description;
		const ULONG m_ulInfoFlag;
};

#endif // DevIOIENapbusActionDiscovery_h
