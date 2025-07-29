//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _opcuaclient_ActionReadHistorical_h_
#define _opcuaclient_ActionReadHistorical_h_

#include "Action.h"
#include "ActionDiscovery.h"

using namespace System;
using namespace Opc::Ua;
using namespace Opc::Ua::Client;

namespace DevIO { namespace OPCUAClientIE {

	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();


		private:
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			HANDLE m_historicalHandle;
			void setState(USHORT usState);

			void setRecord(const std::string& dataAddress, Collections::Generic::List<DataValue^> ^ historyList);
			bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);
			void historyRead(const std::string& dataAddress, String ^nodeName, DateTime ^startTime, DateTime ^endTime, UINT ^maxReturned);

			DateTime ^ time_tToDateTime(std::time_t date);
			_DEVIO_TIME DateTimeToTime_t(DateTime ^date);
	};
}}
#endif
