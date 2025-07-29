//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_ActionConnection_h_
#define _icnull2_ActionConnection_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICNull2
{

	class ActionConnect : public Action
	{
		public:
			ActionConnect(SocketNull & socket, DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventTimerSocketNull & event);

			DevIOAutoRequest<DEVIO_SRV_CNX> m_connectionRequest;

	};

} }

#endif // _icsocket_ActionConnection_h_
