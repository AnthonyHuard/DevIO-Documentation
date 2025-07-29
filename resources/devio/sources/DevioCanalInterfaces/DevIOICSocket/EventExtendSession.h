//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_EventExtendSession_h
#define _icsocket_EventExtendSession_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICSocket
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de connection
	class EventExtendSession : public Event
	{
		public:
			EventExtendSession(DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> extendSessionRequest);
			virtual void clean();
			
		protected:
			virtual void process();
			DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> m_extendSessionRequest;
	};

} }

#endif // _icsocket_EventExtendSession_h
