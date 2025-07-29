
//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _opcclient_eventdiscovery_h
#define _opcclient_eventdiscovery_h

#include "DevIOKitTrace.h"
#include "interface.h"
#include "DevIOKitDiscovery.h"

namespace DevIO { namespace IEOpcClient {

	class EventDiscovery : public Event
	{
		public:

			EventDiscovery(DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);
			
		protected :

			virtual void process();
		private:
			
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

			
	};


}}

#endif