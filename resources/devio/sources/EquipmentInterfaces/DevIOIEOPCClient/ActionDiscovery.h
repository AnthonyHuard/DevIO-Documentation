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
#ifndef _opcclient_actiondiscovery_h
#define _opcclient_actiondiscovery_h

#include "Action.h"
#include "DevIoKitAutoRequest.h"
#include "DevIOKitTrace.h"
#include "interface.h"
#include "DevIOKitDiscovery.h"
#include "DevIOIdParameters.h"

#define DEFAULT_BLOC_NAME_ADDRESS	"BlocD"

namespace DevIO { namespace IEOpcClient
{
	class Bloc 
	{
		public:
			Bloc() : access(0) {}
			Bloc(const std::string& n) : name(n), access(0) {}
			Bloc(const std::string& n, const std::string& a, USHORT rw) : name(n), address(a), access(rw) 
			{
				block_IU.setAddress( address);
				block_IU[DEVIO_ID_PARAMETER_DESCRIPTION] = name.c_str();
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

			std::vector<DevIO::kit::DiscoveredData> getData() const { return m_data;}

			void setBlocperiodicity()
			{
				ULONG periodicity = 0;
				size_t size = m_data.size();

				for(size_t i=0; i < size; ++i )
				{
					if( m_data[i].sHeaderIO.ulPeriodicity > 0 && periodicity == 0 )
					{
						periodicity = m_data[i].sHeaderIO.ulPeriodicity;
					}
					else if( m_data[i].sHeaderIO.ulPeriodicity > 0 && periodicity > m_data[i].sHeaderIO.ulPeriodicity)
					{
						periodicity = m_data[i].sHeaderIO.ulPeriodicity;
					}
				}
				std::ostringstream oss;
				oss << "-SINGLEWRITE -UR " << periodicity;
				block_IU.setParameters( oss.str() );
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

			bool		discovery();
			bool		parseBranch(std::string &block, SOCmnPointer<SOCltBrowseObject> &pBrowser, bool brancheEquipment);
			void		parseTag(std::string &block, std::string &name, std::string &path, SOCmnPointer<SOCltBrowseObject> &pBrowser);
			void		parseProperty(std::string &block, SOCmnPointer<SOCltBrowseObject> &pBrowser);
			bool		setData( DevIO::kit::DiscoveredData &devioData, std::string name,  std::string address, VARTYPE typeOpc, DWORD accessRights, USHORT &periodicity, std::string &unit, std::string &min, std::string &max);
			void		addDataToBlock(std::string &branchName, std::string &blocName, std::string &blocAddress, DevIO::kit::DiscoveredData devioData);
			bool		checkSizeFieldMnemo(std::string &blockName, std::string &name, std::string &delim);
			bool		checkSizeFieldAddress(std::string &blockAddress, std::string &itemAddress, std::string &delim);
			std::string deletePrefix(std::string &name, const std::string& prefix);
			void		getListTagsName(SOCmnPointer<SOCltBrowseObject> &pBrowser, std::vector<std::string>& vTagsName);
			void		setNameData( std::string &sName );
		private:

			DevIO::kit::DiscoveredEquipment m_discoveredEquipment;
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;
			USHORT m_counter;
			std::map<std::string, Bloc > m_blocData;
			SOCmnPointer<Group> m_groupDiscovery;
			SOCmnPointer<Item> m_itemDiscovery;
			SOCmnPointer<Item> m_propDiscovery;
	};

} }

#endif
