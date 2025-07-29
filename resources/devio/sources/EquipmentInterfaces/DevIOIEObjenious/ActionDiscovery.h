//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _objenious_ActionDiscovery_h_
#define _objenious_ActionDiscovery_h_

#include "Action.h"
#include "ActionHttp.h"
#include "ActionTimer.h"

namespace DevIO { namespace ObjeniousIE
{

	class ActionDiscovery : public Action
	{
		public:
			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

			Equipment & equipment() const;

			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;

		protected:

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			bool isFr();

			USHORT DiscoveryObjenious();

			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
	};

} }

#endif
