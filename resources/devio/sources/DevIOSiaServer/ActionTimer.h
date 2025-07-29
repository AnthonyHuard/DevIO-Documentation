//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2022					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _mopcs_ActionTimer_h_
#define _mopcs_ActionTimer_h_

#include "Action.h"
#include "EventTimer.h"

namespace DevIO { namespace SiaServer {

	class SiaServer;
	class ActionTimer :public Action
	{
		public:
			ActionTimer(ULONG wait);
			virtual Result processEvent(const EventTimer & event);

		protected:
			virtual void clean();
			virtual Result start();

			ULONG m_wait;
	};
}}
#endif