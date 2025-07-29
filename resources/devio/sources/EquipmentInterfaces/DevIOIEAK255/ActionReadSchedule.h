//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _AK255IE_ActionReadSchedule_h_
#define _AK255IE_ActionReadSchedule_h_

#include "ActionReadPlanning.h"
#include "ActionHttp.h"

namespace DevIO { namespace AK255IE
{
	struct SceduleInfos
	{
		SceduleInfos() { m_weekDays.assign(7, false); m_holidays.assign(8, false);}
		UINT m_scheduleId;
		UINT m_numSchedule;
		UINT m_startHour;
		UINT m_endHour;
		UINT m_startMinute;
		UINT m_endMinute;
		std::vector<bool> m_weekDays;
		std::vector<bool> m_holidays;
		std::string m_name;
		std::string m_status;
		std::string m_sWeeksDays;
		std::string m_sHolidays;
	};

	class ActionReadSchedules : public ActionReadPlanningCommun
	{
	public:
		ActionReadSchedules(Equipment & equipment);
		std::vector<UINT> getSchedulesIndex() const { return m_vScheduleIndex; }

	protected:
		virtual std::string traceName() const;
		virtual Result start();

		Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
		bool parseXmlNodeSchedules(xmlNode* Schedule);

	private:
		UINT m_id;
		std::vector<UINT> m_vScheduleIndex;

	};


	class ActionReadSchedule : public ActionReadPlanningCommun
	{
		public:
			ActionReadSchedule(Equipment & equipment, UINT& index);
			std::vector<SceduleInfos> getScheduleInfos() const { return m_vScheduleInfos; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			bool parseXmlNodeScheduleDetails(xmlNode* ScheduleDetails, const std::string& scheduleDesc, const std::string& enabled);

		private:
			UINT m_id;
			std::vector<SceduleInfos> m_vScheduleInfos;

	};

} }

#endif
