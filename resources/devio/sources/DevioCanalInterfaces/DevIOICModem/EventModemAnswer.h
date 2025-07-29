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

#ifndef EventModemAnswer_h
#define EventModemAnswer_h

#include "Event.h"
#include "DevIoKitTime.h"

namespace DevIO { namespace ICModem {

	class EventModemAnswer : public Event
	{
		public:
			virtual void process();
	};

} }

#endif // EventModemAnswer_h
