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

#include "BACnetIE/ActionWritePlanning.h"
#include "BACnetIE/Equipment.h"
#include "BACnetIE/Logger.h"

namespace DevIO { namespace BACnetIE {


// Fonctions utilitaires

template <class Tag, class CType>
struct Iso88591ToAnyPrimitiveTag
{
	static bool convert(const char * iso88591Value, AnyPrimitiveTag & anyValue)
	{
		std::stringstream ss;
		ss << iso88591Value;

		CType cValue;
		ss >> cValue;
		if ( !ss )
			return false;

		Tag tag;
		tag = cValue;
		anyValue = tag;
		return true;
	}
};


// class ActionWritePlanning::DailyScheduleArray

ActionWritePlanning::DailyScheduleArray::DailyScheduleArray()
{
	resize( 7 );
}

ASN::BACnetDailySchedule & ActionWritePlanning::DailyScheduleArray::operator[](E_DEVIO_TIME_ZONE_ID_DAY eIDDay)
{
	size_t id = eIDDay == DEVIO_TIME_ZONE_ID_DAY_SUNDAY ? 7 : eIDDay;

	DailyScheduleArray::iterator it = begin();

	while ( --id )
	{
		++it;
	}

	return *it;
}


// class ActionWritePlanning::CalendarObject

void ActionWritePlanning::CalendarObject::appendWritePropertyActions(Equipment & equipment, unsigned long instanceNumber, ListOfActionWriteProperty & actions)
{
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Calendar, instanceNumber );

	actions.push_back( createWritePropertyAction(equipment, objectIdentifier, ASN::BACnetPropertyIdentifier::DateList, dateList) );
}


// class ActionWritePlanning::ScheduleObject

void ActionWritePlanning::ScheduleObject::appendWritePropertyActions(Equipment & equipment, unsigned long instanceNumber, ListOfActionWriteProperty & actions)
{
	BACnetObjectIdentifierTag objectIdentifier;
	objectIdentifier.setValue( ASN::BACnetObjectType::Schedule, instanceNumber );

	actions.push_back( createWritePropertyAction(equipment, objectIdentifier, ASN::BACnetPropertyIdentifier::WeeklySchedule, weeklySchedule) );
	actions.push_back( createWritePropertyAction(equipment, objectIdentifier, ASN::BACnetPropertyIdentifier::ExceptionSchedule, exceptionSchedule) );

	if ( scheduleDefault.hasValue() )
	{
		actions.push_back( createWritePropertyAction(equipment, objectIdentifier, ASN::BACnetPropertyIdentifier::ScheduleDefault, scheduleDefault) );
	}
}


// class ActionWritePlanning

ActionWritePlanning::ActionWritePlanning(Equipment & equipment, const char * planningFileName)
	: Action( equipment )
	, m_planningFileName( planningFileName )
	, m_status( DEVIO_OK )
{
}

USHORT ActionWritePlanning::status() const
{
	return m_status;
}

std::string ActionWritePlanning::traceName() const
{
	return "writing planning";
}

Action::Result ActionWritePlanning::start()
{
	m_status = DevIOTimeZoneReadFile(m_planningFileName.c_str(), &m_fileOrder.put(), FALSE);
	if ( m_status != DEVIO_OK )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Can't read file %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% m_planningFileName;
		return Failed;
	}

	PDEVIO_TIME_ZONE_PLANNING planning = m_fileOrder->pFirstPlanning;

	if ( !parseAll(planning) )
		return Failed;

	createWritePropertyActions();

	m_currentActionWriteProperty = m_listOfActionWriteProperty.begin();
	return writeProperty();
}

bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_PLANNING planning)
{
	while ( planning )
	{
		if ( !parse(planning) )
			return false;

		planning = planning->pNextPlanning;
	}

	return true;
}

bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_PLANNING planning)
{
	unsigned long scheduleInstanceNumber;
	std::stringstream planningName;
	planningName << planning->achName;
	planningName >> scheduleInstanceNumber;
	if ( !planningName )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Bad planning name: %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% planning->achName;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	ScheduleObject & scheduleObject = m_scheduleObjects[ scheduleInstanceNumber ];

	std::string scheduleDefaultIndicator;
	planningName >> scheduleDefaultIndicator;
	if ( !planningName || scheduleDefaultIndicator != "scheduleDefault" )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Planning %d: Bad planning name: %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber
			% planning->achName;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	unsigned short scheduleDefaultDataType;
	planningName >> scheduleDefaultDataType;
	if ( !planningName )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Planning %d: Bad planning name: %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber
			% planning->achName;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	if ( !iso88591ToAnyPrimitiveTag(scheduleDefaultDataType, planning->achOffPeriodValue, scheduleObject.scheduleDefault) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Planning %d: Bad planning name: %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber
			% planning->achName;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod = planning->pFirstExceptionPeriod;
	PDEVIO_TIME_ZONE_DAY day;

	if ( exceptionPeriod && exceptionPeriod->achName == std::string("EffectivePeriod") )
	{
		// Le planning est lui même une exception (il n'utilise pas le tag Days)

		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: The planning %d can't have an EffectivePeriod")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}
	else
	{
		// Le planning utilise le tag Days

		day = planning->pFirstDay;
	}

	if ( !parseAll(day, scheduleObject.weeklySchedule, scheduleObject.scheduleDefault, scheduleInstanceNumber) )
		return false;

	if ( !parseAll(exceptionPeriod, scheduleObject.exceptionSchedule, scheduleObject.scheduleDefault, scheduleInstanceNumber) )
		return false;

	return true;
}

bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_DAY day, DailyScheduleArray & weeklySchedule, const AnyPrimitiveTag & scheduleDefault, unsigned long scheduleInstanceNumber)
{
	while ( day )
	{
		if ( !parse(day, weeklySchedule, scheduleDefault, scheduleInstanceNumber) )
			return false;

		day = day->pNextDay;
	}

	for ( DailyScheduleArray::iterator it = weeklySchedule.begin(); it != weeklySchedule.end(); ++it )
	{
		if ( !it->daySchedule.hasValue() )
		{
			it->daySchedule = EmptyValue;
		}
	}

	return true;
}

bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_DAY day, DailyScheduleArray & weeklySchedule, const AnyPrimitiveTag & scheduleDefault, unsigned long scheduleInstanceNumber)
{
	if ( day->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: The planning %d can't have day with an id == EVERYDAY")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod = day->pFirstTimePeriod;

	return parseAll(timePeriod, weeklySchedule[ day->eIDDay ].daySchedule, scheduleDefault, scheduleInstanceNumber);
}

bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, ListOfTimeValues & listOfTimeValues, const AnyPrimitiveTag & scheduleDefault, unsigned long scheduleInstanceNumber)
{
	if ( !listOfTimeValues.empty() )
		return true;

	PDEVIO_TIME_ZONE_TIME_PERIOD prevTimePeriod = 0;

	while ( timePeriod )
	{
		if ( prevTimePeriod && !(prevTimePeriod->usStopHour == timePeriod->usStartHour && prevTimePeriod->usStopMinute == timePeriod->usStartMinute) )
		{
			ASN::BACnetTimeValue timeValue;
			timeValue.time.setHour( prevTimePeriod->usStopHour );
			timeValue.time.setMinute( prevTimePeriod->usStopMinute );
			timeValue.time.setSecond( 0 );
			timeValue.time.setHundredthsOfSecond( 0 );
			timeValue.value = scheduleDefault;

			listOfTimeValues.push_back( timeValue );
		}

		ASN::BACnetTimeValue timeValue;

		if ( !parse(timePeriod, timeValue, scheduleInstanceNumber) )
			return false;

		listOfTimeValues.push_back( timeValue );

		prevTimePeriod = timePeriod;
		timePeriod = timePeriod->pNextTimePeriod;
	}

	if ( prevTimePeriod && !(prevTimePeriod->usStopHour == 24 && prevTimePeriod->usStopMinute == 0) )
	{
		ASN::BACnetTimeValue timeValue;
		timeValue.time.setHour( prevTimePeriod->usStopHour );
		timeValue.time.setMinute( prevTimePeriod->usStopMinute );
		timeValue.time.setSecond( 0 );
		timeValue.time.setHundredthsOfSecond( 0 );
		timeValue.value = scheduleDefault;

		listOfTimeValues.push_back( timeValue );
	}

	return true;
}

bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, ASN::BACnetTimeValue & timeValue, unsigned long scheduleInstanceNumber)
{
	timeValue.time.setHour(static_cast<unsigned char>(timePeriod->usStartHour) );
	timeValue.time.setMinute(static_cast<unsigned char>(timePeriod->usStartMinute ));
	timeValue.time.setSecond(static_cast<unsigned char>(0) );
	timeValue.time.setHundredthsOfSecond(static_cast<unsigned char>(0) );

	unsigned short dataType;
	std::stringstream timePeriodName;
	timePeriodName << timePeriod->achName;
	timePeriodName >> dataType;
	if ( !timePeriodName )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Planning %d: Bad TimePeriod name: %s")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber
			% timePeriod->achName;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	if ( !iso88591ToAnyPrimitiveTag(dataType, timePeriod->achInPeriodValue, timeValue.value) )
	{
		LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Planning %d: Bad TimePeriod ( type: %s, value: %s )")
			% m_equipment.id
			% m_equipment.layerStack()->id
			% scheduleInstanceNumber
			% timePeriod->achName
			% timePeriod->achInPeriodValue;
		m_status = DEVIO_BAD_PARAMETERS;
		return false;
	}

	return true;
}

bool ActionWritePlanning::parseAll(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, SpecialEventArray & exceptionSchedule, const AnyPrimitiveTag & scheduleDefault, unsigned long scheduleInstanceNumber)
{
	unsigned short currentSpecialEventIndex = 0;
	std::auto_ptr<ASN::BACnetSpecialEvent> specialEvent;

	while ( exceptionPeriod )
	{
		unsigned short specialEventIndex;
		unsigned long eventPriority;
		std::stringstream exceptionPeriodName;
		exceptionPeriodName << exceptionPeriod->achName;
		exceptionPeriodName >> specialEventIndex >> eventPriority;
		if ( !exceptionPeriodName )
		{
			LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Planning %d: Bad ExceptionPeriod name: %s")
				% m_equipment.id
				% m_equipment.layerStack()->id
				% scheduleInstanceNumber
				% exceptionPeriod->achName;
			m_status = DEVIO_BAD_PARAMETERS;
			return false;
		}

		if ( specialEventIndex != currentSpecialEventIndex )
		{
			// Nouveau SpecialEvent
			currentSpecialEventIndex = specialEventIndex;

			if ( specialEvent.get() )
				exceptionSchedule.push_back( *specialEvent );

			specialEvent = std::auto_ptr<ASN::BACnetSpecialEvent>( new ASN::BACnetSpecialEvent() );

			std::string calendarIndicator;
			exceptionPeriodName >> calendarIndicator;
			if ( !exceptionPeriodName )
			{
				if ( !parse(exceptionPeriod, specialEvent->period.calendarEntry, scheduleInstanceNumber) )
					return false;
			}
			else
			{
				if ( calendarIndicator != "calendar" )
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Planning %d: Bad ExceptionPeriod name: %s")
						% m_equipment.id
						% m_equipment.layerStack()->id
						% scheduleInstanceNumber
						% exceptionPeriod->achName;
					m_status = DEVIO_BAD_PARAMETERS;
					return false;
				}

				unsigned long calendarInstanceNumber;
				exceptionPeriodName >> calendarInstanceNumber;
				if ( !exceptionPeriodName )
				{
					LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Planning %d: Bad ExceptionPeriod name: %s")
						% m_equipment.id
						% m_equipment.layerStack()->id
						% scheduleInstanceNumber
						% exceptionPeriod->achName;
					m_status = DEVIO_BAD_PARAMETERS;
					return false;
				}

				specialEvent->period.calendarReference.setValue( ASN::BACnetObjectType::Calendar, calendarInstanceNumber );

				CalendarObject & calendarObject = m_calendarObjects[ calendarInstanceNumber ];
				calendarObject.dateList.clear();
				calendarObject.dateList.push_back( ASN::BACnetCalendarEntry() );

				if ( !parse(exceptionPeriod, calendarObject.dateList.back(), scheduleInstanceNumber) )
					return false;
			}

			if ( exceptionPeriod->usNbDays != 1 || exceptionPeriod->pFirstDay->eIDDay != DEVIO_TIME_ZONE_ID_DAY_EVERYDAY )
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: The planning %d must have only one day, with an id == EVERYDAY")
					% m_equipment.id
					% m_equipment.layerStack()->id
					% scheduleInstanceNumber;
				m_status = DEVIO_BAD_PARAMETERS;
				return false;
			}

			PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod = exceptionPeriod->pFirstDay->pFirstTimePeriod;

			if ( !parseAll(timePeriod, specialEvent->listOfTimeValues, scheduleDefault, scheduleInstanceNumber) )
				return false;

			specialEvent->eventPriority = eventPriority;
		}
		else
		{
			// Nouvelle entrée de calendrier
			if ( !specialEvent.get() || !specialEvent->period.calendarReference.hasValue() )
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Planning %d: Bad ExceptionPeriod name: %s")
					% m_equipment.id
					% m_equipment.layerStack()->id
					% scheduleInstanceNumber
					% exceptionPeriod->achName;
				m_status = DEVIO_BAD_PARAMETERS;
				return false;
			}

			CalendarObjects::iterator calendarIt = m_calendarObjects.find( specialEvent->period.calendarReference.getInstanceNumber() );
			if ( calendarIt == m_calendarObjects.end() )
			{
				LoggerDevIO(DEVIO_SCR_RED, "\n Equipment(%s) on %s: Planning %d: Bad ExceptionPeriod name: %s")
					% m_equipment.id
					% m_equipment.layerStack()->id
					% scheduleInstanceNumber
					% exceptionPeriod->achName;
				m_status = DEVIO_BAD_PARAMETERS;
				return false;
			}

			CalendarObject & calendarObject = calendarIt->second;
			calendarObject.dateList.push_back( ASN::BACnetCalendarEntry() );

			if ( !parse(exceptionPeriod, calendarObject.dateList.back(), scheduleInstanceNumber) )
				return false;
		}

		exceptionPeriod = exceptionPeriod->pNextExceptionPeriod;
	}

	if ( specialEvent.get() )
		exceptionSchedule.push_back( *specialEvent );

	if ( exceptionSchedule.empty() )
		exceptionSchedule = EmptyValue;

	return true;
}

