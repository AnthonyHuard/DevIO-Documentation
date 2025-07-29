//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_EventTimerSocketNull_h
#define _icnull2_EventTimerSocketNull_h

#include "Event.h"
#include "SocketNullId.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICNull2
{

	//-----------------------------------------------------------------------------
	/// @brief Représente un évenement de timer de socket
	class EventTimerSocketNull : public Event, public DevIOTimerEvent
	{
		public:
			enum Kind
			{
				Activity,
				ActivityWarning,
				Session,
				SessionWarning,
				ToResponse
			};

			EventTimerSocketNull( const SocketNullId& id, const DevIOTimerEvent & timerEvent, Kind k );
			virtual void clean();

			Kind kind;
			SocketNullId socketId;
			
		protected:
			virtual void process();
	};

} }

#endif // _icsocket_EventSocket_h
