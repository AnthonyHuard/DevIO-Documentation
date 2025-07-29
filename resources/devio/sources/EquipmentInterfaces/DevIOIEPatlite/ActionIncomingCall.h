//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _patlite_ActionIncomingCall_h_
#define _patlite_ActionIncomingCall_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>

#include <boost/shared_array.hpp>

namespace DevIO { namespace PatliteIE
{
	class ActionReadOneData;

	class ActionIncomingCall : public Action
	{
		public:
			ActionIncomingCall(Equipment & equipment);

		protected:

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerEquipment & evt);
			Result subActionReadObjectCompleted(Result subActionResult, ActionReadOneData & subAction);

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

	};

} }

#endif
