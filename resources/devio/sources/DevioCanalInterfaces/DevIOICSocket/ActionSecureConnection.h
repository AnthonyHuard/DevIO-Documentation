//-----------------------------------------------------------------------------
//                                                                            |
//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_ActionSecureConnection_h_
#define _icsocket_ActionSecureConnection_h_

#include "Action.h"
#include "ActionConnection.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICSocket
{

	class ActionSecureConnection : public ActionConnection
	{
		public:
			ActionSecureConnection(Socket & socket, DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result processEvent(const EventSocket & event);
			virtual Result processEvent(const EventTimerSocket & event);

			DevIOAutoRequest<DEVIO_SRV_CNX> m_connectionRequest;
			Result startSecureConnexion();
	};

} }

#endif // _icsocket_ActionSecureConnection_h_