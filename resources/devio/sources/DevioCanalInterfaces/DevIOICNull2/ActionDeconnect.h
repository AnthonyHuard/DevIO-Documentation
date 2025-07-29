//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_ActionDeconnect_h_
#define _icnull2_ActionDeconnect_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICNull2
{

	class ActionDeconnect : public Action
	{
		public:
			ActionDeconnect(SocketNull & socket, DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerSocketNull & event);

			DevIOAutoRequest<DEVIO_SRV_CNX> m_disconnectionRequest;

	};

	class ActionDeconnectOnTimeout : public Action
	{
		public:
			ActionDeconnectOnTimeout(SocketNull & socket);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

	};

} }

#endif // _icsocket_ActionDisconnection_h_
