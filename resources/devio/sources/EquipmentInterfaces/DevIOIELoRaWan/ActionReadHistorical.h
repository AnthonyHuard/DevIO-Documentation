//-----------------------------------------------------------------------------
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
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _LoRaWANIE_ActionReadHistorical_h_
#define _LoRaWANIE_ActionReadHistorical_h_

#include "Action.h"
#include "ActionHttp.h"

namespace DevIO { namespace LoRaWANIE
{

	class ActionReadHistorical : public Action
	{
		public:
			ActionReadHistorical(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			void setState(USHORT usState);
			bool tokenizeItemAddress(const std::string & address, std::string & blocAddress, std::string & fullAddress);
			bool saveAllData();
			bool decodeData();
			bool ackData();
			Action::Result readHistorical();

		private:
			DevIOAutoRequest<DEVIO_SRV_HISTORICAL> m_historicalRequest;
			std::string m_deviceEui;
			DevIOTime m_lastTimeInCtx;
			json_spirit::mArray m_jsonArray;
			std::vector<Equipment::s_msgInfo> m_msgsack;

	};

} }

#endif