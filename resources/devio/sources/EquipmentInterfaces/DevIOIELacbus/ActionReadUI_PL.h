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

#ifndef _lacbusie_ActionReadUI_PL_h_
#define _lacbusie_ActionReadUI_PL_h_

#include "ActionReadUI_P.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitDiscovery.h"

namespace DevIO { namespace LacbusIE
{

	struct DiscoveryData {
		DevIO::kit::DiscoveredEquipment discoveredEquipment;
		DevIO::kit::DiscoveredBloc blockI;
		DevIO::kit::DiscoveredBloc blockH;
		DevIO::kit::DiscoveredBloc blockTC;
		DevIO::kit::DiscoveredBloc blockInfoPL;
		DevIO::kit::DiscoveredHistorical histo;
		bool hasBlockI;
		bool hasBlockH;
		bool hasHisto;
		std::map<USHORT, std::string> weeklyPeriodNames;
		std::map<USHORT, std::string> universalPeriodNames;
	};

	class ActionReadUI_PL : public ActionReadUI_P {
		public:
			typedef DevIOSharedPtr<ActionReadUI_PL> Ptr;

			ActionReadUI_PL(Equipment & equipment, DiscoveryData &discoveryData);
			void restart();

		protected:
			void decodeUI( UIParser::Header &header, UIParser::BlockList &blocks );
			void addData( const std::string &descrip, Equipment::VariableKind vk, USHORT num, DevIO::kit::DiscoveredData &d, bool archive, bool allowedWriting );

			DiscoveryData &m_DiscoveryData;
	};

} }

#endif // _lacbusie_ActionReadUI_PL_h_
