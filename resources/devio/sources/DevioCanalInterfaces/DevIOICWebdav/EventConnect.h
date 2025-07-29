//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ICWebd_EventConnection_h
#define _ICWebd_EventConnection_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICWebd
{

	
	class EventConnection : public Event
	{
		public:

			EventConnection(DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest);
			virtual void clean();


	protected:
			virtual void process();
			DevIOAutoRequest<DEVIO_SRV_CNX> m_connectionRequest;
	};

} }

#endif // _ICWebd_EventConnection_h
