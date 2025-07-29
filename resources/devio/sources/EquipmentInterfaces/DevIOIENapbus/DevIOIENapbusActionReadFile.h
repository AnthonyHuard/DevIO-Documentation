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

#ifndef DevIOIENapbusActionReadFile_h
#define DevIOIENapbusActionReadFile_h

#include "DevIoKitMemory.h"
#include "DevIOIENapbusActionReadWriteFile.h"
#include "DevIOIENapbusActionGetTableData.h"
#include <list>

class DevIOIENapbusReadPlanningDays;
class DevIOIENapbusReadPlanning;
class DevIOIENapbusReadPlanningException;
typedef DevIOSharedPtr<DevIOIENapbusReadPlanning> PDevIOIENapbusReadPlanning;
typedef DevIOSharedPtr<DevIOIENapbusReadPlanningException> PDevIOIENapbusReadPlanningException;

//-----------------------------------------------------------------------------
/// @brief Représente une action de lecture de fichier
class DevIOIENapbusActionReadFile : public DevIOIENapbusActionReadWriteFile
{
	public:
		DevIOIENapbusActionReadFile(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);
		virtual VOID start(DevIOIENapbusEquipment & equipment);
		virtual VOID processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

	private:
		enum SubAction
		{
			SubActionXflowWeekName,
			SubActionXflowWeekSlot,
			SubActionXflowYearName,
			SubActionXflowYearSlot,
			SubActionTbcSchedule
		};

		VOID readPlanningFile(DevIOIENapbusEquipment & equipment);
		VOID readPlanningTables(DevIOIENapbusEquipment & equipment);

		VOID readXflowWeekName(DevIOIENapbusEquipment & equipment);
		VOID processXflowWeekName(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readXflowWeekSlot(DevIOIENapbusEquipment & equipment);
		VOID processXflowWeekSlot(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readXflowYearName(DevIOIENapbusEquipment & equipment);
		VOID processXflowYearName(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID readXflowYearSlot(DevIOIENapbusEquipment & equipment);
		VOID processXflowYearSlot(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID parseXflowTables(const DevIOIENapbusEquipment & equipment);
		VOID parseXflowWeekNames(const DevIOIENapbusEquipment & equipment);
		VOID parseXflowYearNames(const DevIOIENapbusEquipment & equipment);
		VOID parseXflowWeekSlots(const DevIOIENapbusEquipment & equipment, DevIOIENapbusReadPlanningDays & days, const std::string & weekName);
		long findXflowWeekName(const std::string & name) const;

		VOID readTbcSchedule(DevIOIENapbusEquipment & equipment);
		VOID processTbcSchedule(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID parseTbcSchedule(const DevIOIENapbusEquipment & equipment);

		VOID writePlanningFile(const DevIOIENapbusEquipment & equipment);

		SubAction m_subAction;

		typedef std::list<PDevIOIENapbusReadPlanning> PPlannings;
		PPlannings m_plannings;

		DevIOIENapbusActionGetTableData m_getXflowWeekNameTableAction;
		DevIOIENapbusActionGetTableData m_getXflowWeekSlotTableAction;
		DevIOIENapbusActionGetTableData m_getXflowYearNameTableAction;
		DevIOIENapbusActionGetTableData m_getXflowYearSlotTableAction;
		DevIOIENapbusActionGetTableData m_getTbcScheduleTableAction;
};

//-----------------------------------------------------------------------------
/// @brief Fonctions utilitaires pour la lecture des plannings
class DevIOIENapbusReadPlanningUtil
{
	protected:
		static std::string idString(long id);
};

//-----------------------------------------------------------------------------
/// @brief Représente une période de jour de planning en cours de lecture
class DevIOIENapbusReadPlanningTimePeriod : public DevIOIENapbusReadPlanningUtil
{
	public:
		DevIOIENapbusReadPlanningTimePeriod( long id, const char scheduleSlot[4] );

		DevIOIENapbusReadPlanningTimePeriod( long id,
			const std::string & name,
			USHORT value,
			BYTE startHour,
			BYTE startMin,
			BYTE stopHour,
			BYTE stopMin );

		USHORT addToDay(PDEVIO_TIME_ZONE_DAY day, long dayId) const;

	private:
		std::string m_name;
		std::string m_value;
		BYTE m_startHour;
		BYTE m_startMin;
		BYTE m_stopHour;
		BYTE m_stopMin;
};

//-----------------------------------------------------------------------------
/// @brief Représente un jour de planning en cours de lecture
class DevIOIENapbusReadPlanningDay
{
	public:
		void addTimePeriod(const DevIOIENapbusReadPlanningTimePeriod & timePeriod);
		void addTimePeriod(std::string scheduleSlots);

		USHORT addToDays(E_DEVIO_TIME_ZONE_ID_DAY id, PDEVIO_TIME_ZONE_DAY day) const;

	private:
		typedef std::list<DevIOIENapbusReadPlanningTimePeriod> TimePeriods;
		TimePeriods m_timePeriods;
};

//-----------------------------------------------------------------------------
/// @brief Représente une exception de planning en cours de lecture
class DevIOIENapbusReadPlanningDays : public DevIOIENapbusReadPlanningUtil
{
	public:
		void addTimePeriod(BYTE weekDay, const DevIOIENapbusReadPlanningTimePeriod & timePeriod);

	protected:
		bool empty() const;

		typedef std::map<E_DEVIO_TIME_ZONE_ID_DAY, DevIOIENapbusReadPlanningDay> Days;
		Days m_days;
};

//-----------------------------------------------------------------------------
/// @brief Représente une exception de planning en cours de lecture
class DevIOIENapbusReadPlanningException : public DevIOIENapbusReadPlanningDays
{
	public:
		DevIOIENapbusReadPlanningException( long id,
			const std::string & name,
			const std::string & start,
			const std::string & stop );

		DevIOIENapbusReadPlanningException( long id,
			const std::string & name,
			USHORT startMonth,
			USHORT startDay,
			USHORT stopMonth,
			USHORT stopDay );

		void addTimePeriod(std::string scheduleSlots);

		USHORT addToPlanning(PDEVIO_TIME_ZONE_PLANNING planning, long exceptionId) const;

	private:
		std::string m_name;
		USHORT m_startMonth;
		USHORT m_startDay;
		USHORT m_stopMonth;
		USHORT m_stopDay;
};

//-----------------------------------------------------------------------------
/// @brief Représente un planning en cours de lecture
class DevIOIENapbusReadPlanning : public DevIOIENapbusReadPlanningDays
{
	public:
		DevIOIENapbusReadPlanning(long id);

		DevIOIENapbusReadPlanning(long weekId,
			const std::string & name,
			const std::string & unit,
			USHORT offPeriodValue);

		DevIOIENapbusReadPlanning(long yearId,
			long weekId,
			const std::string & name,
			const std::string & unit,
			USHORT offPeriodValue);

		void addTimePeriod(long day, std::string scheduleSlots);
		void addException(PDevIOIENapbusReadPlanningException exception);

		USHORT addToFileOrder(PDEVIO_TIME_ZONE_FILE_ORDER fileOrder, long planningId) const;

	private:
		std::string m_name;
		std::string m_idPlanning;
		std::string m_unit;
		std::string m_offPeriodValue;

		typedef std::list<PDevIOIENapbusReadPlanningException> PExceptions;
		PExceptions m_exceptions;
};

#endif // DevIOIENapbusActionReadFile_h
