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

#ifndef _ozwx72ie_ActionReadEnergyCostAllocater_h_
#define _ozwx72ie_ActionReadEnergyCostAllocater_h_

#include "ActionReadHistorical.h"
#include "ActionHttp.h"

namespace DevIO { namespace OZWx72IE {

	class ActionAuthentification;
	class ActionReadEnergyCostAllocater :public ActionReadHistorical 
	{
		public:
			ActionReadEnergyCostAllocater(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_HISTORICAL> historicalRequest);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			Result subActionEnergyCostAllocater();
			Result subActionReadData(const std::string& data);
			Result readHistorical();

			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction);
	};
}}
#endif