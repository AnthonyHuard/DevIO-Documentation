//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ICWebd_Event_h
#define _ICWebd_Event_h

#include "DevIoKitNonCopiable.h"
#include "DevIoKitMemory.h"

namespace DevIO { namespace ICWebd
{

	
	class Event : private DevIONonCopiable
	{
		public:
			typedef DevIOSharedPtr<Event> Ptr;

			virtual ~Event() {}
			virtual void clean() {}
			virtual void process() {}

		protected:
			Event() {}
	};

	class EventQuit : public Event
	{
		protected:
			virtual void process();
	};

} }

#endif // _ICWebd_Event_h
