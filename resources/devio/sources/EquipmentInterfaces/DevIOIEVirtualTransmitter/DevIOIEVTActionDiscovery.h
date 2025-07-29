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
#ifndef DevIOIEVTActionDiscovery_h
#define DevIOIEVTActionDiscovery_h

#include "DevIOIEVTInterface.h"
#include "DevIOIEVTAction.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitDiscovery.h"
#include <time.h>
#include <sstream>

namespace DevIO { namespace IEVT
{
	class DevIOIEVTActionDiscovery : public DevIOIEVTAction
	{
		public:
			DevIOIEVTActionDiscovery(DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

		protected:
		
			virtual BOOL active();
			virtual VOID start( DevIOIEVTEquipment & equipment );
			virtual VOID processEvent( DevIOIEVTEquipment & equipment );

			void addDataToBlockH( DevIO::kit::DiscoveredBloc &devioBloc, std::string mnemo,  std::string address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d );

			DevIO::kit::DiscoveredHistoricalLink hLink(std::string blocAdr, std::string shortName, std::string dataAdr);
			void discovery(DevIOIEVTEquipment & equipment);

			e_DEVIO_Objects m_type;
			std::string m_descreption;
			BOOL m_active;

			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
	};

} }

#endif
