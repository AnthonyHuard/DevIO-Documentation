//-----------------------------------------------------------------------------
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _icnull2_EventReadFileSms_h
#define _icnull2_EventReadFileSms_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICNull2
{
	class EventReadFileSms : public Event
	{
		public:
			EventReadFileSms();
			
		protected:
			virtual void process();
	};

} }

#endif
