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
   #pragma warning( disable : 4786 4275 4251 )
#endif

#include "DevIOIENapbusInterface.h"
#include "DevIOIENapbusActionWriteFile.h"
#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionWriteFile
//-----------------------------------------------------------------------------
DevIOIENapbusActionWriteFile::DevIOIENapbusActionWriteFile(
	DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest
	)
	: DevIOIENapbusActionReadWriteFile(fileRequest)
	, m_putXflowWeekNameTableAction(m_xflowWeekNameTableIndex)
	, m_putXflowWeekSlotTableAction(m_xflowWeekSlotTableIndex)
	, m_putXflowYearNameTableAction(m_xflowYearNameTableIndex)
	, m_putXflowYearSlotTableAction(m_xflowYearSlotTableIndex)
	, m_putTbcScheduleTableAction(m_tbcScheduleTableIndex)
{
}

VOID DevIOIENapbusActionWriteFile::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions d'écriture sont remplies
	if ( !equipment.connected() )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment not connected");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}
	else if (equipment.disconnectOnMaxEchanges())
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Equipment has already lost connection");
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return;
	}

	if (m_fileRequest->usTypeIO != DEVIO_OUTPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for output");
		setState( DEVIO_ILLEGAL );
		return;
	}

	if ( (PCSTR) m_fileRequest->aucFileAddress == std::string("PLANNING") )
	{
		readPlanningFile(equipment);
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad file address");
		setState( DEVIO_BAD_CONFIG );
	}
}

VOID DevIOIENapbusActionWriteFile::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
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
		case SubActionXflowWeekName:
			processXflowWeekName(equipment, pModbusEvent);
			break;

		case SubActionXflowWeekSlot:
			processXflowWeekSlot(equipment, pModbusEvent);
			break;

		case SubActionXflowYearName:
			processXflowYearName(equipment, pModbusEvent);
			break;

		case SubActionXflowYearSlot:
			processXflowYearSlot(equipment, pModbusEvent);
			break;

		case SubActionTbcSchedule:
			processTbcSchedule(equipment, pModbusEvent);
			break;
	}
}

VOID DevIOIENapbusActionWriteFile::readPlanningFile(DevIOIENapbusEquipment & equipment)
{
	USHORT usErreur = DevIOTimeZoneReadFile( (PCSTR) m_fileRequest->sFile.aucDirFileSource,
		&m_fileOrder,
		FALSE );
	if ( usErreur != DEVIO_OK )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't read file %s", m_fileRequest->sFile.aucDirFileSource);
		setState( usErreur );
		return;
	}

	parsePlanningFile(equipment);
}

VOID DevIOIENapbusActionWriteFile::parsePlanningFile(DevIOIENapbusEquipment & equipment)
{
	if ( equipment.typeIs("XFLOW") )
	{
		parseXflowPlannings(equipment);
	}
	else if ( equipment.typeIs("TBC") )
	{
		parseTbcPlannings(equipment);
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: unknown equipment type");
		setState( DEVIO_BAD_CONFIG );
	}
}

