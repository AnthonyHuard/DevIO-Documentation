//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _sigfoxie_ActionReadHistorical_h_
#define _sigfoxie_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"
#include "ActionTimer.h"

namespace DevIO { namespace SigFoxIE
{

	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionTimerForRateLimiting(Result subActionResult, ActionTimer & subAction);
			void setState(USHORT usState);
			bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);

		private:
			bool AddData(const json_spirit::mObject& obj);
			bool decodeData();
			DevIOTime SendTime;
			DevIOTime ReceiveTime;
			std::string nextPage;

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			json_spirit::mArray m_dataArray;
			std::string m_typeDecoder;
			std::string m_deviceId;

	};

} }

#endif
