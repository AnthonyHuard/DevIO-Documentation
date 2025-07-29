//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ozwx72ie_ActionReadTrend_h_
#define _ozwx72ie_ActionReadTrend_h_

#include "ActionReadHistorical.h"
#include "ActionHttp.h"

namespace DevIO { namespace OZWx72IE {

	class ActionAuthentification;
	class ActionReadTrend :public ActionReadHistorical 
	{
		public:

			struct s_dataValue
			{
				std::string date;
				std::string heure;
				std::string value;
			};
			typedef std::vector<s_dataValue> dataValues;
			typedef std::map<int, dataValues> trendData;
			typedef std::map<int, dataValues>::iterator itrendData;
			typedef std::pair<int, dataValues>trendData_pair;

			ActionReadTrend(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest, int trendNr);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			Result subActionTrend();
			Result subActionReadData(const std::string& data);
			Result readHistorical();

			ULONG dateTimeToTime_t(const std::string& date, const std::string& hour);

			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction);

			int m_trendNr;
			USHORT m_numberOfHistoricalRecord;
			trendData m_trendData;
	};
}}
#endif