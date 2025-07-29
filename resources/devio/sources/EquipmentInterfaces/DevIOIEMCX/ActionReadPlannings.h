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

#ifndef _MCXIE_ActionReadPlannings_h_
#define _MCXIE_ActionReadPlannings_h_

#include "ActionReadWritePlannings.h"
#include "ActionReadPlanning.h"

namespace DevIO { namespace MCXIE
{

	class ActionReadPlannings : public ActionReadWritePlannings
	{
		#define RANGE_HVAC 18
		#define RANGE_LIGHT 22
		#define RANGE_BANK 21
		public:
			ActionReadPlannings(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			Result NextAction();
			bool GetAddress();
			DevIO::kit::TimeZone::FileOrderAutoPtr m_fileOrder;
			const std::string m_planningFileName;
			const std::string m_planningParameter;
			std::list<std::string> HVACList;
			std::list<std::string> LightList;
			std::list<std::string> MiscellaneousList;
			std::list<std::string> BankHolidaysList;
			int currentNumberHVAC;
			int currentNumberLight;
			int currentNumberMiscellaneous;
			int currentNumberBankHolidays;
			std::string RangeHVAC(std::string start);
			std::string RangeLight(std::string start);
			std::string RangeBank(std::string start);
			Result subActionReadHVAC(Result subActionResult, ActionReadHVAC & subAction);
			Result subActionReadLight(Result subActionResult, ActionReadLight & subAction);
			Result subActionReadMiscellaneous(Result subActionResult, ActionReadMiscellaneous & subAction);
			Result subActionReadBankHolidays(Result subActionResult, ActionReadBankHolidays & subAction);
			
	};

} }

#endif 