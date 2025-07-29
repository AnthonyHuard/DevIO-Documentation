//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_EventDeconnect_h
#define _icnull2_EventDeconnect_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICNull2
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

	class EventDisconnectAll : public Event
	{
		public:
			EventDisconnectAll();
			virtual void clean();
			
		protected:
			virtual void process();
	};

} }

#endif // _icsocket_EventDisconnection_h
