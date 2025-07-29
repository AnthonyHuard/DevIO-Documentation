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

#ifndef _AK255IE_ActionReadIRSO_h_
#define _AK255IE_ActionReadIRSO_h_

#include "ActionReadData.h"
#include "ActionHttp.h"

namespace DevIO {

	namespace AK255IE {

		class ActionReadIRSO : public ActionReadData // Action Read IRSO ( Input, Relays, Sensor, Output)
		{
		public:
			ActionReadIRSO(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, const UINT offset);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction);
			bool parseXmlNodeIRSO(xmlNode* InputNode);

		private:
			void getInfos();
			std::string formatXmlRequest();

			std::vector<std::string> m_vNode;
			std::vector<std::string> m_vMod;
			std::vector<std::string> m_vPoint;


		};
	}
}
#endif

