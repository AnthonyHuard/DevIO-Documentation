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

#ifndef _ozwx72ie_ActionReadEnergyIndicator_h_
#define _ozwx72ie_ActionReadEnergyIndicator_h_

#include "ActionReadData.h"
#include "ActionHttp.h"

namespace DevIO { namespace OZWx72IE {

	class ActionAuthentification;
	class ActionReadEnergyIndicator :public ActionReadData 
	{
		public:
			ActionReadEnergyIndicator(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest, USHORT currentData);

		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			Result indicationMessage(json_spirit::mArray indications);
			Result subActionStatus();

			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetEnergyIndicatorStatusCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction);

			USHORT m_currentData;
	};
}}
#endif