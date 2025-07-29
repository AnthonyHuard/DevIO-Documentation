//----------------------------------------------------------------------------|
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |

#ifndef _qowisio_ActionConnect_h_
#define _qowisio_ActionConnect_h_

#include "Action.h"
#include "ActionHttp.h"

namespace DevIO { namespace QowisioIE
{
class ActionConnect : public Action
	{
		public:
			ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);

		protected:

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			Result subActionHttpSetCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetCompleted(Result subActionResult, ActionHttp & subAction);
	};
}}
#endif