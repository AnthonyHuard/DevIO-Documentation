//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _trsiiie_ActionReadPlanning_h_
#define _trsiiie_ActionReadPlanning_h_

#include "Action.h"
#include "PlanningData.h"
#include "ActionHttp.h"

namespace DevIO { namespace AK255IE
{
	class ActionReadSchedules;
	class ActionReadSchedule;
	struct SceduleInfos;
	class ActionReadHolidays;
	struct HolidaysInfos;
	class ActionReadStoreSchedule;
	class ZoneInfos;
	struct StoreScheduleInfos;
	struct SceduleLightingInfos;
	class ActionReadLighting;
	class ActionReadLightingZone;

	class ActionReadPlanning : public Action, public PlanningData
	{
		public:
			typedef DevIOSharedPtr<ActionReadPlanning> Ptr;
			
			ActionReadPlanning(Equipment & equipment, const char * planningFileName, const std::string& adrInfos);
			
			USHORT status() const;

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionReadStoreScheduleCompleted(Result subActionResult, ActionReadStoreSchedule & subAction);
			Result subActionReadHolidaysCompleted(Result subActionResult, ActionReadHolidays & subAction);
			Result subActionReadSchedulesCompleted(Result subActionResult, ActionReadSchedules & subAction);
			Result subActionReadScheduleCompleted(Result subActionResult, ActionReadSchedule & subAction);
			Result subActionReadLightingCompleted(Result subActionResult, ActionReadLighting & subAction);
			Result subActionReadLightingZoneCompleted(Result subActionResult, ActionReadLightingZone & subAction);

			Result addToFileStoreScuedule();
			Result addToFileHolidays();
			Result addToFileScuedule();
			Result addToFileLightingZone();
			void DayAdd(DevIO::kit::TimeZone::DayAutoPtr &dayPtr, UINT startHour, UINT startMinute, UINT stopHour, UINT stopMinute,  UINT numPeriode, const std::string& periodeName, const std::string& inPeriodeValue, bool active = false);
			DEVIO_TIME_ZONE_EXCEPTION_PERIOD* ExceptionAdd(DevIO::kit::TimeZone::PlanningAutoPtr &planningPtr, UINT startMonth, UINT startDay, UINT stopMonth, UINT stopDay, UINT startHour, UINT startMinute, UINT stopHour, UINT stopMinute, UINT numHoliday = 1 , bool active = false);
			void ExceptionPeriodAdd(DevIO::kit::TimeZone::PlanningAutoPtr &planningPtr, DevIO::kit::TimeZone::ExceptionPeriodAutoPtr& exceptionPeriodPtr, DevIO::kit::TimeZone::DayAutoPtr &dayPtr, UINT numHoliday, UINT numProgramme, bool active = false);
			std::string getNameDay(e_DevIOTimeZoneIdDay eDay);
			std::string getStringWeekDays(IN const std::vector<bool> &vWeekDays);
			std::string getStringHolidays(IN const std::vector<bool> &vHolidays);

		private:
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;
			const std::string m_planningFileName;
			std::string m_adrInfos;
			std::vector<UINT> m_ScheduleIndex; //Id Scedule
			std::vector<StoreScheduleInfos> m_vStoreShedule;
			std::vector<HolidaysInfos> m_vHolidays;
			std::map< UINT, std::vector<SceduleInfos> > m_schedules;
			std::vector<ZoneInfos> m_vZones;
			std::map< ZoneInfos, std::vector<SceduleLightingInfos>> m_vScheduleLightInfos;
			USHORT m_status;
			UINT m_currentId;
	};

	class ActionReadPlanningCommun : public Action
	{
	public:
		ActionReadPlanningCommun(Equipment & equipment);


	protected:
		virtual std::string traceName() const;
		virtual Result start();
		virtual Result checkHttpRespnse(Result subActionResult, ActionHttp & subAction);

		bool getStartAndEndTime(IN const std::string &OnTime, IN const std::string &OffTime, OUT UINT &onHour, OUT UINT &onMinute, OUT UINT &offHour, OUT UINT &offMinute);
		bool getStartAndEndTDate(IN const std::string &OnDate, IN const std::string &OffDate, OUT UINT &onMonth, OUT UINT &onDay, OUT UINT &offMonth, OUT UINT &offDay);
		bool getWeekDays(IN const std::string &weekdays, OUT std::vector<bool> &vWeekDays);
		bool getHolidays(IN const std::string &holidays, OUT std::vector<bool> &vHolidays);
		

	};


} }
#endif
