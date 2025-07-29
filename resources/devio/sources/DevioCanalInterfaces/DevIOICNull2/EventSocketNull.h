//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_EventSocketNull_h
#define _icnull2_EventSocketNull_h

#include "Event.h"
#include "SocketNullId.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICNull2
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de socket
	class EventSocketNull : public Event
	{
		public:
			enum Kind
			{
				Read,
				ReadWithData,
				Write,
				Accept,
				Connect,
				Close
			};

			EventSocketNull( Kind k, const SocketNullId& id, int e );
			EventSocketNull( Kind k, const SocketNullId& id, const std::string &d );
			virtual void clean();

			Kind kind;
			int error;
			SocketNullId socketId;
			std::string data;
			
		protected:
			virtual void process();
	};

} }

#endif // _icsocket_EventSocket_h
