//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _EventDisconnect_h
#define _EventDisconnect_h

#include "Event.h"
#include "AutoRequest.h"

//-----------------------------------------------------------------------------
/// @brief Représente un évenement de connection/déconnection
class EventDisconnect : public Event
{
	public:
		EventDisconnect(AutoRequest<DEVIOIEDLLCNX> request, HANDLE e, PUSHORT pError);
		virtual void clean();

	protected:
		AutoRequest<DEVIOIEDLLCNX> m_request;
		HANDLE m_event;
		PUSHORT m_pError;
		virtual void process();
};

#endif // _EventDisconnect_h
