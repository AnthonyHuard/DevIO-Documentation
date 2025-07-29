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

#ifndef EventTimerModemResponse_h
#define EventTimerModemResponse_h

#include "EventDispatchable.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICModem {

	class EventTimerModemResponse : public EventDispatchable, public DevIOTimerEvent
	{
		public:
			DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH

			EventTimerModemResponse(const DevIOTimerEvent & timerEvent);

			virtual void process();
			void trace() const;
	};

} }

#endif // EventTimerModemResponse_h
