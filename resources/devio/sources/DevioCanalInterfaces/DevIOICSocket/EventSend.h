//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_EventSend_h
#define _icsocket_EventSend_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICSocket
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de connection
	class EventSend : public Event
	{
		public:
			EventSend(DevIOAutoRequest<DEVIO_SRV_SEND> sendRequest);
			virtual void clean();
			
		protected:
			virtual void process();
			DevIOAutoRequest<DEVIO_SRV_SEND> m_sendRequest;
	};

} }

#endif // _icsocket_EventSend_h
