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

#ifndef _bacnetie_ActionReadPlanning_h_
#define _bacnetie_ActionReadPlanning_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/ActionReadProperty.h"
#include "BACnetIE/ActionReadArrayProperty.h"
#include "BACnetIE/ActionReadPropertyMultiple.h"
#include "DevIOKitXmlTimeZone.h"
#include <map>

namespace DevIO { namespace BACnetIE
{

	class ActionReadPlanning : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionReadPlanning> Ptr;

			ActionReadPlanning(Equipment & equipment, const char * planningFileName);

			USHORT status() const;

		protected:
			typedef SequenceOf<BACnetObjectIdentifierTag> ObjectIdentifierArray;
			typedef ActionReadArrayProperty<BACnetObjectIdentifierTag> ActionReadPropertyObjectIdentifiers;
			typedef SequenceOf<ASN::BACnetTimeValue> ListOfTimeValues;

			class CalendarObject
			{
				public:
					ActionReadPropertyMultiple::Ptr createReadPropertiesAction(Equipment & equipment, const BACnetObjectIdentifierTag & objectIdentifier);

					typedef SequenceOf<ASN::BACnetCalendarEntry> CalendarEntryList;
					CalendarEntryList dateList;
					USHORT dateListStatus;
			};

			class ScheduleObject
			{
				public:
					ActionReadPropertyMultiple::Ptr createReadPropertiesAction(Equipment & equipment, const BACnetObjectIdentifierTag & objectIdentifier);
					void createReadPropertiesAction2(ActionReadPropertyMultiple::Ptr readAction, const BACnetObjectIdentifierTag & objectIdentifier);

					CharacterStringTag objectName;
					USHORT objectNameStatus;

					typedef SequenceOf<ASN::BACnetDailySchedule> DailyScheduleArray;
					DailyScheduleArray weeklySchedule;
					USHORT weeklyScheduleStatus;

					typedef SequenceOf<ASN::BACnetSpecialEvent> SpecialEventArray;
					SpecialEventArray exceptionSchedule;
					USHORT exceptionScheduleStatus;

					AnyPrimitiveTag scheduleDefault;
					USHORT scheduleDefaultStatus;
			};

			virtual std::string traceName() const;
			virtual Result start();
			Result subActionReadDeviceObjectListCompleted(Result subActionResult, ActionReadPropertyObjectIdentifiers & subAction);
			Result readObjectProperties();
			Result subActionReadCurrentObjectPropertiesCompleted(Result subActionResult, ActionReadPropertyMultiple & subAction);
			void skipIgnoredObjectTypes();
			Result readPlannings();
			bool readPlanning(unsigned long scheduleInstanceNumber, const ScheduleObject & scheduleObject);
			bool readPlanningDays(
				unsigned long scheduleInstanceNumber,
				const AnyPrimitiveTag & scheduleDefault,
				const ScheduleObject::DailyScheduleArray & weeklySchedule,
				DevIO::kit::TimeZone::DayInserter & insertDay );
			bool readDay(unsigned long scheduleInstanceNumber, const AnyPrimitiveTag & scheduleDefault, const ListOfTimeValues & listOfTimeValues, PDEVIO_TIME_ZONE_DAY day);
			bool readExceptionPeriod(
				unsigned long scheduleInstanceNumber,
				const AnyPrimitiveTag & scheduleDefault,
				PDEVIO_TIME_ZONE_PLANNING planning,
				const ASN::BACnetSpecialEvent & specialEvent,
				unsigned short specialEventIndex );
			bool readExceptionPeriod(
				unsigned long scheduleInstanceNumber,
				const AnyPrimitiveTag & scheduleDefault,
				PDEVIO_TIME_ZONE_PLANNING planning,
				const ASN::BACnetSpecialEvent & specialEvent,
				const std::string & exceptionPeriodName,
				const ASN::BACnetCalendarEntry & calendarEntry );
			bool readExceptionPeriodDay(
				unsigned long scheduleInstanceNumber,
				const AnyPrimitiveTag & scheduleDefault,
				const ListOfTimeValues & listOfTimeValues,
				PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod );

			static bool anyPrimitiveTagToIso88591(const AnyPrimitiveTag & anyValue, std::ostringstream & iso88591Value);

			const std::string m_planningFileName;
			USHORT m_status;
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;

			ObjectIdentifierArray m_objectIdentifiers;
			ObjectIdentifierArray::const_iterator m_currentObjectIdentifierIt;

			typedef std::map<unsigned long, CalendarObject> CalendarObjects;
			CalendarObjects m_calendarObjects;

			typedef std::map<unsigned long, ScheduleObject> ScheduleObjects;
			ScheduleObjects m_scheduleObjects;
	};

} }

#endif // _bacnetie_ActionReadPlanning_h_
