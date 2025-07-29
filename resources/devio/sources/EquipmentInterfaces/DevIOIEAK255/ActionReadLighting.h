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

#ifndef _AK255IE_ActionReadLighting_h_
#define _AK255IE_ActionReadLighting_h_

#include "ActionReadPlanning.h"
#include "ActionHttp.h"

namespace DevIO { namespace AK255IE
{
	class ZoneInfos
	{
	public:
		ZoneInfos() { index = 0; }
		std::string name;
		UINT index;
		std::string type;
		std::string stype;
		std::string status;
		bool operator<(const ZoneInfos & rhs) const
		{
			if (index < rhs.index) return true;
			return false;
		}
	};

	struct SceduleLightingInfos
	{
		SceduleLightingInfos() { m_weekDays.assign(7, false); m_holidays.assign(8, false);}
		UINT m_scheduleId;
		UINT m_startHour;
		UINT m_endHour;
		UINT m_startMinute;
		UINT m_endMinute;
		std::vector<bool> m_weekDays;
		std::vector<bool> m_holidays;
		std::string m_type;
		std::string m_sWeekDays;
		std::string m_sHolidays;
		ZoneInfos m_zone;
	};

	class ActionReadLighting : public ActionReadPlanningCommun
	{
	public:
		ActionReadLighting(Equipment & equipment);
		std::vector<ZoneInfos> getZones() const { return m_vZones; }

	protected:
		virtual std::string traceName() const;
		virtual Result start();

		Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
		bool parseXmlNodeDevice(xmlNode* device);

	private:
		std::vector<ZoneInfos> m_vZones;

	};


	class ActionReadLightingZone : public ActionReadPlanningCommun
	{
		public:
			ActionReadLightingZone(Equipment & equipment, const ZoneInfos& zoneInfos);
			std::map< ZoneInfos, std::vector<SceduleLightingInfos> >& getScheduleLightInfos() { return m_vScheduleLightInfos; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			bool parseXmlNodeSchedules(xmlNode* Schedules, std::vector<SceduleLightingInfos>& vLightingZone);
			bool parseXmlNodeSchedule(xmlNode* Schedule, SceduleLightingInfos& lightingInfos);

		private:
			ZoneInfos m_zoneInfos;
			std::map< ZoneInfos, std::vector<SceduleLightingInfos> > m_vScheduleLightInfos;

	};

} }

#endif
