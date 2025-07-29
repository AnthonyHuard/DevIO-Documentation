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

#ifndef EventSend_h
#define EventSend_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICModem {

	class EventSend : public Event
	{
		public:
			EventSend(DevIOAutoRequest<DEVIO_SRV_SEND> sendRequest);

		protected:
			virtual void clean();
			virtual void process();

			DevIOAutoRequest<DEVIO_SRV_SEND> m_sendRequest;
	};

} }

#endif // EventSend_h
