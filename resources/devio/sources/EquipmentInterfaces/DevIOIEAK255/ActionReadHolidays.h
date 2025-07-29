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

#ifndef _AK255IE_ActionReadHolidays_h_
#define _AK255IE_ActionReadHolidays_h_

#include "ActionReadPlanning.h"
#include "ActionHttp.h"

namespace DevIO { namespace AK255IE
{

	struct HolidaysInfos
	{
		HolidaysInfos() { m_id = 0; m_openHour = 0; m_openMinute = 0; m_closeHour = 0; m_closeMinute = 0; m_startMonth = 0; m_startDay = 0; m_endMonth = 0; m_endDay = 0; }
		UINT m_id;
		UINT m_openHour;
		UINT m_openMinute;
		UINT m_closeHour;
		UINT m_closeMinute;
		UINT m_startMonth;
		UINT m_startDay;
		UINT m_endMonth;
		UINT m_endDay;
		std::string m_desc;
	};

	class ActionReadHolidays : public ActionReadPlanningCommun
	{
		public:
			ActionReadHolidays(Equipment & equipment);
			std::vector<HolidaysInfos> getHolidaysInfos() const { return m_vHolidaysInfos; }

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			bool parseXmlNodeHoliday(xmlNode* holiday);

		private:
			UINT m_index;
			std::vector<HolidaysInfos> m_vHolidaysInfos;

	};

} }

#endif
