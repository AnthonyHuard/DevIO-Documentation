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

#ifndef EventRestartModemResponseEcho_h
#define EventRestartModemResponseEcho_h

#include "EventDispatchable.h"

namespace DevIO { namespace ICModem {

	class EventRestartModemResponseEcho : public EventDispatchable
	{
		public:
			DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH

			virtual void process();
	};

} }

#endif // EventRestartModemResponseEcho_h
