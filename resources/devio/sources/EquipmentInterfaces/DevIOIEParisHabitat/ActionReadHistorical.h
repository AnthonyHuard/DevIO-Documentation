//----------------------------------------------------------------------------|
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
//----------------------------------------------------------------------------|

#ifndef _phabitat_ActionReadHistorical_h_
#define _phabitat_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"

#define MISSING "_MISSING"
namespace DevIO { namespace PhabitatIE
{
	struct LastValues 
	{
		LastValues() {}
		LastValues(USHORT s, USHORT t, _DEVIO_VALUE v, _DEVIO_TIME d) : usState(s), usType(t), sValue(v), sTime(d) {}
		USHORT usState;
		USHORT usType;
		_DEVIO_VALUE sValue;
		_DEVIO_TIME sTime;
	};
	typedef std::map<std::string, LastValues> recordMap;
	typedef std::map<std::string, recordMap> recordBlocMap;

	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);
			~ActionReadHistorical();

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			Result subActionHttpsPostCompleted(Result subActionResult, ActionHttp & subAction);
			void setState(USHORT usState);

		private:
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;

			const std::string dateToString(time_t ulTime);
			const std::string currentDate();
			const std::string startDate();
			void unsolicitedReadData(const std::string& blocAddress, recordMap& values);
			void unsolicitedReadOneData(recordMap& values);
			void setLastValue(const std::string& blocAddress, const std::string& dataAddress, _DEVIO_HISTO_RECORD& sRecord);
			bool recordTime( const std::string& date, _DEVIO_TIME& rt, USHORT us);
			bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);

			Result recordMesures(json_spirit::mObject& counter);

			HANDLE m_historicalHandle;
			USHORT m_numberOfHistoricalRecord;
			recordBlocMap m_lastValues;
			bool m_udcnxReadHisto;
	};
}}
#endif