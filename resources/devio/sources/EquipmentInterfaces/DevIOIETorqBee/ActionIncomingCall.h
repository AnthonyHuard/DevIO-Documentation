//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _hs_technik_ActionIncomingCall_h_
#define _hs_technik_ActionIncomingCall_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>

#include <boost/shared_array.hpp>

namespace DevIO { namespace HSTechnikIE
{
	class ActionIncomingCall : public Action
	{
		public:
			ActionIncomingCall(Equipment& equipment, const std::string& frame);

		protected:
			virtual std::string traceName() const;
			virtual Result start();
			virtual Result processEvent(const EventChannel& evt);
			virtual Result processEvent(const EventTimerEquipment& evt);


		private:
			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;
			std::string m_frame;

	};
}}
#endif
