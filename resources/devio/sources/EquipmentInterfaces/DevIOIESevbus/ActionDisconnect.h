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

#ifndef _SevbusIE_ActionDisconnect_h_
#define _SevbusIE_ActionDisconnect_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "ActionSendUI_F.h"

namespace DevIO { namespace SevbusIE
{

	class ActionDisconnect : public Action
	{
		public:
			ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest);
			ActionDisconnect(Equipment & equipment);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);
			void disconnectModbus();

			DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> m_connectRequest;

			ActionSendUI_F::Ptr m_actionSendUI_F;
	};

} }

#endif // _SevbusIE_ActionDisconnect_h_
