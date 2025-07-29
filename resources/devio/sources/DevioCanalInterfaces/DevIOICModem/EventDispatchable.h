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

#ifndef EventDispatchable_h
#define EventDispatchable_h

#include "Event.h"

namespace DevIO { namespace ICModem {

	class ActionResult;

	class EventDispatchable : public Event
	{
		public:
			virtual ActionResult dispatch(Action & action) = 0;

		protected:
			void processModemResponseByChannel(EventDispatchable & event);
			void processByChannel(EventDispatchable & event);
	};

	#define DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH \
		virtual ActionResult dispatch(Action & action);

	#define DEFINE_DEVIO_ICMODEM_EVENT_DISPATCH( EventClass ) \
		ActionResult EventClass::dispatch(Action & action) \
		{ \
			return action.process##EventClass( *this ); \
		}

} }

#endif // EventDispatchable_h