VOID DevIOIENapbusActionWriteFile::parseXflowPlannings(DevIOIENapbusEquipment & equipment)
{
	m_putXflowWeekNameTableAction.setDataType(m_xflowWeekNameValueColumnIndex, DevIOIENapbusPduValue::TypeWord);
	m_putXflowWeekSlotTableAction.setDataType(m_xflowWeekSlotValueColumnIndex, DevIOIENapbusPduValue::TypeWord);
	m_putXflowWeekSlotTableAction.setDataType(m_xflowWeekSlotDayColumnIndex, DevIOIENapbusPduValue::TypeByte);
	m_putXflowWeekSlotTableAction.setDataType(m_xflowWeekSlotStartHourColumnIndex, DevIOIENapbusPduValue::TypeByte);
	m_putXflowWeekSlotTableAction.setDataType(m_xflowWeekSlotStartMinColumnIndex, DevIOIENapbusPduValue::TypeByte);
	m_putXflowWeekSlotTableAction.setDataType(m_xflowWeekSlotStopHourColumnIndex, DevIOIENapbusPduValue::TypeByte);
	m_putXflowWeekSlotTableAction.setDataType(m_xflowWeekSlotStopMinColumnIndex, DevIOIENapbusPduValue::TypeByte);
	m_putXflowYearSlotTableAction.setDataType(m_xflowYearSlotStartMonthColumnIndex, DevIOIENapbusPduValue::TypeWord);
	m_putXflowYearSlotTableAction.setDataType(m_xflowYearSlotStartDayColumnIndex, DevIOIENapbusPduValue::TypeWord);
	m_putXflowYearSlotTableAction.setDataType(m_xflowYearSlotStopMonthColumnIndex, DevIOIENapbusPduValue::TypeWord);
	m_putXflowYearSlotTableAction.setDataType(m_xflowYearSlotStopDayColumnIndex, DevIOIENapbusPduValue::TypeWord);

	PDEVIO_TIME_ZONE_PLANNING pPlanning = m_fileOrder->pFirstPlanning;
	while ( pPlanning )
	{
		std::string idPrefix;
		std::stringstream ssId;
		ssId << pPlanning->achName;
		ssId >> idPrefix;
		if ( !ssId )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad planning id %s", pPlanning->achIDPlanning);
			setState( DEVIO_BAD_PARAMETERS );
			return;
		}

		if ( idPrefix == "Week" )
		{
			unsigned long weekNameLine;
			ssId >> weekNameLine;
			if ( !ssId )
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad planning id %s", pPlanning->achIDPlanning);
				setState( DEVIO_BAD_PARAMETERS );
				return;
			}

			if ( !parseXflowPlanning(pPlanning, weekNameLine) ) return;
		}
		else if ( idPrefix == "Year" )
		{
			unsigned long yearNameLine, weekNameLine;
			ssId >> yearNameLine >> weekNameLine;
			if ( !ssId )
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad planning id %s", pPlanning->achIDPlanning);
				setState( DEVIO_BAD_PARAMETERS );
				return;
			}

			if ( !parseXflowPlanning(pPlanning, weekNameLine) ) return;
		}
		else
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad planning id %s", pPlanning->achIDPlanning);
			setState( DEVIO_BAD_PARAMETERS );
			return;
		}

		pPlanning = pPlanning->pNextPlanning;
	}

	for ( XflowWeekSlots::const_iterator weekSlotIt = m_xflowWeekSlots.begin(); weekSlotIt != m_xflowWeekSlots.end(); ++weekSlotIt )
	{
		long weekSlotLine = weekSlotIt->first;
		BYTE weekDay = weekSlotIt->second.weekDay;
		PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = weekSlotIt->second.pTimePeriod;

		USHORT inPeriodValue;
		std::stringstream ssValue;
		ssValue << pTimePeriod->achInPeriodValue;
		ssValue >> inPeriodValue;
		if ( !ssValue )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad in period value %s", pTimePeriod->achInPeriodValue);
			setState( DEVIO_BAD_PARAMETERS );
			return;
		}

		m_putXflowWeekSlotTableAction.setValue(m_xflowWeekSlotValueColumnIndex, weekSlotLine, inPeriodValue);
		m_putXflowWeekSlotTableAction.setValue(m_xflowWeekSlotDayColumnIndex, weekSlotLine, weekDay);
		m_putXflowWeekSlotTableAction.setValue(m_xflowWeekSlotStartHourColumnIndex, weekSlotLine, pTimePeriod->usStartHour);
		m_putXflowWeekSlotTableAction.setValue(m_xflowWeekSlotStartMinColumnIndex, weekSlotLine, pTimePeriod->usStartMinute);
		m_putXflowWeekSlotTableAction.setValue(m_xflowWeekSlotStopHourColumnIndex, weekSlotLine, pTimePeriod->usStopHour);
		m_putXflowWeekSlotTableAction.setValue(m_xflowWeekSlotStopMinColumnIndex, weekSlotLine, pTimePeriod->usStopMinute);
	}

	// Ecrire la table des programmes hebdomadaires
	writeXflowWeekName(equipment);
}

