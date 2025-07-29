//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _dnp3_actiondiscovery_h_
#define _dnp3_actiondiscovery_h_

#include "Action.h"
#include "interface.h"
#include "ActionTimer.h"

namespace DevIO { namespace DNP3IE {

	class ActionDiscovery : public Action
	{
		public:
			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

		protected:

			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();

		private:
			Result discoverSubAction(MDNPSIM_DATABASE *database);
			Result storeDataBase(MDNPSIM_DATABASE *database, SessionStruct& sessionStruct);
			Result subActionTimer(Result subActionResult, ActionTimer & subAction);

			// DB table discovering functions.
			void discoverBinaryInputs(MDNPSIM_DATABASE *database);
			void discoverDoubleInputs(MDNPSIM_DATABASE *database);
			void discoverBinaryOutputs(MDNPSIM_DATABASE *database);
			void discoverBinaryCounters(MDNPSIM_DATABASE *database);
			void discoverFrozenCounters(MDNPSIM_DATABASE *database);
			void discoverAnalogInputs(MDNPSIM_DATABASE *database);
			void discoverFrozenAnalogInputs(MDNPSIM_DATABASE *database);
			void discoverAnalogOutputs(MDNPSIM_DATABASE *database);
			void discoverStringData(MDNPSIM_DATABASE *database);
			
			void discoveredData(DevIO::kit::DiscoveredData& discoveredData,
				ULONG pointNumber,
				const std::string& objectGroupPrefix,
				e_DEVIO_Objects type,
				USHORT usIOType,
				const std::string& desc, 
				bool eventClass = false);

			void discoveredBloc(DevIO::kit::DiscoveredBloc& discoveredBloc, const std::string& objectGroupPrefix, USHORT usIOType, ULONG periodicity);
			void discoveredHisto(const std::string& blocAddress, const std::string& dataAddress, const std::string& dataDescription);
			void setState(USHORT usError);

			bool dataBaseQueueSize(MDNPSIM_DATABASE *database);

			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

			DevIO::kit::DiscoveredBloc staticData;
			DevIO::kit::DiscoveredBloc eventData;
			DevIO::kit::DiscoveredHistoricalLink eventDatahlink;
			DevIO::kit::DiscoveredHistorical eventDataHisto;

			int m_nbRetry;
	};
}}
#endif

