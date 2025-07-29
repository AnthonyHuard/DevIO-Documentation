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

#ifndef EventExtendedSession_h
#define EventExtendedSession_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICModem {

	class EventExtendedSession : public Event
	{
		public:
			EventExtendedSession(DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> extendedSessionRequest);

		protected:
			virtual void process();

			DevIOAutoRequest<DEVIO_SRV_EXTEND_CNX> m_extendedSessionRequest;
	};

} }

#endif // EventExtendedSession