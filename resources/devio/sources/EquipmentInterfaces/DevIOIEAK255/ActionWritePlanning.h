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

#ifndef _ak255_ActionWritePlanning_h_
#define _ak255_ActionWritePlanning_h_

#include "ActionHttp.h"


namespace DevIO { namespace AK255IE
{
	struct StoreScheduleInfos;
	struct SceduleInfos;
	struct HolidaysInfos;
	class ZoneInfos;
	struct SceduleLightingInfos;
	class ActionWriteStoreShedule;
	class ActionWriteHoliday;
	class ActionWriteSchedule;
	class ActionWriteLightingZone;

	class ActionWritePlanning : public Action
	{
		public:
			bool checkResponse();
			ActionWritePlanning(Equipment & equipment, const char * planningFileName, const std::string& adrInfos);
			USHORT status() const;

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionWriteHolidaysCompleted(Result subActionResult, ActionWriteHoliday & subAction);
			Result subActionWriteScheduleCompleted(Result subActionResult, ActionWriteSchedule & subAction);
			Result subActionWeadLightingZoneCompleted(Result subActionResult, ActionWriteLightingZone & subAction);

			bool ParseAllPlanning();
			bool parseStorePlanning(PDEVIO_TIME_ZONE_PLANNING planning);
			bool parseHolidayPlanning(PDEVIO_TIME_ZONE_PLANNING planning);
			bool parseSchedulePlanning(PDEVIO_TIME_ZONE_PLANNING planning);
			bool parseLightZonePlanning(PDEVIO_TIME_ZONE_PLANNING planning);
			UINT decodeName(std::string name, std::string prefix, std::string sep);

		private:
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;
			const std::string m_planningFileName;
			std::string m_adrInfos;
			USHORT m_status;
			std::vector<StoreScheduleInfos> m_vStoreShedule;
			std::vector<HolidaysInfos> m_vHolidays;
			std::map< UINT, std::vector<SceduleInfos> > m_schedules;
			std::map< ZoneInfos, std::vector<SceduleLightingInfos>> m_vScheduleLightInfos;
	};

	class ActionWritePlanningCommun : public Action
	{
	public:
		ActionWritePlanningCommun(Equipment & equipment);


	protected:
		Result checkHttpRespnse(Result subActionResult, ActionHttp & subAction);
	};

	/////////////////////////////////////////////////////////////////////////////////////////
	class ActionWriteStoreShedule : public ActionWritePlanningCommun
	{
	public:
		ActionWriteStoreShedule(Equipment & equipment, const std::vector<StoreScheduleInfos>& vStoreInfos);

	protected:
		virtual std::string traceName() const;
		virtual Result start();

		Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);

	private:
		std::vector<StoreScheduleInfos> m_vStoreShedule;;

	};

	/////////////////////////////////////////////////////////////////////////////////////////
	class ActionWriteHoliday : public ActionWritePlanningCommun
	{

	public:
		ActionWriteHoliday(Equipment & equipment, const std::vector<HolidaysInfos>& vHolidayInfos);

	protected:
		virtual std::string traceName() const;
		virtual Result start();

		Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);

	private:
		std::vector<HolidaysInfos> m_vHolidays;;

	};
	/////////////////////////////////////////////////////////////////////////////////////////
	class ActionWriteSchedule : public ActionWritePlanningCommun
	{
	public:
		ActionWriteSchedule(Equipment & equipment, const std::map< UINT, std::vector<SceduleInfos> >& schedules);

	protected:
		virtual std::string traceName() const;
		virtual Result start();

		Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);

	private:
		std::map< UINT, std::vector<SceduleInfos> > m_schedules;
	};

	/////////////////////////////////////////////////////////////////////////////////////////
	class ActionWriteLightingZone : public ActionWritePlanningCommun
	{
	public:
		ActionWriteLightingZone(Equipment & equipment, const std::map< ZoneInfos, std::vector<SceduleLightingInfos> >& schedulesLightInfos);

	protected:
		virtual std::string traceName() const;
		virtual Result start();

		Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);

	private:
		std::map< ZoneInfos, std::vector<SceduleLightingInfos>> m_vScheduleLightInfos;
	};

} }

#endif