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

#ifndef EventInitInterface_h
#define EventInitInterface_h

#include "EventDispatchable.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICModem {

	class EventInitInterface : public EventDispatchable
	{
		public:
			DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH

			EventInitInterface(DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> initInterfaceRequest);

			DEVIO_SRV_INIT_INTERFACE_CHANNEL & request()
				{ return *m_initInterfaceRequest.data(); }

			bool followedByEventIncomingCallDestination() const;

		protected:
			virtual void clean();
			virtual void process();

			DevIOAutoRequest<DEVIO_SRV_INIT_INTERFACE_CHANNEL> m_initInterfaceRequest;
	};

} }

#endif // EventInitInterface_h
