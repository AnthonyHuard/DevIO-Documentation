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

#ifndef _lacbusie_ActionDiscoverySofbus_h_
#define _lacbusie_ActionDiscoverySofbus_h_

#include "ActionReadUI_P.h"
#include "ActionGetControlTable.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitDiscovery.h"

namespace DevIO { namespace LacbusIE
{

	class ActionDiscoverySofbus;

	class ActionReadUI_PS : public ActionReadUI_P {
		public:
			enum {
				UI_CONFIG_ADDRESS = 15000
			};

			typedef DevIOSharedPtr<ActionReadUI_PS> Ptr;

			ActionReadUI_PS(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest, ActionDiscoverySofbus &ActionDiscoverySofbus);
			void restart();

		protected:
			void decodeUI( UIParser::Header &header, UIParser::BlockList &blocks );
			void addInputData( DevIO::kit::DiscoveredBloc &devioBlocI, DevIO::kit::DiscoveredBloc &devioBlocH, DevIO::kit::DiscoveredHistorical &histo, const std::string &descrip, const std::string &pfx, Equipment::VariableKind vk, USHORT num, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d );
			void addOutputData( DevIO::kit::DiscoveredBloc &devioBloc, const std::string &descrip, const std::string &pfx, USHORT num, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d );

			ActionDiscoverySofbus &m_actionDiscoverySofbus;
	};

	class ActionDiscoverySofbus : public Action
	{
		public:
			ActionDiscoverySofbus(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

			Equipment & equipment() const;

			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;
			DevIO::kit::DiscoveredBloc m_blockI;
			DevIO::kit::DiscoveredBloc m_blockH;
			DevIO::kit::DiscoveredBloc m_blockB;
			DevIO::kit::DiscoveredBloc m_blockC;
			DevIO::kit::DiscoveredBloc m_blockR;
			DevIO::kit::DiscoveredBloc m_blockTC;
			DevIO::kit::DiscoveredHistorical m_histo;

			bool m_hasBlockI;
			bool m_hasBlockH;
			bool m_hasBlockB;
			bool m_hasBlockC;
			bool m_hasBlockR;
			bool m_hasHisto;

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			virtual Result processEvent(const EventEndSubAction & event);

			Result discoverObjects();
			bool fail(USHORT usState);
			void createTCBlock();

			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

			ActionGetControlTable::Ptr m_actionGetControlTable;
			ActionReadUI_PS::Ptr m_actionReadUI_PS;
			ActionReadUI_PS::Ptr m_actionReadUI_PS_standby;

		private:
			ActionDiscoverySofbus(const ActionDiscoverySofbus &);
	};

} }

#endif // _lacbusie_ActionDiscoverySofbus_h_