bool ActionWritePlanning::parse(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, ASN::BACnetCalendarEntry & calendarEntry, unsigned long scheduleInstanceNumber)
{
	if (exceptionPeriod->usStartMonth == exceptionPeriod->usStopMonth &&
		exceptionPeriod->usStartDay == exceptionPeriod->usStopDay)
	{
		calendarEntry.date.setYear( DateTag::Unspecified );
		calendarEntry.date.setMonth(static_cast<unsigned char>(exceptionPeriod->usStartMonth ));
		calendarEntry.date.setMonthDay(static_cast<unsigned char>(exceptionPeriod->usStartDay ));
		calendarEntry.date.setWeekDay( DateTag::Unspecified );
	}
	else
	{
		calendarEntry.dateRange.startDate.setYear( DateTag::Unspecified );
		calendarEntry.dateRange.startDate.setMonth(static_cast<unsigned char>(exceptionPeriod->usStartMonth ));
		calendarEntry.dateRange.startDate.setMonthDay(static_cast<unsigned char>(exceptionPeriod->usStartDay ));
		calendarEntry.dateRange.startDate.setWeekDay( DateTag::Unspecified );
		calendarEntry.dateRange.endDate.setYear( DateTag::Unspecified );
		calendarEntry.dateRange.endDate.setMonth(static_cast<unsigned char>(exceptionPeriod->usStopMonth ));
		calendarEntry.dateRange.endDate.setMonthDay(static_cast<unsigned char>(exceptionPeriod->usStopDay ));
		calendarEntry.dateRange.endDate.setWeekDay( DateTag::Unspecified );
	}

	return true;
}

