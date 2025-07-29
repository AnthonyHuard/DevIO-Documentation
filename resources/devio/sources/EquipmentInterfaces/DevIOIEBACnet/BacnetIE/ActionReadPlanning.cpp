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
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "BACnetIE/interface.h"
#include "BACnetIE/ActionReadPlanning.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Logger.h"


namespace DevIO { namespace BACnetIE {


// Fonctions utilitaires

template <class CharArray>
void setCharArray(CharArray & charArray, const std::string & value)
{
	value.copy( charArray, sizeof(charArray) - 1 );
}


template <class CharArray>
void setId(unsigned short id, CharArray & charArray)
{
	std::ostringstream osId;
	osId << id;
	osId.str().copy( charArray, sizeof(charArray) - 1 );
}


// class ActionReadPlanning::CalendarObject

ActionReadPropertyMultiple::Ptr ActionReadPlanning::CalendarObject::createReadPropertiesAction(Equipment & equipment, const BACnetObjectIdentifierTag & objectIdentifier)
{
	ActionReadPropertyMultiple::Ptr readAction( new ActionReadPropertyMultiple(equipment) );

	(*readAction)[objectIdentifier].add(dateList, dateListStatus, ASN::BACnetPropertyIdentifier::DateList);

	return readAction;
}


// class ActionReadPlanning::ScheduleObject

ActionReadPropertyMultiple::Ptr ActionReadPlanning::ScheduleObject::createReadPropertiesAction(Equipment & equipment, const BACnetObjectIdentifierTag & objectIdentifier)
{
	ActionReadPropertyMultiple::Ptr readAction( new ActionReadPropertyMultiple(equipment) );

	(*readAction)[objectIdentifier].add(objectName,		objectNameStatus,		ASN::BACnetPropertyIdentifier::ObjectName);
	(*readAction)[objectIdentifier].add(weeklySchedule,	weeklyScheduleStatus,	ASN::BACnetPropertyIdentifier::WeeklySchedule);

	createReadPropertiesAction2(readAction, objectIdentifier);

	return readAction;
}

void ActionReadPlanning::ScheduleObject::createReadPropertiesAction2(ActionReadPropertyMultiple::Ptr readAction, const BACnetObjectIdentifierTag & objectIdentifier)
{
	// createReadPropertiesAction est coupée en deux pour contourner un crash du compilateur

	(*readAction)[objectIdentifier].add(exceptionSchedule,	exceptionScheduleStatus,	ASN::BACnetPropertyIdentifier::ExceptionSchedule);
	(*readAction)[objectIdentifier].add(scheduleDefault,	scheduleDefaultStatus,		ASN::BACnetPropertyIdentifier::ScheduleDefault);
}


// class ActionReadPlanning
ActionReadPlanning::ActionReadPlanning(Equipment & equipment, const char * planningFileName)
	: Action( equipment )
	, m_planningFileName( planningFileName )
	, m_status( DEVIO_OK )
{
}

USHORT ActionReadPlanning::status() const
{
	return m_status;
}

std::string ActionReadPlanning::traceName() const
{
	return "reading planning";
}

Action::Result ActionReadPlanning::start()
{
	m_status = DevIOTimeZoneReadFile(m_planningFileName.c_str(), &m_fileOrder.put(), TRUE);
	if ( m_status != DEVIO_OK )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Can't read file %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% m_planningFileName;
		return Failed;
	}

	// Lire la propriété ObjectList du device object de l'équipement
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Device, m_equipment.instanceNumber() );

	ASN::BACnetPropertyIdentifier propertyIdentifier;
	propertyIdentifier = ASN::BACnetPropertyIdentifier::ObjectList;

	return startSubAction(
		new ActionReadPropertyObjectIdentifiers(m_equipment,
												objectIdentifier,
												propertyIdentifier,
												Interface::global().parameters[ Interface::ParamEqReadArrayOnebyOne ].in( m_equipment.equipmentParameters().c_str() ).isSet()),
		this, &ActionReadPlanning::subActionReadDeviceObjectListCompleted
		);
}

Action::Result ActionReadPlanning::subActionReadDeviceObjectListCompleted(Result subActionResult, ActionReadPropertyObjectIdentifiers & subAction)
{
	if ( subActionResult == Failed )
	{
		m_status = subAction.status();
		return Failed;
	}

	m_objectIdentifiers = subAction.value();

	m_currentObjectIdentifierIt = m_objectIdentifiers.begin();
	return readObjectProperties();
}

