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

#ifndef EventModemCheckSms_h
#define EventModemCheckSms_h

#include "Event.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICModem {

	class EventModemCheckSms : public Event
	{
		public:
			EventModemCheckSms();
			EventModemCheckSms(const DevIOTimerEvent & timerEvent);

			virtual void process();

		private:
			bool m_delayed;
			DevIOTimerEvent m_timerEvent;
	};

} }

#endif // EventModemCheckSms_h
