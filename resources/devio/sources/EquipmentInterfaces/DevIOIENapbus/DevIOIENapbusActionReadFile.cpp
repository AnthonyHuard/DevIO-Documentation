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
#include "DevIOIENapbusActionReadFile.h"
#include <sstream>

//-----------------------------------------------------------------------------
// class DevIOIENapbusActionReadFile
//-----------------------------------------------------------------------------
DevIOIENapbusActionReadFile::DevIOIENapbusActionReadFile(
	DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest
	)
	: DevIOIENapbusActionReadWriteFile(fileRequest)
	, m_getXflowWeekNameTableAction(m_xflowWeekNameTableIndex)
	, m_getXflowWeekSlotTableAction(m_xflowWeekSlotTableIndex)
	, m_getXflowYearNameTableAction(m_xflowYearNameTableIndex)
	, m_getXflowYearSlotTableAction(m_xflowYearSlotTableIndex)
	, m_getTbcScheduleTableAction(m_tbcScheduleTableIndex)
{
}

VOID DevIOIENapbusActionReadFile::start(DevIOIENapbusEquipment & equipment)
{
	// Verifier que les conditions de lecture sont remplies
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

	if (m_fileRequest->usTypeIO != DEVIO_INPUT &&
		m_fileRequest->usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Bad IO Type for input");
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

VOID DevIOIENapbusActionReadFile::processEvent(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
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

VOID DevIOIENapbusActionReadFile::readPlanningFile(DevIOIENapbusEquipment & equipment)
{
	USHORT usErreur = DevIOTimeZoneReadFile( (PCSTR) m_fileRequest->sFile.aucDirFileSource,
		&m_fileOrder,
		TRUE );
	if ( usErreur != DEVIO_OK )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't read file %s", m_fileRequest->sFile.aucDirFileSource);
		setState( usErreur );
		return;
	}

	readPlanningTables(equipment);
}

VOID DevIOIENapbusActionReadFile::readPlanningTables(DevIOIENapbusEquipment & equipment)
{
	if ( equipment.typeIs("XFLOW") )
	{
		readXflowWeekName(equipment);
	}
	else if ( equipment.typeIs("TBC") )
	{
		readTbcSchedule(equipment);
	}
	else
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Error: unknown equipment type");
		setState( DEVIO_BAD_CONFIG );
	}
}

VOID DevIOIENapbusActionReadFile::readXflowWeekName(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowWeekName;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading week name table");

	// Créer l'action de lecture de la table des programmes hebdomadaires

	// Colonne Nom
	std::string weekName;
	m_getXflowWeekNameTableAction.setCompatibleDataType(m_xflowWeekNameNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, weekName, static_cast<USHORT>(m_xflowWeekNameNameColumnSize));

	// Colonne Unité
	std::string weekUnit;
	m_getXflowWeekNameTableAction.setCompatibleDataType(m_xflowWeekNameUnitColumnIndex, DevIOIENapbusPduValue::TypePString, weekUnit, static_cast<USHORT>(m_longStringColumnMaxSize));

	// Colonne Valeur par défaut
	USHORT weekValue;
	m_getXflowWeekNameTableAction.setCompatibleDataType(m_xflowWeekNameValueColumnIndex, DevIOIENapbusPduValue::TypeWord, weekValue);

	// Démarrer l'action de lecture de la table des programmes hebdomadaires
	m_getXflowWeekNameTableAction.start(equipment);
	m_active = m_getXflowWeekNameTableAction.active();

	if ( !m_active )
	{
		setState( m_getXflowWeekNameTableAction.getState() );
	}
}

VOID DevIOIENapbusActionReadFile::processXflowWeekName(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des programmes hebdomadaires
	m_getXflowWeekNameTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getXflowWeekNameTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des programmes hebdomadaires est terminée
	if ( m_getXflowWeekNameTableAction.getState() != DEVIO_OK )
	{
		setState( m_getXflowWeekNameTableAction.getState() );
		return;
	}

	// Lire la table des plages hebdomadaires
	readXflowWeekSlot(equipment);
}

VOID DevIOIENapbusActionReadFile::readXflowWeekSlot(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowWeekSlot;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading week slot table");

	// Créer l'action de lecture de la table des plages hebdomadaires

	// Colonne Nom
	std::string weekSlotName;
	m_getXflowWeekSlotTableAction.setCompatibleDataType(m_xflowWeekSlotNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, weekSlotName, static_cast<USHORT>(m_xflowWeekNameNameColumnSize));

	// Colonne Nom du programme
	std::string weekSlotProg;
	m_getXflowWeekSlotTableAction.setCompatibleDataType(m_xflowWeekSlotProgColumnIndex, DevIOIENapbusPduValue::TypeStrin0, weekSlotProg, static_cast<USHORT>(m_xflowWeekNameNameColumnSize));

	// Colonne Valeur
	USHORT weekSlotValue;
	m_getXflowWeekSlotTableAction.setCompatibleDataType(m_xflowWeekSlotValueColumnIndex, DevIOIENapbusPduValue::TypeWord, weekSlotValue);

	// Colonne Jour
	BYTE weekDay;
	m_getXflowWeekSlotTableAction.setCompatibleDataType(m_xflowWeekSlotDayColumnIndex, DevIOIENapbusPduValue::TypeByte, weekDay);

	// Colonne Heure de début
	BYTE weekStartHour;
	m_getXflowWeekSlotTableAction.setCompatibleDataType(m_xflowWeekSlotStartHourColumnIndex, DevIOIENapbusPduValue::TypeByte, weekStartHour);

	// Colonne Minute de début
	BYTE weekStartMin;
	m_getXflowWeekSlotTableAction.setCompatibleDataType(m_xflowWeekSlotStartMinColumnIndex, DevIOIENapbusPduValue::TypeByte, weekStartMin);

	// Colonne Heure de fin
	BYTE weekStopHour;
	m_getXflowWeekSlotTableAction.setCompatibleDataType(m_xflowWeekSlotStopHourColumnIndex, DevIOIENapbusPduValue::TypeByte, weekStopHour);

	// Colonne Minute de fin
	BYTE weekStopMin;
	m_getXflowWeekSlotTableAction.setCompatibleDataType(m_xflowWeekSlotStopMinColumnIndex, DevIOIENapbusPduValue::TypeByte, weekStopMin);

	// Démarrer l'action de lecture de la table des plages hebdomadaires
	m_getXflowWeekSlotTableAction.start(equipment);
	m_active = m_getXflowWeekSlotTableAction.active();

	if ( !m_active )
	{
		setState( m_getXflowWeekSlotTableAction.getState() );
	}
}

VOID DevIOIENapbusActionReadFile::processXflowWeekSlot(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des plages hebdomadaires
	m_getXflowWeekSlotTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getXflowWeekSlotTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des plages hebdomadaires est terminée
	if ( m_getXflowWeekSlotTableAction.getState() != DEVIO_OK )
	{
		setState( m_getXflowWeekSlotTableAction.getState() );
		return;
	}

	// Lire la table des programmes annuels
	readXflowYearName(equipment);
}

VOID DevIOIENapbusActionReadFile::readXflowYearName(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowYearName;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading year name table");

	// Créer l'action de lecture de la table des programmes annuels

	// Colonne Nom
	std::string yearName;
	m_getXflowYearNameTableAction.setCompatibleDataType(m_xflowYearNameNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, yearName, static_cast<USHORT>(m_xflowWeekNameNameColumnSize));

	// Colonne Nom du programme par défaut
	std::string yearWeek;
	m_getXflowYearNameTableAction.setCompatibleDataType(m_xflowYearNameWeekColumnIndex, DevIOIENapbusPduValue::TypeStrin0, yearWeek, static_cast<USHORT>(m_xflowWeekNameNameColumnSize));

	// Démarrer l'action de lecture de la table des programmes annuels
	m_getXflowYearNameTableAction.start(equipment);
	m_active = m_getXflowYearNameTableAction.active();

	if ( !m_active )
	{
		setState( m_getXflowYearNameTableAction.getState() );
	}
}

VOID DevIOIENapbusActionReadFile::processXflowYearName(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des programmes annuels
	m_getXflowYearNameTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getXflowYearNameTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des programmes annuels est terminée
	if ( m_getXflowYearNameTableAction.getState() != DEVIO_OK )
	{
		setState( m_getXflowYearNameTableAction.getState() );
		return;
	}

	// Lire la table des plages annuelles
	readXflowYearSlot(equipment);
}

VOID DevIOIENapbusActionReadFile::readXflowYearSlot(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionXflowYearSlot;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading year slot table");

	// Créer l'action de lecture de la table des plages annuelles

	// Colonne Nom
	std::string yearSlotName;
	m_getXflowYearSlotTableAction.setCompatibleDataType(m_xflowYearSlotNameColumnIndex, DevIOIENapbusPduValue::TypeStrin0, yearSlotName, static_cast<USHORT>(m_xflowWeekNameNameColumnSize));

	// Colonne Nom du programme
	std::string yearSlotProg;
	m_getXflowYearSlotTableAction.setCompatibleDataType(m_xflowYearSlotProgColumnIndex, DevIOIENapbusPduValue::TypeStrin0, yearSlotProg, static_cast<USHORT>(m_xflowWeekNameNameColumnSize));

	// Colonne Mois de début
	USHORT yearSlotStartMonth;
	m_getXflowYearSlotTableAction.setCompatibleDataType(m_xflowYearSlotStartMonthColumnIndex, DevIOIENapbusPduValue::TypeWord, yearSlotStartMonth);

	// Colonne Jour de début
	USHORT yearSlotStartDay;
	m_getXflowYearSlotTableAction.setCompatibleDataType(m_xflowYearSlotStartDayColumnIndex, DevIOIENapbusPduValue::TypeWord, yearSlotStartDay);

	// Colonne Mois de fin
	USHORT yearSlotStopMonth;
	m_getXflowYearSlotTableAction.setCompatibleDataType(m_xflowYearSlotStopMonthColumnIndex, DevIOIENapbusPduValue::TypeWord, yearSlotStopMonth);

	// Colonne Jour de fin
	USHORT yearSlotStopDay;
	m_getXflowYearSlotTableAction.setCompatibleDataType(m_xflowYearSlotStopDayColumnIndex, DevIOIENapbusPduValue::TypeWord, yearSlotStopDay);

	// Colonne Année
	USHORT yearSlotYear;
	m_getXflowYearSlotTableAction.setCompatibleDataType(m_xflowYearSlotYearColumnIndex, DevIOIENapbusPduValue::TypeWord, yearSlotYear);

	// Colonne Valeur
	std::string yearSlotValue;
	m_getXflowYearSlotTableAction.setCompatibleDataType(m_xflowYearSlotValueColumnIndex, DevIOIENapbusPduValue::TypeStrin0, yearSlotValue, static_cast<USHORT>(m_xflowWeekNameNameColumnSize));

	// Démarrer l'action de lecture de la table des plages annuelles
	m_getXflowYearSlotTableAction.start(equipment);
	m_active = m_getXflowYearSlotTableAction.active();

	if ( !m_active )
	{
		setState( m_getXflowYearSlotTableAction.getState() );
	}
}

VOID DevIOIENapbusActionReadFile::processXflowYearSlot(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des plages annuelles
	m_getXflowYearSlotTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getXflowYearSlotTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des plages annuelles est terminée
	if ( m_getXflowYearSlotTableAction.getState() != DEVIO_OK )
	{
		setState( m_getXflowYearSlotTableAction.getState() );
		return;
	}

	// Analyser les tables lues
	parseXflowTables(equipment);
}

VOID DevIOIENapbusActionReadFile::parseXflowTables(const DevIOIENapbusEquipment & equipment)
{
	parseXflowWeekNames(equipment);
	parseXflowYearNames(equipment);
	writePlanningFile(equipment);

	setState( DEVIO_OK );
}

VOID DevIOIENapbusActionReadFile::parseXflowWeekNames(const DevIOIENapbusEquipment & equipment)
{
	for ( long weekNameLine = 0; weekNameLine < m_getXflowWeekNameTableAction.nbLine(); ++weekNameLine )
	{
		std::string weekName;
		m_getXflowWeekNameTableAction.getValue(m_xflowWeekNameNameColumnIndex, weekNameLine, weekName);

		std::string weekUnit;
		m_getXflowWeekNameTableAction.getValue(m_xflowWeekNameUnitColumnIndex, weekNameLine, weekUnit);

		USHORT weekValue;
		m_getXflowWeekNameTableAction.getValue(m_xflowWeekNameValueColumnIndex, weekNameLine, weekValue);

		PDevIOIENapbusReadPlanning planning( new DevIOIENapbusReadPlanning( weekNameLine,
			weekName,
			weekUnit,
			weekValue ));

		m_plannings.push_back( planning );

		parseXflowWeekSlots(equipment, *planning, weekName);
	}
}

VOID DevIOIENapbusActionReadFile::parseXflowYearNames(const DevIOIENapbusEquipment & equipment)
{
	for ( long yearNameLine = 0; yearNameLine < m_getXflowYearNameTableAction.nbLine(); ++yearNameLine )
	{
		std::string yearName;
		m_getXflowYearNameTableAction.getValue(m_xflowYearNameNameColumnIndex, yearNameLine, yearName);

		std::string yearWeek;
		m_getXflowYearNameTableAction.getValue(m_xflowYearNameWeekColumnIndex, yearNameLine, yearWeek);

		if ( yearWeek.empty() )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Year name %s ignored: no default week name",
				yearName.c_str() );
			continue;
		}

		long weekNameLine = findXflowWeekName(yearWeek);
		if ( weekNameLine == m_getXflowWeekNameTableAction.nbLine() )
		{
			DevIOScreenMsg(DEVIO_SCR_RED,
				"\n Week name %s not found in table week name",
				yearWeek.c_str() );
			continue;
		}

		std::string weekUnit;
		m_getXflowWeekNameTableAction.getValue(m_xflowWeekNameUnitColumnIndex, weekNameLine, weekUnit);

		USHORT weekValue;
		m_getXflowWeekNameTableAction.getValue(m_xflowWeekNameValueColumnIndex, weekNameLine, weekValue);

		PDevIOIENapbusReadPlanning planning( new DevIOIENapbusReadPlanning( yearNameLine,
			weekNameLine,
			yearName,
			weekUnit,
			weekValue ));

		m_plannings.push_back( planning );

		parseXflowWeekSlots(equipment, *planning, yearWeek);

		for ( long yearSlotLine = 0; yearSlotLine < m_getXflowYearSlotTableAction.nbLine(); ++yearSlotLine )
		{
			std::string yearSlotProg;
			m_getXflowYearSlotTableAction.getValue(m_xflowYearSlotProgColumnIndex, yearSlotLine, yearSlotProg);

			if ( yearSlotProg != yearName ) continue;

			std::string yearSlotName;
			m_getXflowYearSlotTableAction.getValue(m_xflowYearSlotNameColumnIndex, yearSlotLine, yearSlotName);

			USHORT yearSlotYear;
			m_getXflowYearSlotTableAction.getValue(m_xflowYearSlotYearColumnIndex, yearSlotLine, yearSlotYear);

			if ( yearSlotYear != m_xflowYearSlotYearAll )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\n Year slot %s.%s ignored: defined only for year %d",
					yearName.c_str(), yearSlotName.c_str(), 2000 + yearSlotYear );
				continue;
			}

			std::string yearSlotValue;
			m_getXflowYearSlotTableAction.getValue(m_xflowYearSlotValueColumnIndex, yearSlotLine, yearSlotValue);

			USHORT yearSlotStartMonth;
			m_getXflowYearSlotTableAction.getValue(m_xflowYearSlotStartMonthColumnIndex, yearSlotLine, yearSlotStartMonth);

			USHORT yearSlotStartDay;
			m_getXflowYearSlotTableAction.getValue(m_xflowYearSlotStartDayColumnIndex, yearSlotLine, yearSlotStartDay);

			USHORT yearSlotStopMonth;
			m_getXflowYearSlotTableAction.getValue(m_xflowYearSlotStopMonthColumnIndex, yearSlotLine, yearSlotStopMonth);

			USHORT yearSlotStopDay;
			m_getXflowYearSlotTableAction.getValue(m_xflowYearSlotStopDayColumnIndex, yearSlotLine, yearSlotStopDay);

			PDevIOIENapbusReadPlanningException exception( new DevIOIENapbusReadPlanningException(
				yearSlotLine,
				yearSlotName,
				yearSlotStartMonth,
				yearSlotStartDay,
				yearSlotStopMonth,
				yearSlotStopDay ));

			planning->addException( exception );

			parseXflowWeekSlots(equipment, *exception, yearSlotValue);
		}
	}
}

