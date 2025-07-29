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

#ifndef _ObjeniousIE_ActionReadHistorical_h_
#define _ObjeniousIE_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"

namespace DevIO { namespace ObjeniousIE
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
			void setState(USHORT usState);

		private:
			bool AddData(const json_spirit::mObject& obj);
			std::string getStartExclusive(const json_spirit::mObject& obj);
			bool decodeData();
			std::string getUrl();
			std::string getUTC(time_t ulTime);

			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			json_spirit::mArray m_dataArray;
			std::string m_startDate;

	};

} }

#endif
