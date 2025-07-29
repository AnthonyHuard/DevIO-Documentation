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

#ifndef DevIOIENapbusActionWriteFile_h
#define DevIOIENapbusActionWriteFile_h

#include "DevIOIENapbusActionReadWriteFile.h"
#include "DevIOIENapbusActionPutTableData.h"

//-----------------------------------------------------------------------------
/// @brief Représente une action d'écriture de fichier
class DevIOIENapbusActionWriteFile : public DevIOIENapbusActionReadWriteFile
{
	public:
		DevIOIENapbusActionWriteFile(DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);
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
		VOID parsePlanningFile(DevIOIENapbusEquipment & equipment);

		VOID parseXflowPlannings(DevIOIENapbusEquipment & equipment);
		bool parseXflowPlanning(PDEVIO_TIME_ZONE_PLANNING pPlanning, long weekNameLine);
		bool parseXflowExceptionPeriod(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod);
		bool parseXflowDay(PDEVIO_TIME_ZONE_DAY pDay);

		VOID writeXflowWeekName(DevIOIENapbusEquipment & equipment);
		VOID processXflowWeekName(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID writeXflowWeekSlot(DevIOIENapbusEquipment & equipment);
		VOID processXflowWeekSlot(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID writeXflowYearName(DevIOIENapbusEquipment & equipment);
		VOID processXflowYearName(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID writeXflowYearSlot(DevIOIENapbusEquipment & equipment);
		VOID processXflowYearSlot(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		VOID parseTbcPlannings(DevIOIENapbusEquipment & equipment);
		std::string parseTbcDay(PDEVIO_TIME_ZONE_DAY pDay);

		VOID writeTbcSchedule(DevIOIENapbusEquipment & equipment);
		VOID processTbcSchedule(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent);

		SubAction m_subAction;

		DevIOIENapbusActionPutTableData m_putXflowWeekNameTableAction;
		DevIOIENapbusActionPutTableData m_putXflowWeekSlotTableAction;
		DevIOIENapbusActionPutTableData m_putXflowYearNameTableAction;
		DevIOIENapbusActionPutTableData m_putXflowYearSlotTableAction;
		DevIOIENapbusActionPutTableData m_putTbcScheduleTableAction;

		class WeekSlot
		{
			public:
				WeekSlot() : weekDay(0) {}

				BYTE weekDay;
				PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod;
		};
		typedef std::map<long, WeekSlot> XflowWeekSlots;
		XflowWeekSlots m_xflowWeekSlots;
};

#endif // DevIOIENapbusActionWriteFile_h