Action::Result ActionReadPlanning::readObjectProperties()
{
	skipIgnoredObjectTypes();

	if ( m_currentObjectIdentifierIt == m_objectIdentifiers.end() )
	{
		return readPlannings();
	}

	ActionReadPropertyMultiple::Ptr actionReadCurrentObjectProperties;

	switch ( m_currentObjectIdentifierIt->getObjectType() )
	{
		case ASN::BACnetObjectType::Calendar:
		{
			actionReadCurrentObjectProperties = m_calendarObjects[ m_currentObjectIdentifierIt->getInstanceNumber() ].createReadPropertiesAction(m_equipment, *m_currentObjectIdentifierIt);
			break;
		}

		case ASN::BACnetObjectType::Schedule:
		{
			actionReadCurrentObjectProperties = m_scheduleObjects[ m_currentObjectIdentifierIt->getInstanceNumber() ].createReadPropertiesAction(m_equipment, *m_currentObjectIdentifierIt);
			break;
		}

		default:
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Unsupported object type")
				% m_equipment.id
				% m_equipment.layerStack()->id;
			m_status = DEVIO_NOT_SUPPORTED;
			return Failed;
		}
	}

	return startSubAction(
		actionReadCurrentObjectProperties,
		this, &ActionReadPlanning::subActionReadCurrentObjectPropertiesCompleted
		);
}

Action::Result ActionReadPlanning::subActionReadCurrentObjectPropertiesCompleted(Result subActionResult, ActionReadPropertyMultiple & subAction)
{
	if ( subActionResult == Failed )
	{
		m_status = subAction.status();
		return Failed;
	}

	++m_currentObjectIdentifierIt;
	return readObjectProperties();
}

void ActionReadPlanning::skipIgnoredObjectTypes()
{
	while ( m_currentObjectIdentifierIt != m_objectIdentifiers.end() )
	{
		switch ( m_currentObjectIdentifierIt->getObjectType() )
		{
			case ASN::BACnetObjectType::Calendar:
			case ASN::BACnetObjectType::Schedule:
				return;

			default:
				++m_currentObjectIdentifierIt;
		}
	}
}

Action::Result ActionReadPlanning::readPlannings()
{
	for ( ScheduleObjects::const_iterator scheduleObjectIt = m_scheduleObjects.begin(); scheduleObjectIt != m_scheduleObjects.end(); ++scheduleObjectIt )
	{
		if ( !readPlanning(scheduleObjectIt->first, scheduleObjectIt->second) )
		{
			m_status = DEVIO_NO_OK;
			return Failed;
		}
	}
	setCharArray( m_fileOrder.get()->achType, "BACNET" );
	m_status = DevIOTimeZoneWriteFile( m_planningFileName.c_str(), m_fileOrder.get() );
	if ( m_status != DEVIO_OK )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Can't write file %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% m_planningFileName;
		return Failed;
	}

	return Completed;
}

