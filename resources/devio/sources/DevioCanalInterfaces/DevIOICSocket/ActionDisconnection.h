//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_ActionDisconnection_h_
#define _icsocket_ActionDisconnection_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICSocket
{

	class ActionDisconnection : public Action
	{
		public:
			ActionDisconnection(Socket & socket, DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventSocket & event);

			DevIOAutoRequest<DEVIO_SRV_CNX> m_disconnectionRequest;

		private:
			void setDisconnectionStatus();

	};

	class ActionDisconnectionOnTimeout : public Action
	{
		public:
			ActionDisconnectionOnTimeout(Socket & socket);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventSocket & event);
	};

} }

#endif // _icsocket_ActionDisconnection_h_
