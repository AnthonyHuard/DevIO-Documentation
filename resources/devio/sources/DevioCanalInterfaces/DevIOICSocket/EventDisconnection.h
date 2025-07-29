//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_EventDisconnection_h
#define _icsocket_EventDisconnection_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICSocket
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de déconnection
	class EventDisconnection : public Event
	{
		public:
			EventDisconnection(DevIOAutoRequest<DEVIO_SRV_CNX> disconnectionRequest);
			virtual void clean();
			
		protected:
			virtual void process();
			DevIOAutoRequest<DEVIO_SRV_CNX> m_disconnectionRequest;
	};

} }

#endif // _icsocket_EventDisconnection_h
