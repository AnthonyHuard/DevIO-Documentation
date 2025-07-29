//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _EventSend_h
#define _EventSend_h

#include "Event.h"
#include "AutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de connection/déconnection
class EventSend : public Event
{
	public:
		EventSend(AutoRequest<DEVIOIEDLLSENDRECEIVE> request);
		virtual void clean();

	protected:
		AutoRequest<DEVIOIEDLLSENDRECEIVE> m_request;
		virtual void process();
};

#endif // _EventSend_h
