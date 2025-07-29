//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _lacbusie_ActionDiscoveryLacbus_h_
#define _lacbusie_ActionDiscoveryLacbus_h_

#include "ActionReadUI_PL.h"
#include "ActionGetControlTable.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitDiscovery.h"
#include "ActionWriteUI_C_blockA.h"

namespace DevIO { namespace LacbusIE
{

	class ActionDiscoveryLacbus : public Action
	{
		public:
			ActionDiscoveryLacbus(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

			Equipment & equipment() const;

			DiscoveryData m_discoveryData;

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			Result discoverObjects();
			bool fail(USHORT usState);
			void createTCBlock();
			void finalize(USHORT usState);

			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

			ActionWriteUI_C_blockA::Ptr m_actionWriteUI_C_blockA;
			ActionGetControlTable::Ptr m_actionGetControlTable;
			ActionReadUI_PL::Ptr m_ActionReadUI_PL;
			ActionReadUI_PL::Ptr m_ActionReadUI_PL_standby;

		private:
			ActionDiscoveryLacbus(const ActionDiscoveryLacbus &);
	};

} }

#endif // _lacbusie_ActionDiscoveryLacbus_h_