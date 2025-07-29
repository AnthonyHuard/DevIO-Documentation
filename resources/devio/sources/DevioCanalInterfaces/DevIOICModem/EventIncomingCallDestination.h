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

#ifndef EventIncomingCallDestination_h
#define EventIncomingCallDestination_h

#include "EventDispatchable.h"
#include "DevIoKitAutoRequest.h"

namespace DevIO { namespace ICModem {

	class EventIncomingCallDestination : public EventDispatchable
	{
		public:
			DECLARE_DEVIO_ICMODEM_EVENT_DISPATCH

			EventIncomingCallDestination(DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> incomingCallDestinationRequest);

			DEVIO_SRV_INCOMING_CALL_DESTINATION & request()
				{ return *m_incomingCallDestinationRequest.data(); }

		protected:
			virtual void process();

			DevIOAutoRequest<DEVIO_SRV_INCOMING_CALL_DESTINATION> m_incomingCallDestinationRequest;
	};

} }

#endif // EventIncomingCallDestination_h
