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

#ifndef _ozwx72ie_ActionReadHistorical_h_
#define _ozwx72ie_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"

namespace DevIO { namespace OZWx72IE
{
	class ActionReadTrend;
	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			void setState(USHORT usState);
			bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);

		private:
			Result subActionReadTrend(Result subActionResult, ActionReadTrend & subAction);

			DevIOTime m_lastRecord;
			boost::shared_array<BYTE> m_arrayMemory;
	};
}}
#endif
