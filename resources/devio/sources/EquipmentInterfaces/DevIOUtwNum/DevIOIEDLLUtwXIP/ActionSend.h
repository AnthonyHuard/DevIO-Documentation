//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ActionSend_h_
#define _ActionSend_h_

#include "Action.h"
#include "AutoRequest.h"

class ActionSend : public Action
{
	public:
		ActionSend(Equipment & equipment, AutoRequest<DEVIOIEDLLSENDRECEIVE> request, HANDLE e = 0, PUSHORT pError = 0);

	protected:
		virtual std::string traceName() const;
		virtual void clean();
		virtual Result start();
		virtual Result processEvent(const EventChannel & event);
		virtual Result processEvent(const EventTimer & event);

		AutoRequest<DEVIOIEDLLSENDRECEIVE> m_request;
		HANDLE m_event;
		PUSHORT m_pError;
};

#endif // _ActionSend_h_
