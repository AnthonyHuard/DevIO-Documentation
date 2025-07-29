//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icsocket_EventTimerSocket_h
#define _icsocket_EventTimerSocket_h

#include "Event.h"
#include "SocketId.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICSocket
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de timer de socket
	class EventTimerSocket : public Event, public DevIOTimerEvent
	{
		public:
			enum Kind
			{
				Activity,
				ActivityWarning,
				Session,
				SessionWarning
			};

			EventTimerSocket( const SocketId& id, const DevIOTimerEvent & timerEvent, Kind k );
			virtual void clean();

			Kind kind;
			SocketId socketId;
			
		protected:
			virtual void process();
	};

} }

#endif // _icsocket_EventSocket_h
