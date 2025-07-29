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

#ifndef _texie_ActionDisconnect_h_
#define _texie_ActionDisconnect_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace TexIE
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

			//ActionAckAlarm::Ptr m_actionAckAlarm;
			//ActionUpdateTime::Ptr m_actionUpdateTime;
	};

} }

#endif // _texie_ActionDisconnect_h_
