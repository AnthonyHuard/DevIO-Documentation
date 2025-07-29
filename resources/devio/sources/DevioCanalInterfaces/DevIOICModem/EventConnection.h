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

#ifndef EventConnection_h
#define EventConnection_h

#include "Event.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICModem {

	class EventConnection : public Event
	{
		public:
			EventConnection(DevIOAutoRequest<DEVIO_SRV_CNX> connectionRequest);

		protected:
			virtual void clean();
			virtual void process();

			DevIOAutoRequest<DEVIO_SRV_CNX> m_connectionRequest;
	};

} }

#endif // EventConnection_h