bool DevIOIENapbusActionWriteFile::parseXflowPlanning(PDEVIO_TIME_ZONE_PLANNING pPlanning, long weekNameLine)
{
	USHORT offPeriodValue;
	std::stringstream ssValue;
	ssValue << pPlanning->achOffPeriodValue;
	ssValue >> offPeriodValue;
	if ( !ssValue )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad off period value %s", pPlanning->achOffPeriodValue);
		setState( DEVIO_BAD_PARAMETERS );
		return false;
	}

	m_putXflowWeekNameTableAction.setValue(m_xflowWeekNameValueColumnIndex, weekNameLine, offPeriodValue);

	PDEVIO_TIME_ZONE_DAY pDay = pPlanning->pFirstDay;
	while ( pDay )
	{
		if ( !parseXflowDay(pDay) ) return false;
		pDay = pDay->pNextDay;
	}

	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = pPlanning->pFirstExceptionPeriod;
	while ( pExceptionPeriod )
	{
		if ( !parseXflowExceptionPeriod(pExceptionPeriod) ) return false;
		pExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
	}

	return true;
}

bool DevIOIENapbusActionWriteFile::parseXflowExceptionPeriod(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod)
{
	unsigned long yearSlotLine;
	std::stringstream ssId;
	ssId << pExceptionPeriod->achName;
	ssId >> yearSlotLine;
	if ( !ssId )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad exception period id %s", pExceptionPeriod->achIDExceptionPeriod);
		setState( DEVIO_BAD_PARAMETERS );
		return false;
	}

	m_putXflowYearSlotTableAction.setValue(m_xflowYearSlotStartMonthColumnIndex, yearSlotLine, pExceptionPeriod->usStartMonth);
	m_putXflowYearSlotTableAction.setValue(m_xflowYearSlotStartDayColumnIndex, yearSlotLine, pExceptionPeriod->usStartDay);
	m_putXflowYearSlotTableAction.setValue(m_xflowYearSlotStopMonthColumnIndex, yearSlotLine, pExceptionPeriod->usStopMonth);
	m_putXflowYearSlotTableAction.setValue(m_xflowYearSlotStopDayColumnIndex, yearSlotLine, pExceptionPeriod->usStopDay);

	PDEVIO_TIME_ZONE_DAY pDay = pExceptionPeriod->pFirstDay;
	while ( pDay )
	{
		if ( !parseXflowDay(pDay) ) return false;
		pDay = pDay->pNextDay;
	}

	return true;
}

bool DevIOIENapbusActionWriteFile::parseXflowDay(PDEVIO_TIME_ZONE_DAY pDay)
{
	BYTE weekDay = 0;
	switch ( pDay->eIDDay )
	{
		case DEVIO_TIME_ZONE_ID_DAY_SUNDAY: weekDay = static_cast<BYTE>(m_xflowWeekSlotDaySunday); break;
		case DEVIO_TIME_ZONE_ID_DAY_MONDAY: weekDay = static_cast<BYTE>(m_xflowWeekSlotDayMonday); break;
		case DEVIO_TIME_ZONE_ID_DAY_TUESDAY: weekDay = static_cast<BYTE>(m_xflowWeekSlotDayTuesday); break;
		case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY: weekDay = static_cast<BYTE>(m_xflowWeekSlotDayWednesday); break;
		case DEVIO_TIME_ZONE_ID_DAY_THURSDAY: weekDay = static_cast<BYTE>(m_xflowWeekSlotDayThursday); break;
		case DEVIO_TIME_ZONE_ID_DAY_FRIDAY: weekDay = static_cast<BYTE>(m_xflowWeekSlotDayFriday); break;
		case DEVIO_TIME_ZONE_ID_DAY_SATURDAY: weekDay = static_cast<BYTE>(m_xflowWeekSlotDaySaturday); break;
		case DEVIO_TIME_ZONE_ID_DAY_EVERYDAY: weekDay = static_cast<BYTE>(m_xflowWeekSlotDayEveryday); break;
	}

	PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = pDay->pFirstTimePeriod;
	while ( pTimePeriod )
	{
		unsigned long weekSlotId;
		std::stringstream ssId;
		ssId << pTimePeriod->achName;
		ssId >> weekSlotId;
		if ( !ssId )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad time period id %s", pTimePeriod->achIDTimePeriod);
			setState( DEVIO_BAD_PARAMETERS );
			return false;
		}

		m_xflowWeekSlots[weekSlotId].weekDay |= weekDay;
		m_xflowWeekSlots[weekSlotId].pTimePeriod = pTimePeriod;

		pTimePeriod = pTimePeriod->pNextTimePeriod;
	}

	return true;
}

