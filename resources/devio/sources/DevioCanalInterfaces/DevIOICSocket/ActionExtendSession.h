//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_ActionExtendSession_h_
#define _icsocket_ActionExtendSession_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICSocket
{

	class ActionExtendSession : public Action
	{
		public:
			ActionExtendSession(Socket & socket, DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> extendSessionRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

			DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> m_extendSessionRequest;

	};

} }

#endif // _icsocket_ActionExtendSession_h_
