//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_ActionConnection_h_
#define _icsocket_ActionConnection_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICSocket
{

	class ActionConnection : public Action
	{
		public:
			ActionConnection(Socket & socket, DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest, bool canStartTimers = true);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventSocket & event);

			DevIOAutoRequest<DEVIO_SRV_CNX> m_connectionRequest;

		private:
			bool m_canStartTimers;
	};

} }

#endif // _icsocket_ActionConnection_h_