void ActionWritePlanning::createWritePropertyActions()
{
	for ( CalendarObjects::iterator calendarIt = m_calendarObjects.begin(); calendarIt != m_calendarObjects.end(); ++calendarIt )
	{
		calendarIt->second.appendWritePropertyActions(m_equipment, calendarIt->first, m_listOfActionWriteProperty);
	}

	for ( ScheduleObjects::iterator scheduleIt = m_scheduleObjects.begin(); scheduleIt != m_scheduleObjects.end(); ++scheduleIt )
	{
		scheduleIt->second.appendWritePropertyActions(m_equipment, scheduleIt->first, m_listOfActionWriteProperty);
	}
}

Action::Result ActionWritePlanning::writeProperty()
{
	if ( m_currentActionWriteProperty == m_listOfActionWriteProperty.end() )
	{
		return Completed;
	}

	return startSubAction(
		*m_currentActionWriteProperty,
		this, &ActionWritePlanning::subActionWritePropertyCompleted
		);
}

Action::Result ActionWritePlanning::subActionWritePropertyCompleted(Result subActionResult, ActionWritePropertyAny & subAction)
{
	m_currentActionWriteProperty->reset();

	if ( subActionResult == Failed )
	{
		m_status = subAction.status();
		return Failed;
	}

	++m_currentActionWriteProperty;
	return writeProperty();
}

bool ActionWritePlanning::iso88591ToAnyPrimitiveTag(unsigned short dataType, const char * iso88591Value, AnyPrimitiveTag & anyValue)
{
	switch ( dataType )
	{
		case PrimitiveTag::NullType:
		{
			NullTag tag;
			tag = NullValue;
			anyValue = tag;
			return true;
		}

		case PrimitiveTag::BooleanType:
		{
			return Iso88591ToAnyPrimitiveTag<BooleanTag, bool>::convert( iso88591Value, anyValue );
		}

		case PrimitiveTag::UnsignedIntegerType:
		{
			return Iso88591ToAnyPrimitiveTag<UnsignedIntegerTag, unsigned long>::convert( iso88591Value, anyValue );
		}

		case PrimitiveTag::SignedIntegerType:
		{
			return Iso88591ToAnyPrimitiveTag<SignedIntegerTag, long>::convert( iso88591Value, anyValue );
		}

		case PrimitiveTag::RealType:
		{
			return Iso88591ToAnyPrimitiveTag<RealTag, float>::convert( iso88591Value, anyValue );
		}

		case PrimitiveTag::DoubleType:
		{
			return Iso88591ToAnyPrimitiveTag<DoubleTag, double>::convert( iso88591Value, anyValue );
		}

		// TODO: case PrimitiveTag::OctetStringType:

		case PrimitiveTag::CharacterStringType:
		{
			CharacterStringTag tag;
			tag.setIso88591( iso88591Value );
			anyValue = tag;
			return true;
		}

		// TODO: case PrimitiveTag::BitStringType:

		case PrimitiveTag::EnumeratedType:
		{
			std::stringstream ss;
			ss << iso88591Value;

			unsigned long cValue;
			ss >> cValue;
			if ( !ss )
				return false;

			EnumeratedTag tag;
			tag.setNumeric( cValue );
			anyValue = tag;
			return true;
		}

		// TODO: case PrimitiveTag::DateType:
		// TODO: case PrimitiveTag::TimeType:
		// TODO: case PrimitiveTag::BACnetObjectIdentifierType:
	}

	return false;
}


} }