bool ActionReadPlanning::readPlanning(unsigned long scheduleInstanceNumber, const ScheduleObject & scheduleObject)
{
	if ( scheduleObject.objectNameStatus != DEVIO_OK )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error while reading schedule %d ObjectName property")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		return false;
	}

	if ( scheduleObject.weeklyScheduleStatus != DEVIO_OK && scheduleObject.weeklyScheduleStatus != DEVIO_NOT_FOUND )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error while reading schedule %d WeeklySchedule property")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		return false;
	}

	if ( scheduleObject.exceptionScheduleStatus != DEVIO_OK && scheduleObject.exceptionScheduleStatus != DEVIO_NOT_FOUND )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error while reading schedule %d ExceptionSchedule property")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		return false;
	}

	if ( scheduleObject.weeklyScheduleStatus == DEVIO_NOT_FOUND &&
		 (scheduleObject.exceptionScheduleStatus == DEVIO_NOT_FOUND || scheduleObject.exceptionSchedule.empty()) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error while reading schedule %d. At least one of WeeklySchedule or non-empty ExceptionSchedule property is required")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		return false;
	}

	if ( scheduleObject.scheduleDefaultStatus != DEVIO_OK )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error while reading schedule %d ScheduleDefault property")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		return false;
	}

	DevIO::kit::TimeZone::PlanningAutoPtr planning( DevIOTimeZoneAllocPlanning() );

	std::ostringstream planningId;
	planningId << scheduleInstanceNumber;
	setCharArray( planning->achIDPlanning, planningId.str() );

	setCharArray( planning->achName, scheduleObject.objectName.asIso88591() );

	std::ostringstream planningName;
	planningName << scheduleInstanceNumber;

	// scheduleDefault n'est present qu'à partir de la version BACnet 1.4
	planningName << " scheduleDefault " << static_cast<unsigned short>( scheduleObject.scheduleDefault.dataType() );

	std::ostringstream offPeriodValue;
	if ( !anyPrimitiveTagToIso88591(scheduleObject.scheduleDefault, offPeriodValue) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Schedule %d ignored: scheduleDefault type (%d) not supported")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber
			% static_cast<unsigned short>( scheduleObject.scheduleDefault.dataType() );
		return false;
	}

	setCharArray( planning->achOffPeriodValue, offPeriodValue.str() );

	setCharArray( planning->achName, planningName.str() );

	if ( scheduleObject.weeklyScheduleStatus == DEVIO_OK )
	{
		// Ajouter les jours de weeklySchedule au planning
		DevIO::kit::TimeZone::PlanningDayInserter planningDayInserter( planning.get() );
		if ( !readPlanningDays(scheduleInstanceNumber, scheduleObject.scheduleDefault, scheduleObject.weeklySchedule, planningDayInserter) )
			return true;
	}

	if ( scheduleObject.exceptionScheduleStatus == DEVIO_OK )
	{
		unsigned short specialEventIndex = 1;
		for (	ScheduleObject::SpecialEventArray::const_iterator exceptionScheduleIt = scheduleObject.exceptionSchedule.begin();
				exceptionScheduleIt != scheduleObject.exceptionSchedule.end();
				++exceptionScheduleIt )
		{
			unsigned short nbExceptionPeriodsBefore = planning->usNbExceptionPeriods;

			if ( !readExceptionPeriod(scheduleInstanceNumber, scheduleObject.scheduleDefault, planning.get(), *exceptionScheduleIt, specialEventIndex) )
				return true;

			if ( planning->usNbExceptionPeriods != nbExceptionPeriodsBefore )
				++specialEventIndex;
		}
	}

	if ( planning->usNbDays == 0 && planning->usNbExceptionPeriods == 0 )
		return true;

	DevIOTimeZoneAddPlanning( m_fileOrder.get(), planning.release() );
	return true;
}

bool ActionReadPlanning::readPlanningDays(
	unsigned long scheduleInstanceNumber,
	const AnyPrimitiveTag & scheduleDefault,
	const ScheduleObject::DailyScheduleArray & weeklySchedule,
	DevIO::kit::TimeZone::DayInserter & insertDay )
{
	if ( weeklySchedule.size() != 7 )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Schedule %d ignored: weeklySchedule has not 7 days")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		return false;
	}

	unsigned short dayId = DEVIO_TIME_ZONE_ID_DAY_MONDAY;

	for (	ScheduleObject::DailyScheduleArray::const_iterator weeklyScheduleIt = weeklySchedule.begin();
			weeklyScheduleIt != weeklySchedule.end();
			++weeklyScheduleIt )
	{
		DevIO::kit::TimeZone::DayAutoPtr day( DevIOTimeZoneAllocDay() );
		day->eIDDay = dayId <= DEVIO_TIME_ZONE_ID_DAY_SATURDAY ? static_cast<E_DEVIO_TIME_ZONE_ID_DAY>(dayId) : DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
		++dayId;

		if ( !readDay( scheduleInstanceNumber, scheduleDefault, weeklyScheduleIt->daySchedule, day.get() ) )
			return false;


		insertDay( day.release() );

	}

	return true;
}