VOID DevIOIENapbusActionReadFile::parseXflowWeekSlots(const DevIOIENapbusEquipment & equipment, DevIOIENapbusReadPlanningDays & days, const std::string & weekName)
{
	for ( long weekSlotLine = 0; weekSlotLine < m_getXflowWeekSlotTableAction.nbLine(); ++weekSlotLine )
	{
		std::string weekSlotProg;
		m_getXflowWeekSlotTableAction.getValue(m_xflowWeekSlotProgColumnIndex, weekSlotLine, weekSlotProg);

		if ( weekSlotProg != weekName ) continue;

		std::string weekSlotName;
		m_getXflowWeekSlotTableAction.getValue(m_xflowWeekSlotNameColumnIndex, weekSlotLine, weekSlotName);

		USHORT weekSlotValue;
		m_getXflowWeekSlotTableAction.getValue(m_xflowWeekSlotValueColumnIndex, weekSlotLine, weekSlotValue);

		BYTE weekDay;
		m_getXflowWeekSlotTableAction.getValue(m_xflowWeekSlotDayColumnIndex, weekSlotLine, weekDay);

		BYTE weekStartHour;
		m_getXflowWeekSlotTableAction.getValue(m_xflowWeekSlotStartHourColumnIndex, weekSlotLine, weekStartHour);

		BYTE weekStartMin;
		m_getXflowWeekSlotTableAction.getValue(m_xflowWeekSlotStartMinColumnIndex, weekSlotLine, weekStartMin);

		BYTE weekStopHour;
		m_getXflowWeekSlotTableAction.getValue(m_xflowWeekSlotStopHourColumnIndex, weekSlotLine, weekStopHour);

		BYTE weekStopMin;
		m_getXflowWeekSlotTableAction.getValue(m_xflowWeekSlotStopMinColumnIndex, weekSlotLine, weekStopMin);

		DevIOIENapbusReadPlanningTimePeriod timePeriod(weekSlotLine,
			weekSlotName,
			weekSlotValue,
			weekStartHour,
			weekStartMin,
			weekStopHour,
			weekStopMin);

		days.addTimePeriod(weekDay, timePeriod);
	}
}

