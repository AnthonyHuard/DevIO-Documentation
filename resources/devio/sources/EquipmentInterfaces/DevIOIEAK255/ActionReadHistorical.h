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

#ifndef _AK255IE_ActionReadHistorical_h_
#define _AK255IE_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"

namespace DevIO { namespace AK255IE
{

	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			void setState(USHORT usState);
			bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);
			UINT getOffset(const std::string& blocAdr);
			void getInfosDataAddress(IN UINT offset, IN std::string dataAdr, OUT std::string& node, OUT std::string& mod, OUT std::string& point);
			std::string formatXmlRequest(const UINT& offset, const std::string& node, const std::string& mod, const std::string& point, const std::string& cntxDate);
			bool getDateElements(IN const std::string& posixDate, OUT std::string& year, OUT std::string& month, OUT std::string& day, OUT std::string& hour, OUT std::string& minute, OUT std::string& second);
			UINT getNodeType(const UINT& offset);
			bool parseXmlNodeData(xmlNode* pDataNode, OUT std::vector<std::string> &vSamples);
			void recordSamples(const std::vector<std::string> &vSamples);

		private:
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;
			std::string m_deviceId;
			std::string m_blocAddress;
			std::string m_dataAddress;
			UINT m_offset;
			UINT m_indexData;
			UINT m_sampleRate;
			size_t m_countSamples;
			INT m_timeZone;
			UINT m_dayLight;
			time_t m_startTime;
			std::string m_stopTime;
			std::vector<std::string> m_vSamples;
			bool m_bFirstRequest;

	};

} }

#endif
