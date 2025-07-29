//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_EventEndResolve_h
#define _icsocket_EventEndResolve_h

#include "Event.h"
#include "Socket.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICSocket
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de connection
	class EventEndResolve : public Event
	{
		public:
			EventEndResolve(Socket& s, const std::string& h, sockaddr_in f);
			virtual void clean();

			std::string hostname;
			struct sockaddr_in from;

		protected:
			virtual void process();

			Socket& socket;
	};

} }

#endif // _icsocket_EventEndResolve_h