long DevIOIENapbusActionReadFile::findXflowWeekName(const std::string & searchedName) const
{
	long line = 0;

	for ( line = 0; line < m_getXflowWeekNameTableAction.nbLine(); ++line )
	{
		std::string varName;
		m_getXflowWeekNameTableAction.getValue(m_xflowWeekNameNameColumnIndex, line, varName);

		if ( varName == searchedName ) return line;
	}

	return line; // == m_getXflowWeekNameTableAction.nbLine()
}

VOID DevIOIENapbusActionReadFile::readTbcSchedule(DevIOIENapbusEquipment & equipment)
{
	m_subAction = SubActionTbcSchedule;

	DevIOScreenMsg(DEVIO_SCR_BLACK, "\n Reading schedule table");

	// Créer l'action de lecture de la table des programmes horaires

	for ( long day = 0; day != 7; ++day )
	{
		// Colonne Liste horaire
		std::string scheduleDaySlots;
		m_getTbcScheduleTableAction.setCompatibleDataType(m_tbcScheduleDaySlotsColumnIndex + day, DevIOIENapbusPduValue::TypeLHeure, scheduleDaySlots, static_cast<USHORT>(m_tbcScheduleSlotsSize));
	}

	for ( long exception = 0; exception != 8; ++exception )
	{
		// Colonne Nom
		std::string scheduleExceptionName;
		m_getTbcScheduleTableAction.setCompatibleDataType(m_tbcScheduleExceptionNameColumnIndex + exception, DevIOIENapbusPduValue::TypeStrin0, scheduleExceptionName, static_cast<USHORT>(m_tbcScheduleExceptionNameColumnSize));

		// Colonne Liste horaire
		std::string scheduleExceptionSlots;
		m_getTbcScheduleTableAction.setCompatibleDataType(m_tbcScheduleExceptionSlotsColumnIndex + exception, DevIOIENapbusPduValue::TypeLHeure, scheduleExceptionSlots, static_cast<USHORT>(m_tbcScheduleSlotsSize));

		// Colonne Date de début
		std::string scheduleExceptionStart;
		m_getTbcScheduleTableAction.setCompatibleDataType(m_tbcScheduleExceptionStartColumnIndex + exception, DevIOIENapbusPduValue::TypeDateJ, scheduleExceptionStart, static_cast<USHORT>(m_tbcScheduleDateSize));

		// Colonne Date de fin
		std::string scheduleExceptionStop;
		m_getTbcScheduleTableAction.setCompatibleDataType(m_tbcScheduleExceptionStopColumnIndex + exception, DevIOIENapbusPduValue::TypeDateJ, scheduleExceptionStop, static_cast<USHORT>(m_tbcScheduleDateSize));
	}

	// Démarrer l'action de lecture de la table des programmes horaires
	m_getTbcScheduleTableAction.start(equipment);
	m_active = m_getTbcScheduleTableAction.active();

	if ( !m_active )
	{
		setState( m_getTbcScheduleTableAction.getState() );
	}
}

