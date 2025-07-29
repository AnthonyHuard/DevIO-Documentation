//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_ActionSend_h_
#define _icsocket_ActionSend_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICSocket
{

	class ActionSend : public Action
	{
		public:
			ActionSend(Socket & socket, DevIOAutoRequest<DEVIO_SRV_SEND> sendRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventSocket & event);

			DevIOAutoRequest<DEVIO_SRV_SEND> m_sendRequest;

	};

} }

#endif // _icsocket_ActionSend_h_
