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

#ifndef _lacbusie_ActionReadUI_P_h_
#define _lacbusie_ActionReadUI_P_h_

#include "ActionReadUI.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitDiscovery.h"

namespace DevIO { namespace LacbusIE
{

	class ActionReadUI_P : public ActionReadUI {
		public:
			typedef DevIOSharedPtr<ActionReadUI_P> Ptr;

			ActionReadUI_P(Equipment & equipment, const char *allowedBlocks, USHORT address, USHORT len);

			static void addDataToBlock( DevIO::kit::DiscoveredBloc &devioBloc, const ULONG infoflags, const std::string &descrip, const std::string &address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d );
			static std::string makeName( std::string descrip, const std::string &address, bool histo = false, bool alarm = false );
	};


} }

#endif // _lacbusie_ActionReadUI_P_h_
