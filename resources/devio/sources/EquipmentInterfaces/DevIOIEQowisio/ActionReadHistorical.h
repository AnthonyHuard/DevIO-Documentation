//----------------------------------------------------------------------------|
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
#ifndef _qowisio_ActionReadHistorical_h_
#define _qowisio_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"

#define NXTMP				"NextTimstamp"
#define LSTMP				"LastTimstamp"
#define TMP_SEPARATOR		"."
namespace DevIO { namespace QowisioIE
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

			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);
			Result startHistoSubAction();
			void setState(USHORT usState);

		private:
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;

			bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);
			VOID proceedHoro( std::string horo, unsigned long *pulTime );
			bool recordMesures(int index,std::string dataAdress);
			void unsolicitedReadData(std::map<std::string,LastValues> UMesures);

			HANDLE m_historicalHandle;
			USHORT m_numberOfHistoricalRecord;
			std::map<std::string,std::string> m_Mesures;
			std::map<std::string,std::string> m_LastTimstamp;
			std::map<std::string,LastValues> m_lastValues;
			DEVIO_OBJECT_NUMBER m_index;
			unsigned long m_totalmesures;
			std::string m_valueName;
			std::string m_blocAddress;
			std::string m_fullAddress;	
			std::string m_eqAdr;
			unsigned long m_recordNbr;
			bool m_udcnxReadHisto;
	};

} }

#endif
