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

#ifndef _nexcapie_ActionReadHistorical_h_
#define _nexcapie_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"
#include "Interface.h"

namespace DevIO { namespace nexcapIE
{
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
			void setState(USHORT usState);
			void parseProductRef(json_spirit::mObject& search_result, json_spirit::mObject data_object);
			void parseProperties(json_spirit::mObject& search_result, json_spirit::mObject data_object);
			std::string jsonText(const json_spirit::mObject& value);

			Result materialsSearch();
			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			Result readRecords(json_spirit::mArray dataArray, USHORT total);

			std::string m_historicalContext;	
			USHORT m_currentData;
			USHORT m_currentSearchCount;
			HANDLE m_historicalHandle;
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
	};
} }

#endif