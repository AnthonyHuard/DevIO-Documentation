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
#ifndef _texie_ActionDiscovery_h_
#define _texie_ActionDiscovery_h_

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "interface.h"
#include "DevIOKitDiscovery.h"


#include <time.h>
#include <sstream>
#include <list>


namespace DevIO { namespace TexIE
{
	class ActionDiscovery : public Action
	{
		public:
			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			void InsertStationDatas();
			void InsertCommunicationDatas();
			void InsertPressureControlDatas();
			void InsertPressureData(int address);
			void InsertDigitalInputDatas();
			void InsertDigitalControlDatas(int address);
			void InsertCountingDatas();
			void InsertJournalDatas();
			


			DevIO::kit::DiscoveredHistoricalLink hLink(std::string blocAdr, std::string shortName, std::string dataAdr);
			void discovery();

			std::list<DevIO::kit::DiscoveredData> m_stationDatas;
			std::list<DevIO::kit::DiscoveredData> m_communicationDatas;
			std::list<DevIO::kit::DiscoveredData> m_pressureControlDatas;
			std::list<DevIO::kit::DiscoveredData> m_upstreamPressureDatas;
			std::list<DevIO::kit::DiscoveredData> m_downstreamPressureDatas;
			std::list<DevIO::kit::DiscoveredData> m_digitalInputDatas;
			std::list<DevIO::kit::DiscoveredData> m_digitalInput1ControlDatas;
			std::list<DevIO::kit::DiscoveredData> m_digitalInput2ControlDatas;
			std::list<DevIO::kit::DiscoveredData> m_digitalInput3ControlDatas;
			std::list<DevIO::kit::DiscoveredData> m_digitalInput4ControlDatas;
			std::list<DevIO::kit::DiscoveredData> m_digitalInput5ControlDatas;
			std::list<DevIO::kit::DiscoveredData> m_digitalInput6ControlDatas;
			std::list<DevIO::kit::DiscoveredData> m_digitalInput7ControlDatas;
			std::list<DevIO::kit::DiscoveredData> m_digitalInput8ControlDatas;
			std::list<DevIO::kit::DiscoveredData> m_countingDatas;
		
			std::list<DevIO::kit::DiscoveredData> m_BlochistoriquePressures;
			std::list<DevIO::kit::DiscoveredHistoricalLink> m_LinkhistoriquePressures;
			std::list<DevIO::kit::DiscoveredData> m_BlochistoriqueStaticPressures;
			std::list<DevIO::kit::DiscoveredHistoricalLink> m_LinkhistoriqueStaticPressures;
			std::list<DevIO::kit::DiscoveredData> m_BlochistoriqueTOR;
			std::list<DevIO::kit::DiscoveredHistoricalLink> m_LinkhistoriqueTOR;
			std::list<DevIO::kit::DiscoveredData> m_BlochistoriqueVolume;
			std::list<DevIO::kit::DiscoveredHistoricalLink> m_LinkhistoriqueVolume;

			std::list<DevIO::kit::DiscoveredData> m_BlocJournal;
			std::list<DevIO::kit::DiscoveredHistoricalLink> m_LinkJournal;
			


			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
	};

} }

#endif
