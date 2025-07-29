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

#ifndef EventComError_h
#define EventComError_h

#include "EventDispatchable.h"
#include "ServError.h"

namespace DevIO { namespace ICModem {

	class ComError : public ServNT::ErrorMessage<ComError> {};

	class EventComError : public EventDispatchable
	{
		public:
			DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH

			EventComError(const ComError & aComError);

			const ComError comError;
	};

} }

#endif // EventComError_h
