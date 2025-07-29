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

#ifndef _ozwx72ie_ActionAuthentification_h_
#define _ozwx72ie_ActionAuthentification_h_

#include "Action.h"
#include "ActionHttp.h"

namespace DevIO { namespace OZWx72IE {

	class ActionAuthentification : public Action
	{
		public:
			ActionAuthentification(Equipment & equipment);
			
		protected:
			virtual std::string traceName() const;
			virtual Result start();

		private:
			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);
	};
}}
#endif