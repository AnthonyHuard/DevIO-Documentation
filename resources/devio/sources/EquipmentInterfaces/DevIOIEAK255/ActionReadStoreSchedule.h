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

#ifndef _AK255IE_ActionReadStoreSchedule_h_
#define _AK255IE_ActionReadStoreSchedule_h_

#include "ActionReadPlanning.h"
#include "ActionHttp.h"

namespace DevIO { namespace AK255IE
{

	struct StoreScheduleInfos
	{
		UINT m_DayId;
		UINT m_openHour;
		UINT m_openMinute;
		UINT m_closeHour;
		UINT m_closeMinute;
	};

	class ActionReadStoreSchedule : public ActionReadPlanningCommun
	{
		public:
			ActionReadStoreSchedule(Equipment & equipment);
			std::vector<StoreScheduleInfos> getStoreSheduleInfos() const { return m_vStoreScheduleInfos; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			bool parseXmlNodeDays(xmlNode* nodeDays);
			bool parseXmlNodeDay(xmlNode* nodeDay);

		private:
			std::vector<StoreScheduleInfos> m_vStoreScheduleInfos;

	};

} }

#endif