VOID DevIOIENapbusActionWriteFile::writeXflowWeekName(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowWeekName;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Writing week name table");

	// Démarrer l'action d'écriture de la table des programmes hebdomadaires
	m_putXflowWeekNameTableAction.start(equipment);
	m_active = m_putXflowWeekNameTableAction.active();

	if ( !m_active )
	{
		setState( m_putXflowWeekNameTableAction.getState() );
	}
}

VOID DevIOIENapbusActionWriteFile::processXflowWeekName(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action d'écriture de la table des programmes hebdomadaires
	m_putXflowWeekNameTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_putXflowWeekNameTableAction.active();
	if ( m_active ) return;

	// L'action d'écriture de la table des programmes hebdomadaires est terminée
	if ( m_putXflowWeekNameTableAction.getState() != DEVIO_OK )
	{
		setState( m_putXflowWeekNameTableAction.getState() );
		return;
	}

	// Ecrire la table des plages hebdomadaires
	writeXflowWeekSlot(equipment);
}

VOID DevIOIENapbusActionWriteFile::writeXflowWeekSlot(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowWeekSlot;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Writing week slot table");

	// Démarrer l'action d'écriture de la table des plages hebdomadaires
	m_putXflowWeekSlotTableAction.start(equipment);
	m_active = m_putXflowWeekSlotTableAction.active();

	if ( !m_active )
	{
		setState( m_putXflowWeekSlotTableAction.getState() );
	}
}

VOID DevIOIENapbusActionWriteFile::processXflowWeekSlot(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action d'écriture de la table des plages hebdomadaires
	m_putXflowWeekSlotTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_putXflowWeekSlotTableAction.active();
	if ( m_active ) return;

	// L'action d'écriture de la table des plages hebdomadaires est terminée
	if ( m_putXflowWeekSlotTableAction.getState() != DEVIO_OK )
	{
		setState( m_putXflowWeekSlotTableAction.getState() );
		return;
	}

	// Ecrire la table des programmes annuels
	writeXflowYearName(equipment);
}

VOID DevIOIENapbusActionWriteFile::writeXflowYearName(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowYearName;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Writing year name table");

	// Démarrer l'action d'écriture de la table des programmes annuels
	m_putXflowYearNameTableAction.start(equipment);
	m_active = m_putXflowYearNameTableAction.active();

	if ( !m_active )
	{
		setState( m_putXflowYearNameTableAction.getState() );
	}
}

VOID DevIOIENapbusActionWriteFile::processXflowYearName(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action d'écriture de la table des programmes annuels
	m_putXflowYearNameTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_putXflowYearNameTableAction.active();
	if ( m_active ) return;

	// L'action d'écriture de la table des programmes annuels est terminée
	if ( m_putXflowYearNameTableAction.getState() != DEVIO_OK )
	{
		setState( m_putXflowYearNameTableAction.getState() );
		return;
	}

	// Ecrire la table des plages annuelles
	writeXflowYearSlot(equipment);
}

VOID DevIOIENapbusActionWriteFile::writeXflowYearSlot(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowYearSlot;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Writing year slot table");

	// Démarrer l'action d'écriture de la table des plages annuelles
	m_putXflowYearSlotTableAction.start(equipment);
	m_active = m_putXflowYearSlotTableAction.active();

	if ( !m_active )
	{
		setState( m_putXflowYearSlotTableAction.getState() );
	}
}

VOID DevIOIENapbusActionWriteFile::processXflowYearSlot(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action d'écriture de la table des plages annuelles
	m_putXflowYearSlotTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_putXflowYearSlotTableAction.active();
	if ( m_active ) return;

	// L'action d'écriture de la table des plages annuelles est terminée
	if ( m_putXflowYearSlotTableAction.getState() != DEVIO_OK )
	{
		setState( m_putXflowYearSlotTableAction.getState() );
		return;
	}

	setState( DEVIO_OK );
}