VOID DevIOIENapbusActionReadFile::processTbcSchedule(DevIOIENapbusEquipment & equipment, PDevIOIENapbusSendReceive pModbusEvent)
{
	// Poursuivre l'action de lecture de la table des programmes horaires
	m_getTbcScheduleTableAction.processEvent(equipment, pModbusEvent);
	m_active = m_getTbcScheduleTableAction.active();
	if ( m_active ) return;

	// L'action de lecture de la table des programmes horaires est terminée
	if ( m_getTbcScheduleTableAction.getState() != DEVIO_OK )
	{
		setState( m_getTbcScheduleTableAction.getState() );
		return;
	}

	// Analyser les tables lues
	parseTbcSchedule(equipment);
}

VOID DevIOIENapbusActionReadFile::parseTbcSchedule(const DevIOIENapbusEquipment & equipment)
{
	for ( long scheduleLine = 1; scheduleLine < m_getTbcScheduleTableAction.nbLine(); ++scheduleLine )
	{
		PDevIOIENapbusReadPlanning planning( new DevIOIENapbusReadPlanning(scheduleLine) );

		m_plannings.push_back( planning );

		for ( long day = 0; day != 7; ++day )
		{
			std::string scheduleDaySlots;
			m_getTbcScheduleTableAction.getValue(m_tbcScheduleDaySlotsColumnIndex + day, scheduleLine, scheduleDaySlots);

			if ( scheduleDaySlots.size() != m_tbcScheduleSlotsSize )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\n Schedule day P%d[%d] ignored: bad slot size",
					scheduleLine + 1, day + 1 );
				continue;
			}

			planning->addTimePeriod(day, scheduleDaySlots);
		}

		for ( long exceptionId = 0; exceptionId != 8; ++exceptionId )
		{
			std::string scheduleExceptionName;
			m_getTbcScheduleTableAction.getValue(m_tbcScheduleExceptionNameColumnIndex + exceptionId, scheduleLine, scheduleExceptionName);

			std::string scheduleExceptionStart;
			m_getTbcScheduleTableAction.getValue(m_tbcScheduleExceptionStartColumnIndex + exceptionId, scheduleLine, scheduleExceptionStart);

			if ( scheduleExceptionStart.size() != m_tbcScheduleDateSize )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\n Schedule exceptionId P%d[%s] ignored: bad start date size",
					scheduleLine + 1, scheduleExceptionName.c_str() );
				continue;
			}

			std::string scheduleExceptionStop;
			m_getTbcScheduleTableAction.getValue(m_tbcScheduleExceptionStopColumnIndex + exceptionId, scheduleLine, scheduleExceptionStop);

			if ( scheduleExceptionStop.size() != m_tbcScheduleDateSize )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\n Schedule exceptionId P%d[%s] ignored: bad stop date size",
					scheduleLine + 1, scheduleExceptionName.c_str() );
				continue;
			}

			PDevIOIENapbusReadPlanningException exception( new DevIOIENapbusReadPlanningException(
				exceptionId,
				scheduleExceptionName,
				scheduleExceptionStart,
				scheduleExceptionStop ));

			planning->addException( exception );

			std::string scheduleExceptionSlots;
			m_getTbcScheduleTableAction.getValue(m_tbcScheduleExceptionSlotsColumnIndex + exceptionId, scheduleLine, scheduleExceptionSlots);

			if ( scheduleExceptionSlots.size() != m_tbcScheduleSlotsSize )
			{
				DevIOScreenMsg(DEVIO_SCR_RED,
					"\n Schedule exceptionId P%d[%s] ignored: bad slot size",
					scheduleLine + 1, scheduleExceptionName.c_str() );
				continue;
			}

			exception->addTimePeriod(scheduleExceptionSlots);
		}
	}

	writePlanningFile(equipment);

	setState( DEVIO_OK );
}

