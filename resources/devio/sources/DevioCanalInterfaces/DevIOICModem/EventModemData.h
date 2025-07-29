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

#ifndef EventModemData_h
#define EventModemData_h

#include "EventDispatchable.h"
#include <string>

namespace DevIO { namespace ICModem {

	class EventModemData : public EventDispatchable
	{
		public:
			DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH

			EventModemData(const std::string & aData, unsigned long aComErrors = 0);

			virtual void process();

			const std::string data;
			const unsigned long comErrors;
	};

} }

#endif // EventModemData_h
