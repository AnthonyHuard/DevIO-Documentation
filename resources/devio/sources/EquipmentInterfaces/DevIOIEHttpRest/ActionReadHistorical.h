//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _generiqueie_ActionReadHistorical_h_
#define _generiqueie_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"
#include "Interface.h"

#define INDEX		"LastDateTime"
namespace DevIO { namespace GeneriqueIE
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

			typedef std::map<std::string,int> HistoricalAddrMap;
			typedef std::map<std::string,int>::iterator itHistoricalAddrMap;
			typedef std::pair<std::string,int> historicalAddrMapPair;

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

		private:
			Result readFile();
			Result ack();
			Result subActionHttpGetPostCompleted(Result subActionResult, ActionHttp & subAction);
			Result readHistorical();
			bool stringtoDevioDate(std::string horo,_DEVIO_TIME *pTime);
			void replace(std::string& str, const std::string& from, const std::string& to);
			void sendLastValueRealTime();
			void setState(USHORT usState);
			void historicalContext();

			bool m_ackFile;
			int m_numberofRecord;	
			std::set<int> m_lastValue;
			DevIOTime m_lastRecordInCtx;
			DevIOTime m_saveLastRecord;
			
			HANDLE m_historicalHandle;
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
	};

} }

#endif