//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ActionDisconnect_h_
#define _ActionDisconnect_h_

#include "Action.h"
#include "Event.h"
#include "AutoRequest.h"

class ActionDisconnect : public Action
{
	public:
		ActionDisconnect(Equipment & equipment, AutoRequest<DEVIOIEDLLCNX> request, HANDLE e, PUSHORT pError);

	protected:
		virtual std::string traceName() const;
		virtual void clean();
		virtual Result start();

		AutoRequest<DEVIOIEDLLCNX> m_request;
		HANDLE m_event;
		PUSHORT m_pError;
};

#endif // _ActionDisconnect_h_
