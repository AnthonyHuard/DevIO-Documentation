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

#ifndef _bacnetie_ActionWritePlanning_h_
#define _bacnetie_ActionWritePlanning_h_

#include "BACnetIE/Action.h"
#include "BACnetIE/ActionWriteProperty.h"
#include "DevIOKitXmlTimeZone.h"
#include <map>

namespace DevIO { namespace BACnetIE
{

	class ActionWritePlanning : public Action
	{
		public:
			typedef DevIOSharedPtr<ActionWritePlanning> Ptr;

			ActionWritePlanning(Equipment & equipment, const char * planningFileName);

			USHORT status() const;

		protected:
			typedef std::list<ActionWritePropertyAny::Ptr> ListOfActionWriteProperty;
			typedef SequenceOf<ASN::BACnetTimeValue> ListOfTimeValues;
			typedef SequenceOf<ASN::BACnetCalendarEntry> CalendarEntryList;
			typedef SequenceOf<ASN::BACnetSpecialEvent> SpecialEventArray;

			class DailyScheduleArray : public SequenceOf<ASN::BACnetDailySchedule>
			{
				public:
					DailyScheduleArray();
					ASN::BACnetDailySchedule & operator[](E_DEVIO_TIME_ZONE_ID_DAY eIDDay);
			};

			class BACnetObject
			{
				protected:
					BACnetObject() {}

					template <class T>
					ActionWritePropertyAny::Ptr createWritePropertyAction(
						Equipment & equipment,
						const BACnetObjectIdentifierTag & objectIdentifier,
						const ASN::BACnetPropertyIdentifier & propertyIdentifier,
						T & tag )
					{
						ActionWriteProperty<T>::Ptr action( new ActionWriteProperty<T>(equipment, objectIdentifier, propertyIdentifier) );
						action->setValue( tag );
						return castDevIOSharedPtr( action );
					}
			};

			class CalendarObject : public BACnetObject
			{
				public:
					void appendWritePropertyActions(Equipment & equipment, unsigned long instanceNumber, ListOfActionWriteProperty & actions);

					CalendarEntryList dateList;
			};

			class ScheduleObject : public BACnetObject
			{
				public:
					void appendWritePropertyActions(Equipment & equipment, unsigned long instanceNumber, ListOfActionWriteProperty & actions);

					DailyScheduleArray weeklySchedule;
					SpecialEventArray exceptionSchedule;
					AnyPrimitiveTag scheduleDefault;
			};

			virtual std::string traceName() const;
			virtual Result start();

			bool parseAll(PDEVIO_TIME_ZONE_PLANNING planning);
			bool parse(PDEVIO_TIME_ZONE_PLANNING planning);
			bool parseAll(PDEVIO_TIME_ZONE_DAY day, DailyScheduleArray & weeklySchedule, const AnyPrimitiveTag & scheduleDefault, unsigned long scheduleInstanceNumber);
			bool parse(PDEVIO_TIME_ZONE_DAY day, DailyScheduleArray & weeklySchedule, const AnyPrimitiveTag & scheduleDefault, unsigned long scheduleInstanceNumber);
			bool parseAll(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, ListOfTimeValues & listOfTimeValues, const AnyPrimitiveTag & scheduleDefault, unsigned long scheduleInstanceNumber);
			bool parse(PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod, ASN::BACnetTimeValue & timeValue, unsigned long scheduleInstanceNumber);
			bool parseAll(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, SpecialEventArray & exceptionSchedule, const AnyPrimitiveTag & scheduleDefault, unsigned long scheduleInstanceNumber);
			bool parse(PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod, ASN::BACnetCalendarEntry & calendarEntry, unsigned long scheduleInstanceNumber);

			void createWritePropertyActions();
			Result writeProperty();
			Result subActionWritePropertyCompleted(Result subActionResult, ActionWritePropertyAny & subAction);

			static bool iso88591ToAnyPrimitiveTag(unsigned short dataType, const char * iso88591Value, AnyPrimitiveTag & anyValue);

			const std::string m_planningFileName;
			USHORT m_status;
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;

			typedef std::map<unsigned long, CalendarObject> CalendarObjects;
			CalendarObjects m_calendarObjects;

			typedef std::map<unsigned long, ScheduleObject> ScheduleObjects;
			ScheduleObjects m_scheduleObjects;

			ListOfActionWriteProperty m_listOfActionWriteProperty;
			ListOfActionWriteProperty::iterator m_currentActionWriteProperty;
	};

} }

#endif // _bacnetie_ActionWritePlanning_h_
