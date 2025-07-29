
//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2015					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _sql_eventdiscovery_h
#define _sql_eventdiscovery_h

#include "DevIOKitTrace.h"
#include "interface.h"
#include "DevIOKitDiscovery.h"

namespace DevIO { namespace IESQL {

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