VOID DevIOIENapbusActionWriteFile::parseTbcPlannings(DevIOIENapbusEquipment & equipment)
{
	for ( long dayId = 0; dayId != 7; ++dayId )
	{
		m_putTbcScheduleTableAction.setDataType(m_tbcScheduleDaySlotsColumnIndex + dayId, DevIOIENapbusPduValue::TypeLHeure, static_cast<USHORT>(m_tbcScheduleSlotsSize));
	}

	for ( long exceptionId = 0; exceptionId != 8; ++exceptionId )
	{
		m_putTbcScheduleTableAction.setDataType(m_tbcScheduleExceptionStartColumnIndex + exceptionId, DevIOIENapbusPduValue::TypeDateJ, static_cast<USHORT>(m_tbcScheduleDateSize));
		m_putTbcScheduleTableAction.setDataType(m_tbcScheduleExceptionStopColumnIndex + exceptionId, DevIOIENapbusPduValue::TypeDateJ, static_cast<USHORT>(m_tbcScheduleDateSize));
		m_putTbcScheduleTableAction.setDataType(m_tbcScheduleExceptionSlotsColumnIndex + exceptionId, DevIOIENapbusPduValue::TypeLHeure, static_cast<USHORT>(m_tbcScheduleSlotsSize));
	}

	PDEVIO_TIME_ZONE_PLANNING pPlanning = m_fileOrder->pFirstPlanning;
	while ( pPlanning )
	{
		unsigned long scheduleLine;
		std::string idPrefix;
		std::stringstream ssId;
		ssId << pPlanning->achName;
		ssId >> scheduleLine;
		if ( !ssId )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad planning id %s", pPlanning->achIDPlanning);
			setState( DEVIO_BAD_PARAMETERS );
			return;
		}

		PDEVIO_TIME_ZONE_DAY pDay = pPlanning->pFirstDay;
		while ( pDay )
		{
			BYTE dayId = 0;
			switch ( pDay->eIDDay )
			{
				case DEVIO_TIME_ZONE_ID_DAY_MONDAY: dayId = 0; break;
				case DEVIO_TIME_ZONE_ID_DAY_TUESDAY: dayId = 1; break;
				case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY: dayId = 2; break;
				case DEVIO_TIME_ZONE_ID_DAY_THURSDAY: dayId = 3; break;
				case DEVIO_TIME_ZONE_ID_DAY_FRIDAY: dayId = 4; break;
				case DEVIO_TIME_ZONE_ID_DAY_SATURDAY: dayId = 5; break;
				case DEVIO_TIME_ZONE_ID_DAY_SUNDAY: dayId = 6; break;
				default:
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad day in planning %s", pPlanning->achIDPlanning);
					setState( DEVIO_BAD_PARAMETERS );
					return;
				}
			}

			std::string scheduleExceptionSlots = parseTbcDay( pDay );
			if ( scheduleExceptionSlots.empty() ) return;

			m_putTbcScheduleTableAction.setValue(m_tbcScheduleDaySlotsColumnIndex + dayId, scheduleLine, scheduleExceptionSlots);

			pDay = pDay->pNextDay;
		}

		PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = pPlanning->pFirstExceptionPeriod;
		while ( pExceptionPeriod )
		{
			unsigned long exceptionId;
			USHORT startYear, stopYear;
			std::stringstream ssId;
			ssId << pExceptionPeriod->achName;
			ssId >> exceptionId >> startYear >> stopYear;
			if ( !ssId || exceptionId < 1 || exceptionId > 8 )
			{
				DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad exception period id %s", pExceptionPeriod->achIDExceptionPeriod);
				setState( DEVIO_BAD_PARAMETERS );
				return;
			}

			--exceptionId;

			std::string scheduleExceptionStart;
			scheduleExceptionStart += static_cast<char>(startYear);
			scheduleExceptionStart += static_cast<char>(pExceptionPeriod->usStartMonth);
			scheduleExceptionStart += static_cast<char>(pExceptionPeriod->usStartDay);
			m_putTbcScheduleTableAction.setValue(m_tbcScheduleExceptionStartColumnIndex + exceptionId, scheduleLine, scheduleExceptionStart);

			std::string scheduleExceptionStop;
			scheduleExceptionStop = static_cast<char>(stopYear);
			scheduleExceptionStop += static_cast<char>(pExceptionPeriod->usStopMonth);
			scheduleExceptionStop += static_cast<char>(pExceptionPeriod->usStopDay);
			m_putTbcScheduleTableAction.setValue(m_tbcScheduleExceptionStopColumnIndex + exceptionId, scheduleLine, scheduleExceptionStop);

			if ( pExceptionPeriod->usNbDays > 0 )
			{
				if ( pExceptionPeriod->usNbDays > 1 || pExceptionPeriod->pFirstDay->eIDDay != DEVIO_TIME_ZONE_ID_DAY_EVERYDAY )
				{
					DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad day in exception period %s", pExceptionPeriod->achIDExceptionPeriod);
					setState( DEVIO_BAD_PARAMETERS );
					return;
				}

				std::string scheduleExceptionSlots = parseTbcDay( pExceptionPeriod->pFirstDay );
				if ( scheduleExceptionSlots.empty() ) return;

				m_putTbcScheduleTableAction.setValue(m_tbcScheduleExceptionSlotsColumnIndex + exceptionId, scheduleLine, scheduleExceptionSlots);
			}

			pExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
		}

		pPlanning = pPlanning->pNextPlanning;
	}

	// Ecrire la table des programmes horaires
	writeTbcSchedule(equipment);
}