VOID DevIOIENapbusActionReadFile::writePlanningFile(const DevIOIENapbusEquipment & equipment)
{
	long planningId = 1;

	for ( PPlannings::const_iterator it = m_plannings.begin(); it != m_plannings.end(); ++it )
	{
		USHORT usErreur = (*it)->addToFileOrder(m_fileOrder, planningId++);
		if ( usErreur != DEVIO_OK )
		{
			setState( usErreur );
			return;
		}
	}

	USHORT usErreur = DevIOTimeZoneWriteFile( (PCSTR) m_fileRequest->sFile.aucDirFileSource, m_fileOrder );
	if ( usErreur != DEVIO_OK )
	{
		DevIOScreenMsg(DEVIO_SCR_RED, "\n Can't write file %s", m_fileRequest->sFile.aucDirFileSource);
		setState( usErreur );
		return;
	}
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusReadPlanningUtil
//-----------------------------------------------------------------------------
std::string DevIOIENapbusReadPlanningUtil::idString(long id)
{
	std::ostringstream osId;
	osId << id;
	return osId.str();
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusReadPlanningDays
//-----------------------------------------------------------------------------
bool DevIOIENapbusReadPlanningDays::empty() const
{
	return m_days.empty();
}

void DevIOIENapbusReadPlanningDays::addTimePeriod(BYTE weekDay, const DevIOIENapbusReadPlanningTimePeriod & timePeriod)
{
	if ( weekDay & DevIOIENapbusActionReadFile::m_xflowWeekSlotDaySunday )
	{
		m_days[DEVIO_TIME_ZONE_ID_DAY_SUNDAY].addTimePeriod( timePeriod );
	}

	if ( weekDay & DevIOIENapbusActionReadFile::m_xflowWeekSlotDayMonday )
	{
		m_days[DEVIO_TIME_ZONE_ID_DAY_MONDAY].addTimePeriod( timePeriod );
	}

	if ( weekDay & DevIOIENapbusActionReadFile::m_xflowWeekSlotDayTuesday )
	{
		m_days[DEVIO_TIME_ZONE_ID_DAY_TUESDAY].addTimePeriod( timePeriod );
	}

	if ( weekDay & DevIOIENapbusActionReadFile::m_xflowWeekSlotDayWednesday )
	{
		m_days[DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY].addTimePeriod( timePeriod );
	}

	if ( weekDay & DevIOIENapbusActionReadFile::m_xflowWeekSlotDayThursday )
	{
		m_days[DEVIO_TIME_ZONE_ID_DAY_THURSDAY].addTimePeriod( timePeriod );
	}

	if ( weekDay & DevIOIENapbusActionReadFile::m_xflowWeekSlotDayFriday )
	{
		m_days[DEVIO_TIME_ZONE_ID_DAY_FRIDAY].addTimePeriod( timePeriod );
	}

	if ( weekDay & DevIOIENapbusActionReadFile::m_xflowWeekSlotDaySaturday )
	{
		m_days[DEVIO_TIME_ZONE_ID_DAY_SATURDAY].addTimePeriod( timePeriod );
	}
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusReadPlanning
//-----------------------------------------------------------------------------
DevIOIENapbusReadPlanning::DevIOIENapbusReadPlanning(long id)
{
	std::ostringstream osName;
	std::ostringstream osIdplanning;

	osName << id << " P" << id;
	m_name = osName.str();
	osIdplanning << id;
	m_idPlanning = osIdplanning.str();	
}

DevIOIENapbusReadPlanning::DevIOIENapbusReadPlanning(long weekId,
	const std::string & name,
	const std::string & unit,
	USHORT offPeriodValue)
	: m_unit(unit)
{
	std::ostringstream osName;
	std::ostringstream osIdplanning;
	osName << "Week" << " " << weekId << " " << name;
	m_name = osName.str();
	osIdplanning << name;
	m_idPlanning = osIdplanning.str();

	std::ostringstream value;
	value << offPeriodValue;
	m_offPeriodValue = value.str();
}

DevIOIENapbusReadPlanning::DevIOIENapbusReadPlanning(long yearId,
	long weekId,
	const std::string & name,
	const std::string & unit,
	USHORT offPeriodValue)
	: m_unit(unit)
{
	std::ostringstream osName;
	std::ostringstream osIdplanning;
	osName << "Year" << " " << yearId << " " << weekId << " " << name;
	m_name = osName.str();
	osIdplanning << name;
	m_idPlanning = osIdplanning.str();

	std::ostringstream value;
	value << offPeriodValue;
	m_offPeriodValue = value.str();
}

void DevIOIENapbusReadPlanning::addTimePeriod(long day, std::string scheduleSlots)
{
	E_DEVIO_TIME_ZONE_ID_DAY idDay;

	switch ( day )
	{
		case 0: idDay = DEVIO_TIME_ZONE_ID_DAY_MONDAY; break;
		case 1: idDay = DEVIO_TIME_ZONE_ID_DAY_TUESDAY; break;
		case 2: idDay = DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY; break;
		case 3: idDay = DEVIO_TIME_ZONE_ID_DAY_THURSDAY; break;
		case 4: idDay = DEVIO_TIME_ZONE_ID_DAY_FRIDAY; break;
		case 5: idDay = DEVIO_TIME_ZONE_ID_DAY_SATURDAY; break;
		case 6: idDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY; break;
	}

	m_days[idDay].addTimePeriod(scheduleSlots);
}

void DevIOIENapbusReadPlanning::addException(PDevIOIENapbusReadPlanningException exception)
{
	m_exceptions.push_back( exception );
}

USHORT DevIOIENapbusReadPlanning::addToFileOrder(PDEVIO_TIME_ZONE_FILE_ORDER fileOrder, long planningId) const
{
	if ( empty() ) return DEVIO_OK;

	PDEVIO_TIME_ZONE_PLANNING planning = DevIOTimeZoneAllocPlanning();

	DevIOTimeZoneAddPlanning(fileOrder, planning);

	m_idPlanning.copy( planning->achIDPlanning, sizeof(planning->achIDPlanning) - 1 );
	m_name.copy( planning->achName, sizeof(planning->achName) - 1 );
	m_unit.copy( planning->achUnit, sizeof(planning->achUnit) - 1 );
	m_offPeriodValue.copy( planning->achOffPeriodValue, sizeof(planning->achOffPeriodValue) - 1 );

	for ( Days::const_iterator dayIt = m_days.begin(); dayIt != m_days.end(); ++dayIt )
	{
		PDEVIO_TIME_ZONE_DAY day = DevIOTimeZoneAllocDay();

		DevIOTimeZoneAddPlanningDay(planning, day);

		USHORT usErreur = dayIt->second.addToDays( dayIt->first, day );
		if ( usErreur != DEVIO_OK )
			return usErreur;
	}

	long exceptionId = 1;

	for ( PExceptions::const_iterator ExceptionIt = m_exceptions.begin(); ExceptionIt != m_exceptions.end(); ++ExceptionIt )
	{
		USHORT usErreur = (*ExceptionIt)->addToPlanning( planning, exceptionId++ );
		if ( usErreur != DEVIO_OK )
			return usErreur;
	}

	return DEVIO_OK;
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusReadPlanningException
//-----------------------------------------------------------------------------
DevIOIENapbusReadPlanningException::DevIOIENapbusReadPlanningException( long id,
	const std::string & name,
	const std::string & start,
	const std::string & stop )
	: m_startMonth( start[1] )
	, m_startDay( start[2] )
	, m_stopMonth( stop[1] )
	, m_stopDay( stop[2] )
{
	USHORT startYear = start[0];
	USHORT stopYear = stop[0];

	std::ostringstream osName;
	osName << id + 1 << " " << startYear << " " << stopYear << " " << name;
	m_name = osName.str();
}

DevIOIENapbusReadPlanningException::DevIOIENapbusReadPlanningException( long id,
	const std::string & name,
	USHORT startMonth,
	USHORT startDay,
	USHORT stopMonth,
	USHORT stopDay )
	: m_startMonth(startMonth)
	, m_startDay(startDay)
	, m_stopMonth(stopMonth)
	, m_stopDay(stopDay)
{
	std::ostringstream osName;
	osName << id << " " << name;
	m_name = osName.str();
}

void DevIOIENapbusReadPlanningException::addTimePeriod(std::string scheduleSlots)
{
	m_days[DEVIO_TIME_ZONE_ID_DAY_EVERYDAY].addTimePeriod(scheduleSlots);
}

USHORT DevIOIENapbusReadPlanningException::addToPlanning(PDEVIO_TIME_ZONE_PLANNING planning, long exceptionId) const
{
	if ( empty() ) return DEVIO_OK;

	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod = DevIOTimeZoneAllocExceptionPeriod();

	DevIOTimeZoneAddExceptionPeriod(planning, exceptionPeriod);

	idString(exceptionId).copy( exceptionPeriod->achIDExceptionPeriod, sizeof(exceptionPeriod->achIDExceptionPeriod) - 1 );
	m_name.copy( exceptionPeriod->achName, sizeof(exceptionPeriod->achName) - 1 );
	exceptionPeriod->usStartMonth = m_startMonth;
	exceptionPeriod->usStartDay = m_startDay;
	exceptionPeriod->usStopMonth = m_stopMonth;
	exceptionPeriod->usStopDay = m_stopDay;

	for ( Days::const_iterator dayIt = m_days.begin(); dayIt != m_days.end(); ++dayIt )
	{
		PDEVIO_TIME_ZONE_DAY day = DevIOTimeZoneAllocDay();

		DevIOTimeZoneAddExceptionPeriodDay(exceptionPeriod, day);

		USHORT usErreur = dayIt->second.addToDays( dayIt->first, day );
		if ( usErreur != DEVIO_OK )
			return usErreur;
	}

	return DEVIO_OK;
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusReadPlanningDay
//-----------------------------------------------------------------------------
void DevIOIENapbusReadPlanningDay::addTimePeriod(const DevIOIENapbusReadPlanningTimePeriod & timePeriod)
{
	m_timePeriods.push_back( timePeriod );
}

void DevIOIENapbusReadPlanningDay::addTimePeriod(std::string scheduleSlots)
{
	for ( long slot = 0; slot != 5; ++slot )
	{
		const long slotSize = 4;
		DevIOIENapbusReadPlanningTimePeriod timePeriod( slot, scheduleSlots.data() + slot * slotSize );

		m_timePeriods.push_back( timePeriod );
	}
}

USHORT DevIOIENapbusReadPlanningDay::addToDays(E_DEVIO_TIME_ZONE_ID_DAY id, PDEVIO_TIME_ZONE_DAY day) const
{
	day->eIDDay = id;

	long dayId = 1;

	for ( TimePeriods::const_iterator it = m_timePeriods.begin(); it != m_timePeriods.end(); ++it )
	{
		USHORT usErreur = it->addToDay( day, dayId++ );
		if ( usErreur != DEVIO_OK )
			return usErreur;
	}

	return DEVIO_OK;
}


//-----------------------------------------------------------------------------
// class DevIOIENapbusReadPlanningTimePeriod
//-----------------------------------------------------------------------------
DevIOIENapbusReadPlanningTimePeriod::DevIOIENapbusReadPlanningTimePeriod( long id,
	const char scheduleSlot[4] )
	: m_startHour( scheduleSlot[0] )
	, m_startMin( scheduleSlot[1] )
	, m_stopHour( scheduleSlot[2] )
	, m_stopMin( scheduleSlot[3] )
{
	std::ostringstream osName;
	osName << id + 1;
	m_name = osName.str();
}

DevIOIENapbusReadPlanningTimePeriod::DevIOIENapbusReadPlanningTimePeriod( long id,
	const std::string & name,
	USHORT value,
	BYTE startHour,
	BYTE startMin,
	BYTE stopHour,
	BYTE stopMin )
	: m_startHour(startHour)
	, m_startMin(startMin)
	, m_stopHour(stopHour)
	, m_stopMin(stopMin)
{
	std::ostringstream osName;
	osName << id << " " << name;
	m_name = osName.str();

	std::ostringstream osValue;
	osValue << value;
	m_value = osValue.str();
}

USHORT DevIOIENapbusReadPlanningTimePeriod::addToDay(PDEVIO_TIME_ZONE_DAY day, long dayId) const
{
	PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod = DevIOTimeZoneAllocTimePeriod();

	DevIOTimeZoneAddDayTimePeriod(day, timePeriod);

	idString(dayId).copy( timePeriod->achIDTimePeriod, sizeof(timePeriod->achIDTimePeriod) - 1 );
	m_name.copy( timePeriod->achName, sizeof(timePeriod->achName) - 1 );
	m_value.copy( timePeriod->achInPeriodValue, sizeof(timePeriod->achInPeriodValue) - 1 );

	timePeriod->usStartHour = m_startHour;
	timePeriod->usStartMinute = m_startMin;
	timePeriod->usStopHour = m_stopHour;
	timePeriod->usStopMinute = m_stopMin;

	return DEVIO_OK;
}
