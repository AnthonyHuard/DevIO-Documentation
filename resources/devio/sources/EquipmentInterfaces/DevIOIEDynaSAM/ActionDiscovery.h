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

#ifndef _dynasam_ActionDiscovery_h_
#define _dynasam_ActionDiscovery_h_

#include "Action.h"

#include <DevIoKitAutoRequest.h>
#include <DevIOKitDiscovery.h>

#include "ActionData.h"

namespace DevIO { namespace DynaSAMIE
{

	class ActionDiscovery : public Action
	{
		#define MAX_SIZE_LINE_FILE_IMPORT 2048
		public:
			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

			Equipment & equipment() const;

			DevIO::kit::DiscoveredEquipment discoveredEquipment;

		protected:
			void AckRequestWithError(USHORT usError);
			void AckRequestWithFailed();
			void createBlocCurrentValues();
			void createBlocTorquing(DevIO::kit::DiscoveredBloc& b, const std::string& n, const std::string& a, const std::string& p, const std::string& pfx);
			void createBlocStatus();
			void createBlocCommands();
			void createBlocSettings();
			void createBlocInfos();
			void createBlocBitArray(DevIO::kit::DiscoveredBloc& b, size_t noDesc, const ActionData::RecordDesc& recordDesc, const std::string& p);

			void addDataToBloc( DevIO::kit::DiscoveredBloc &devioBloc, DevIO::kit::DiscoveredData &d, size_t noDesc, int param = -1, const std::string& compl = std::string() );
			void addIndexedDataToBloc( DevIO::kit::DiscoveredBloc &devioBloc, DevIO::kit::DiscoveredData &d, size_t index, int bit, const std::string& descript, USHORT ty );
			void addDataToEquipment( DevIO::kit::DiscoveredEquipment &devioEquipment, DevIO::kit::DiscoveredData &d, size_t noDesc, int param = -1, const std::string& compl = std::string() );

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

		private:
			DevIO::kit::DiscoveredBloc m_blocCurrentValues;
			DevIO::kit::DiscoveredBloc m_blocLastTorquing;
			DevIO::kit::DiscoveredBloc m_blocOldestTorquing;
			DevIO::kit::DiscoveredBloc m_blocUnackTorquing;
			DevIO::kit::DiscoveredBloc m_blocStatus;
			DevIO::kit::DiscoveredBloc m_blocCommands;
			DevIO::kit::DiscoveredBloc m_blocSettings;
			DevIO::kit::DiscoveredBloc m_blocInfos;
			DevIO::kit::DiscoveredBloc m_blocCheckUp;
	};

} }

#endif
