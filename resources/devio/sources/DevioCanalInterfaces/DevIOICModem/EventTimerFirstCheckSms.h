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

#ifndef EventTimerFirstCheckSms_h
#define EventTimerFirstCheckSms_h

#include "Event.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICModem {

	class EventTimerFirstCheckSms : public Event, public DevIOTimerEvent
	{
		public:
			EventTimerFirstCheckSms(const DevIOTimerEvent & timerEvent);

			virtual void process();
	};

} }

#endif // EventTimerFirstCheckSms_h
