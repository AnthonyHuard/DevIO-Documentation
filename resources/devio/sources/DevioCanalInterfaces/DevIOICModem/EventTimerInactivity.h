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

#ifndef EventTimerInactivity_h
#define EventTimerInactivity_h

#include "Event.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICModem {

	class EventTimerInactivity : public Event, public DevIOTimerEvent
	{
		public:
			EventTimerInactivity(const DevIOTimerEvent & timerEvent);
			EventTimerInactivity(const DevIOTimerEvent & timerEvent,bool bWarningEvent);
			virtual void process();
		private:
			bool m_bWarningEvent;
	};

} }

#endif // EventTimerInactivity_h
