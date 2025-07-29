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
#ifndef _IESMS_ActionDiscovery_h
#define _IESMS_ActionDiscovery_h

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "interface.h"
#include "DevIOKitDiscovery.h"
#include "pduIterator.h"
#include <time.h>
#include <sstream>

namespace DevIO { namespace IESMS
{
	class ActionDiscovery : public Action
	{
		public:
			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			void addDataToBlockM( DevIO::kit::DiscoveredBloc &devioBloc,  std::string mnemo, std::string address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d );
			void addDataToBlockH( DevIO::kit::DiscoveredBloc &devioBloc, std::string mnemo,  std::string address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d );

			DevIO::kit::DiscoveredHistoricalLink hLink(std::string blocAdr, std::string shortName, std::string dataAdr);
			void discovery();


			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;

			e_DEVIO_Objects m_type;
			std::string m_descreption;
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
	};

} }

#endif
