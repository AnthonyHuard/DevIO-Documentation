//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_EventConnection_h
#define _icsocket_EventConnection_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICSocket
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de connection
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

#endif // _icsocket_EventConnection_h
