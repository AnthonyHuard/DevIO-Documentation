//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_EventResolve_h
#define _icsocket_EventResolve_h

#include "Event.h"
#include "Socket.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICSocket
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de connection
	class EventResolve : public Event
	{
		public:
			EventResolve(Socket& s, const struct sockaddr_in& f);
			virtual void clean();
			
		protected:
			virtual void process();

			struct sockaddr_in from;
			Socket& socket;
	};

} }

#endif // _icsocket_EventResolve_h
