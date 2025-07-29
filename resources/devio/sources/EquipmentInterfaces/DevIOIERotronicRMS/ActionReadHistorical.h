//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _rotronicRMSie_ActionReadHistorical_h_
#define _rotronicRMSie_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"
#include "Interface.h"

#define INDEX	"IeContext"
namespace DevIO { namespace rotronicRMSIE
{
	struct LastValues 
	{
		USHORT usState;
		USHORT	usType;
		_DEVIO_VALUE sValue;
		_DEVIO_TIME sTime;
	};

	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);
			~ActionReadHistorical();

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

		private:
			Result readHistoricalOneData(const std::string&from, const std::string& to);
			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);	
			Result subActionAuthentification();
			Result subActionHttpPostTokenCompleted(Result subActionResult, ActionHttp & subAction);
			Result readRecords(json_spirit::mArray dataArray);

			void realTimeData();
			void setState(USHORT usState);

			bool rmstoDevioDate(const std::string& horo, _DEVIO_TIME *pTime);
			void rmsRequestDate(std::string& date, time_t ulTime);
			void rmsStartHistoricalDate(std::string&from, std::string& to);

			std::string m_historicalContext;
			std::string m_failedHistoricalContext;
			USHORT m_currentData;
			std::set<int> m_realTimeData;
			
			HANDLE m_historicalHandle;
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
	};

} }

#endif