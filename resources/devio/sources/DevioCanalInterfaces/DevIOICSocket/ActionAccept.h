//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_ActionAccept_h_
#define _icsocket_ActionAccept_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"


namespace DevIO { namespace ICSocket
{

	class ActionAccept : public Action
	{
		public:
			ActionAccept(Socket & socket, SOCKET s, struct sockaddr_in& f);
			~ActionAccept();

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventSocket & event);
			virtual Result processEvent(const EventEndResolve & evnt);

			SOCKET sid;
			struct sockaddr_in from;
			static int id;
			int idAction;
	};

} }

#endif // _icsocket_ActionAccept_h_