std::string DevIOIENapbusActionWriteFile::parseTbcDay(PDEVIO_TIME_ZONE_DAY pDay)
{
	if ( pDay->usNbTimePeriods != 5 )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad number (%d) of time periods", pDay->usNbTimePeriods);
		setState( DEVIO_BAD_PARAMETERS );
		return "";
	}

	std::string scheduleExceptionSlots;
	scheduleExceptionSlots.resize( m_tbcScheduleSlotsSize );

	bool slotDefined[] = {false, false, false, false, false};

	PDEVIO_TIME_ZONE_TIME_PERIOD pTimePeriod = pDay->pFirstTimePeriod;
	while ( pTimePeriod )
	{
		unsigned long slot;
		std::stringstream ssId;
		ssId << pTimePeriod->achName;
		ssId >> slot;
		if ( !ssId || slot < 1 || slot > 5 )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad time period id %s", pTimePeriod->achIDTimePeriod);
			setState( DEVIO_BAD_PARAMETERS );
			return "";
		}

		--slot;

		const unsigned long slotSize = 4;
		char * scheduleExceptionSlot = const_cast<char *>(scheduleExceptionSlots.data() + slot * slotSize);

		scheduleExceptionSlot[0] = static_cast<char>(pTimePeriod->usStartHour);
		scheduleExceptionSlot[1] = static_cast<char>(pTimePeriod->usStartMinute);
		scheduleExceptionSlot[2] = static_cast<char>(pTimePeriod->usStopHour);
		scheduleExceptionSlot[3] = static_cast<char>(pTimePeriod->usStopMinute);

		slotDefined[slot] = true;

		pTimePeriod = pTimePeriod->pNextTimePeriod;
	}

	for ( long slot = 0; slot != 5; ++slot )
	{
		if ( !slotDefined[slot] )
		{
			DevIOScreenMsg(DEVIO_SCR_RED, "\n Time period %d not defined", slot + 1);
			setState( DEVIO_BAD_PARAMETERS );
			return "";
		}
	}

	return scheduleExceptionSlots;
}

VOID DevIOIENapbusActionWriteFile::writeTbcSchedule(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionTbcSchedule;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Writing schedule table");

	// Démarrer l'action d'écriture de la table des programmes horaires
	m_putTbcScheduleTableAction.start(equipment);
	m_active = m_putTbcScheduleTableAction.active();

	if ( !m_active )
	{
		setState( m_putTbcScheduleTableAction.getState() );
	}
}

VOID DevIOIENapbusActionWriteFile::processTbcSchedule(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action d'écriture de la table des programmes horaires
	m_putTbcScheduleTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_putTbcScheduleTableAction.active();
	if ( m_active ) return;

	// L'action d'écriture de la table des programmes horaires est terminée
	if ( m_putTbcScheduleTableAction.getState() != DEVIO_OK )
	{
		setState( m_putTbcScheduleTableAction.getState() );
		return;
	}

	setState( DEVIO_OK );
}