bool ActionReadPlanning::readDay(unsigned long scheduleInstanceNumber, const AnyPrimitiveTag & scheduleDefault, const ListOfTimeValues & listOfTimeValues, PDEVIO_TIME_ZONE_DAY day)
{
	DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod;

	for (	ListOfTimeValues::const_iterator timeValuesIt = listOfTimeValues.begin();
			timeValuesIt != listOfTimeValues.end();
			++timeValuesIt )
	{
		const TimeTag & time = timeValuesIt->time;
		const AnyPrimitiveTag & value = timeValuesIt->value;

		if ( !time.isValid() )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Schedule %d ignored: TimeValue with an invalid time")
				% m_equipment.id
				% m_equipment.layerStack()->id
				% scheduleInstanceNumber;
			return false;
		}

		if (time.getHour() == TimeTag::Unspecified ||
			time.getMinute() == TimeTag::Unspecified )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Schedule %d ignored: TimeValue with wildcard in hour or minute are not supported")
				% m_equipment.id
				% m_equipment.layerStack()->id
				% scheduleInstanceNumber;
			return false;
		}

		if ( timePeriod.get() )
		{
			timePeriod->usStopHour = time.getHour();
			timePeriod->usStopMinute = time.getMinute();

			DevIOTimeZoneAddDayTimePeriod( day, timePeriod.release() );
			setId(day->usNbTimePeriods, timePeriod->achIDTimePeriod);
			timePeriod.put() = 0;
		}

		if ( value.dataType() != PrimitiveTag::NullType && !(value.dataType() == scheduleDefault.dataType() && value.subPdu() == scheduleDefault.subPdu()) )
		{
			timePeriod.put() = DevIOTimeZoneAllocTimePeriod();

			std::ostringstream timePeriodName;
			timePeriodName << static_cast<unsigned short>( value.dataType() );
			setCharArray( timePeriod->achName, timePeriodName.str() );

			timePeriod->usStartHour = time.getHour();
			timePeriod->usStartMinute = time.getMinute();

			std::ostringstream timePeriodValue;

			if ( !anyPrimitiveTagToIso88591(value, timePeriodValue) )
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Schedule %d ignored: TimeValue with a value type (%d) not supported")
					% m_equipment.id
					% m_equipment.layerStack()->id
					% scheduleInstanceNumber
					% static_cast<unsigned short>( value.dataType() );
				return false;
			}

			setCharArray( timePeriod->achInPeriodValue, timePeriodValue.str() );
		}
	}

	if ( timePeriod.get() )
	{
		timePeriod->usStopHour = 24;
		timePeriod->usStopMinute = 0;

		DevIOTimeZoneAddDayTimePeriod( day, timePeriod.release() );
		setId(day->usNbTimePeriods, timePeriod->achIDTimePeriod);
	}

	return true;
}

bool ActionReadPlanning::readExceptionPeriod(
	unsigned long scheduleInstanceNumber,
	const AnyPrimitiveTag & scheduleDefault,
	PDEVIO_TIME_ZONE_PLANNING planning,
	const ASN::BACnetSpecialEvent & specialEvent,
	unsigned short specialEventIndex )
{
	std::ostringstream exceptionPeriodName;
	exceptionPeriodName << specialEventIndex << " " << static_cast<unsigned long>( specialEvent.eventPriority );

	if ( specialEvent.period.calendarEntry.hasValue() )
	{
		// Une seule entrée de calendrier
		if ( !readExceptionPeriod(scheduleInstanceNumber, scheduleDefault, planning, specialEvent, exceptionPeriodName.str(), specialEvent.period.calendarEntry) )
			return false;
	}
	else
	{
		// Plusieurs entrées de calendrier
		CalendarObjects::const_iterator calendarIt = m_calendarObjects.find( specialEvent.period.calendarReference.getInstanceNumber() );
		if ( calendarIt == m_calendarObjects.end() )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Schedule %d ignored: Can't find the calendar %d referenced by specialEvent")
				% m_equipment.id
				% m_equipment.layerStack()->id
				% scheduleInstanceNumber
				% specialEvent.period.calendarReference.getInstanceNumber();
			return false;
		}

		exceptionPeriodName << " calendar " << calendarIt->first;

		const CalendarObject & calendarObject = calendarIt->second;

		if ( calendarObject.dateListStatus != DEVIO_OK )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Error while reading calendar %d DateList property")
				% m_equipment.id
				% m_equipment.layerStack()->id
				% calendarIt->first;
			return false;
		}

		for (	CalendarObject::CalendarEntryList::const_iterator calendarEntryIt = calendarObject.dateList.begin();
				calendarEntryIt != calendarObject.dateList.end();
				++calendarEntryIt )
		{
			if ( !readExceptionPeriod(scheduleInstanceNumber, scheduleDefault, planning, specialEvent, exceptionPeriodName.str(), *calendarEntryIt) )
				return false;
		}
	}

	return true;
}

