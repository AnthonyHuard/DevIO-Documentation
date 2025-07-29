//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _AK255IE_ActionReadMeter_h_
#define _AK255IE_ActionReadMeter_h_

#include "ActionReadData.h"
#include "ActionHttp.h"

namespace DevIO {

	namespace AK255IE {

		struct MeterInfos
		{
			UINT m_id;
			UINT m_khw;
			UINT m_kw;
			UINT m_pk;
			UINT m_accKwhHour;
			UINT m_accKwhLastHour;
			UINT m_accKwhDay;
			time_t m_pkTime;
			time_t m_kwhResetTime;
		};

		class ActionReadMeter : public ActionReadData
		{
		public:
			ActionReadMeter(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const UINT offset, UINT id);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			bool parseXmlNodeNode(xmlNode* InputNode);

		private:
			std::string formatXmlRequest();
			UINT m_id;
			MeterInfos m_meterInfos;

		};
	}
}
#endif

