//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _orangeie_ActionReadHistorical_h_
#define _orangeie_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"

//STREAM FLAG 
#define	STREAM_FLAG	"STREAM"

namespace DevIO { namespace OrangeIE
{

	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

		private:
			void setState(USHORT usState);
			void getTimeRange(std::ostringstream& timeRange, time_t& ulTime);
			void updateContextHistory(const std::string& date);
			bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);
			bool saveAllData();
			bool decodeData(json_spirit::mArray jsonArray);
			Result readHistoricalUnsolicitedCnx();
			Result readHistoricalSolicitedCnx();
			Result resquestData();
			Result resquestData(const std::string& timeRange);
			Result updateIdentifierFormat();
			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetDefaultDataStreamIdCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpPatchCompleted(Result subActionResult, ActionHttp & subAction);

			std::string m_devEUI;
			std::string m_streamId;
			std::ostringstream m_timeRange;
			std::ostringstream m_ssMaxD;	
			std::vector<Equipment::s_msgInfo> m_msgsack;
			json_spirit::mArray m_solicitedJsonArray;
			json_spirit::mArray m_unsolicitedJsonArray;
			DevIOTime m_lastTimeInCtx;
			bool m_updateStreamId;

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;	
	};
}}
#endif