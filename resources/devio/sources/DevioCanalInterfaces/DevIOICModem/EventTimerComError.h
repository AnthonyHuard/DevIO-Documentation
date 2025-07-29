//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef EventTimerComError_h
#define EventTimerComError_h

#include "Event.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICModem {

	class EventTimerComError : public Event, public DevIOTimerEvent
	{
		public:
			EventTimerComError(const DevIOTimerEvent & timerEvent);

			virtual void process();
	};

} }

#endif // EventTimerComError_h
