//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ICWebd_EventTimerWebDrv_h
#define _ICWebd_EventTimerWebDrv_h

#include "Event.h"
#include "WebDrvId.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICWebd
{

	class EventTimerWebDrv : public Event, public DevIOTimerEvent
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

			EventTimerWebDrv( const WebdavdrvId& id, const DevIOTimerEvent & timerEvent, Kind k );
			virtual void clean();

			Kind kind;
			WebdavdrvId webdrvId;
			
		protected:
			virtual void process();
	};

} }

#endif // _ICWebd_EventTimerWebDrv_h
