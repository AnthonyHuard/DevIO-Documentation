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

#ifndef _AK255IE_ActionReadData_h_
#define _AK255IE_ActionReadData_h_

#include "ActionReadWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace AK255IE
{
	class ActionReadIRSO;
	class ActionReadNode;
	class ActionReadNodeParam;
	class ActionReadMeter;
	class ActionReadLighting;
	class ActionReadStatistics;
	struct MeterInfos;

	class ActionReadData : public ActionReadWriteData
	{
		public:
			ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const UINT offset = UNKNOWN_NODE_OFFSET);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

			virtual Result subActionReadIRSOCompleted(Result subActionResult, ActionReadIRSO & subAction);
			virtual Result subActionReadNodeCompleted(Result subActionResult, ActionReadNode & subAction);
			virtual Result subActionReadNodeParamCompleted(Result subActionResult, ActionReadNodeParam & subAction);
			virtual Result subActionReadMeterCompleted(Result subActionResult, ActionReadMeter & subAction);
			virtual Result subActionReadLightingCompleted(Result subActionResult, ActionReadLighting & subAction);
			virtual Result subActionReadStatisticsCompleted(Result subActionResult, ActionReadStatistics & subAction);

			Result checkHttpRespnse(Result subActionResult, ActionHttp & subAction);
			void sendData( const std::map<std::string, std::string>& mapDataVal);
			void sendMeterData(const MeterInfos& meterInfos);
			bool StringValueToDevioValue(IN const std::string&value, IN USHORT& typeDevio, OUT _DEVIO_VALUE& devioValue);

			UINT m_offset;
			std::map<std::string, std::string> m_mapDataVal;
	};

} }

#endif
