//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifndef _ozwx72ie_ActionDiscovery_h_
#define _ozwx72ie_ActionDiscovery_h_

#include "Action.h"
#include "ActionHttp.h"

namespace DevIO { namespace OZWx72IE
{
	class ActionAuthentification;
	class ActionDiscovery : public Action
	{
		public:
			struct s_dataItem
			{
				std::string dataId;
				std::string dataAddress;
				std::string dataDpSubKey;
				USHORT dataType;
			};
			typedef std::vector<s_dataItem> dataItems;

			struct s_menuItem
			{
				std::string id;
				std::string name;
				std::string menuTreeName;
			};
			typedef std::vector<s_menuItem> menuItems;

			struct s_bloc
			{
				std::string blocName;
				dataItems datas;
			};
			typedef std::map<std::string, s_bloc> blocs;
			typedef std::map<std::string, s_bloc>::iterator iblocs;
			typedef std::pair<std::string, s_bloc> blocs_pair;

			struct s_trend_data
			{
				std::string index;
				std::string dataName;
				std::string dataBlocName;
				std::string blocName;
				std::string blocAddress;
			};
			typedef std::vector<s_trend_data> trendsData;

			struct s_trend
			{
				DevIO::kit::DiscoveredBloc bloc;
				DevIO::kit::DiscoveredHistorical histo;
				trendsData trendData;
			};
			typedef std::map<USHORT, s_trend> trends;
			typedef std::map<USHORT, s_trend>::iterator itrends;
			typedef std::pair<USHORT, s_trend>trends_pair;

			ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest);

			Equipment & equipment() const;
			DevIO::kit::DiscoveredEquipment discoveredEquipment;

		protected:
			virtual std::string traceName() const;
			virtual void clean();
			virtual Result start();
			DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> m_discoveryRequest;

		private:
			Result subActionDeviceVersion();
			Result subActionDiscovery();
			Result subActionDevicesRoot(json_spirit::mArray& devices);
			Result subActionBloc();
			Result subActionDataPointdesc();
			Result subActionNextDataPointdesc();
			Result subActionTrend();
			Result subActionDownloadFile(const std::string& data);
			
			Result subActionHttpGetDeviceListCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetDeviceRootCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetListCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetDatapointDescCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionHttpGetVersionCompleted(Result subActionResult, ActionHttp & subAction);
			Result subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction);
			Result subActionHttpGetTrendCompleted(Result subActionResult, ActionHttp & subAction);
			
			void discoveryState(USHORT usError);
			void getDataPointItems(json_spirit::mArray datapointItems, const std::string& menuItemId, const std::string& menuItemName);
			void blocInfo();
			void dataInformation(DevIO::kit::DiscoveredBloc& bloc, const std::string& dataAddress, const std::string& dataName);
			bool ozwToDevioType(e_DEVIO_Objects& devioType, const std::string& ozwType, std::string& dataParameters, USHORT& usLengthMax);
			bool numericType2DevIOType(e_DEVIO_Objects& devioType, std::string& numericValue);
			void cleanStartSpace(std::string& str);
			void cleanEndSpace(std::string& str);

			DevIO::kit::DiscoveredBloc m_bloc;			
			DevIO::kit::DiscoveredBloc m_info;
			
			USHORT m_deviceCount;
			USHORT m_menuItemsCount;
			USHORT m_dataItemsCount;
			USHORT m_trendNr;
			std::string m_deviceRootId;
			std::string m_blocName;
		
			dataItems m_dataItems;
			menuItems m_menuItems;
			blocs m_blocs;
			trends m_trends;
	};
} }

#endif