bool ActionReadPlanning::readExceptionPeriod(
	unsigned long scheduleInstanceNumber,
	const AnyPrimitiveTag & scheduleDefault,
	PDEVIO_TIME_ZONE_PLANNING planning,
	const ASN::BACnetSpecialEvent & specialEvent,
	const std::string & exceptionPeriodName,
	const ASN::BACnetCalendarEntry & calendarEntry )
{
	ASN::BACnetDateRange dateRange;

	if ( calendarEntry.date.hasValue() )
	{
		dateRange.startDate = calendarEntry.date;
		dateRange.endDate = calendarEntry.date;
	}
	else if ( calendarEntry.dateRange.hasValue() )
	{
		dateRange = calendarEntry.dateRange;
	}
	else // calendarEntry.weekNDay
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Schedule %d ignored: weekNDay not supported")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		return false;
	}

	if ( dateRange.startDate.getYear() != DateTag::Unspecified ||
		 dateRange.endDate.getYear() != DateTag::Unspecified )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Schedule %d ignored: calendarEntry has year defined")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		return false;
	}

	if ( dateRange.startDate.getMonth() < 1 ||
		 dateRange.startDate.getMonth() > 12 ||
		 dateRange.startDate.getMonthDay() < 1 ||
		 dateRange.startDate.getMonthDay() > 31 ||
		 dateRange.endDate.getMonth() < 1 ||
		 dateRange.endDate.getMonth() > 12 ||
		 dateRange.endDate.getMonthDay() < 1 ||
		 dateRange.endDate.getMonthDay() > 31 )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Schedule %d ignored: calendarEntry has wildcard")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		return false;
	}

	DevIO::kit::TimeZone::ExceptionPeriodAutoPtr exceptionPeriod( DevIOTimeZoneAllocExceptionPeriod() );

	setCharArray( exceptionPeriod->achName, exceptionPeriodName );

	exceptionPeriod->usStartMonth = dateRange.startDate.getMonth();
	exceptionPeriod->usStartDay = dateRange.startDate.getMonthDay();
	exceptionPeriod->usStopMonth = dateRange.endDate.getMonth();
	exceptionPeriod->usStopDay = dateRange.endDate.getMonthDay();

	// Ajouter le jour du specialEvent à l'exceptionPeriod
	if ( !readExceptionPeriodDay( scheduleInstanceNumber, scheduleDefault, specialEvent.listOfTimeValues, exceptionPeriod.get() ) )
		return false;

	if ( exceptionPeriod->usNbDays == 0 )
		return true;

	DevIOTimeZoneAddExceptionPeriod( planning, exceptionPeriod.release() );
	setId(planning->usNbExceptionPeriods, exceptionPeriod->achIDExceptionPeriod);

	return true;
}

bool ActionReadPlanning::readExceptionPeriodDay(unsigned long scheduleInstanceNumber, const AnyPrimitiveTag & scheduleDefault, const ListOfTimeValues & listOfTimeValues, PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod)
{
	DevIO::kit::TimeZone::DayAutoPtr day( DevIOTimeZoneAllocDay() );
	day->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;

	if ( !readDay( scheduleInstanceNumber, scheduleDefault, listOfTimeValues, day.get() ) )
		return false;

	if ( day->usNbTimePeriods > 0 )
	{
		DevIOTimeZoneAddExceptionPeriodDay( exceptionPeriod, day.release() );
	}

	return true;
}

bool ActionReadPlanning::anyPrimitiveTagToIso88591(const AnyPrimitiveTag & anyValue, std::ostringstream & iso88591Value)
{
	switch ( anyValue.dataType() )
	{
		case PrimitiveTag::NullType:
		{
			return true;
		}

		case PrimitiveTag::BooleanType:
		{
			BooleanTag tag;
			tag = anyValue;
			iso88591Value << static_cast<bool>( tag );
			return true;
		}

		case PrimitiveTag::UnsignedIntegerType:
		{
			UnsignedIntegerTag tag;
			tag = anyValue;
			iso88591Value << static_cast<unsigned long>( tag );
			return true;
		}

		case PrimitiveTag::SignedIntegerType:
		{
			SignedIntegerTag tag;
			tag = anyValue;
			iso88591Value << static_cast<long>( tag );
			return true;
		}

		case PrimitiveTag::RealType:
		{
			RealTag tag;
			tag = anyValue;
			iso88591Value << static_cast<float>( tag );
			return true;
		}

		case PrimitiveTag::DoubleType:
		{
			DoubleTag tag;
			tag = anyValue;
			iso88591Value << static_cast<double>( tag );
			return true;
		}

		// TODO: case PrimitiveTag::OctetStringType:

		case PrimitiveTag::CharacterStringType:
		{
			CharacterStringTag tag;
			tag = anyValue;
			iso88591Value << tag.asIso88591();
			return true;
		}

		// TODO: case PrimitiveTag::BitStringType:

		case PrimitiveTag::EnumeratedType:
		{
			EnumeratedTag tag;
			tag = anyValue;
			iso88591Value << tag.asNumeric();
			return true;
		}

		// TODO: case PrimitiveTag::DateType:
		// TODO: case PrimitiveTag::TimeType:
		// TODO: case PrimitiveTag::BACnetObjectIdentifierType:
	}

	return false;
}


} }
