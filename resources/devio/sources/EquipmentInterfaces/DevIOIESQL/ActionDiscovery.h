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
#ifndef _sql_actiondiscovery_h
#define _sql_actiondiscovery_h

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "interface.h"
#include "DevIOKitDiscovery.h"

#define DEFAULT_BLOC_NAME_ADDRESS	"Bloc"

namespace DevIO { namespace IESQL
{
	class Bloc 
	{
		public:
			Bloc() : access(0) {}
			Bloc(const std::string& n) : name(n), access(0) {}
			Bloc(const std::string& n, const std::string& a, USHORT rw) : name(n), address(a), access(rw) 
			{
				block_IU.setAddress( address);
				strncpy((PSZ)block_IU.sHeader.aucName, name.c_str(),sizeof(block_IU.sHeader.aucName));
				block_IU.setParameters( "" );
				block_IU.sHeaderIO.ulPeriodicity = 1000;
				block_IU.sHeaderIO.usIOType = access;
			}

			void addData(const DevIO::kit::DiscoveredData& d)
			{
				m_data.push_back(d);
			}

			void addDataToBlock( DevIO::kit::DiscoveredData &d )
			{
				block_IU.add( d );
			}

			DevIO::kit::DiscoveredBloc get() const { return block_IU;}
			
			bool operator<(const Bloc& rhs) const { return name < rhs.name; }

			std::string name;
			std::string address;
			USHORT access;	

		private:
			std::vector<DevIO::kit::DiscoveredData> m_data;
			DevIO::kit::DiscoveredBloc block_IU;

	};

	class ActionDiscovery : public Action
	{
		public:	
			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			bool	discovery();
			bool	historical_site();
			bool	historical_api();
			bool	historical_voie();
			bool	AddBlocDonnees_Histo();
			bool	donneesKerwin();
			bool	donneesTopkapi();
			bool	connectDataBaseConf();
			void	setData( DevIO::kit::DiscoveredData &devioData, std::string &id, ColumnInfos &columnInfos,BOOL OneLine);
			void	addDataToBlockH( DevIO::kit::DiscoveredBloc &devioBloc, std::string mnemo,  std::string address, e_DEVIO_Objects type, USHORT ioType, DevIO::kit::DiscoveredData &d );
			void	replaceAll(std::string& str, const std::string& from, const std::string& to) ;
		
			DevIO::kit::DiscoveredHistoricalLink hLink(std::string blocAdr, std::string shortName, std::string dataAdr);

		private:
			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
			stringVector m_vId;
			stringMap m_listeVoie;
			stringMap m_listeSite;
			stringMap m_listeApi;
			stringMap m_allColumnName;
			Bloc m_blocData;
			std::vector<DevIO::kit::DiscoveredBloc> m_blocDesc; 
			std::vector<DevIO::kit::DiscoveredHistorical> m_histoDesc; 
			DataBasePtr m_dataBase;
			TablePtr m_table;
	};

} }

#endif
