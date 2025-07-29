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

#ifndef EventTimerGeneralPurpose_h
#define EventTimerGeneralPurpose_h

#include "EventDispatchable.h"
#include "DevIoKitTime.h"
#include <string>

namespace DevIO { namespace ICModem {

	class EventTimerGeneralPurpose : public EventDispatchable, public DevIOTimerEvent
	{
		public:
			DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH

			EventTimerGeneralPurpose(const DevIOTimerEvent & timerEvent, const std::string & aName);

			virtual void process();
			void trace() const;

			const std::string name;
	};

} }

#endif // EventTimerGeneralPurpose_h
