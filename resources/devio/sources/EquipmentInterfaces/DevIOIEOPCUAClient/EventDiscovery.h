//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifndef _opcuaclient_eventdiscovery_h
#define _opcuaclient_eventdiscovery_h

#include "interface.h"

namespace DevIO { namespace OPCUAClientIE {

	class EventDiscovery : public Event
	{
		public:

			EventDiscovery(DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

		protected:

			virtual void process();
		private:

			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

	};


}}
#endif
