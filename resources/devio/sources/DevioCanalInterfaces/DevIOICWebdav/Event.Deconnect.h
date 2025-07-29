//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ICWebd_EventDeconnect_h
#define _ICWebd_EventDeconnect_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICWebd
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de déconnection
	class EventDeconnect : public Event
	{
		public:
			EventDeconnect(DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest);
			virtual void clean();
			
		protected:
			virtual void process();
			DevIOAutoRequest<DEVIO_SRV_CNX> m_disconnectionRequest;
	};

} }

#endif // _icsocket_EventDisconnection_h
