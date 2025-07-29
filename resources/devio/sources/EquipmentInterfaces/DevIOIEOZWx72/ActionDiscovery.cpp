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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503  4250 4251)
#endif

#include "stdafx.h"
#include "ActionDiscovery.h"
#include "ActionAuthentification.h"
#include "Interface.h"
#include "Equipment.h"

namespace DevIO { namespace OZWx72IE {

// class ActionDiscovery
ActionDiscovery::ActionDiscovery(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_EQUIPMENT_DISCOVERY> discoveryRequest)
	: Action( equipment )
	, m_discoveryRequest( discoveryRequest )
	, m_menuItemsCount(0)
	, m_dataItemsCount(0)
	, m_deviceCount(0)
	, m_trendNr(0)
	, m_deviceRootId("")
	, m_blocName("")
{
}

Equipment & ActionDiscovery::equipment() const
{
	return m_equipment;
}

std::string ActionDiscovery::traceName() const
{
	return "discovering equipment";
}

void ActionDiscovery::discoveryState(USHORT usError)
{
	discoveredEquipment.setState( usError );
	m_discoveryRequest.data()->sHeader.sStatus.usEquipment = usError;
	discoveredEquipment.apply( m_discoveryRequest.data() );
}

void ActionDiscovery::clean()
{
	Action::clean();
}

Action::Result ActionDiscovery::start()
{
	if (!checkEquipmentConnected())
	{
		return Failed;
	}

	return subActionDeviceVersion();
}

Action::Result ActionDiscovery::subActionDiscovery()
{
	//Request URI -> https://mydevice/api/menutree/device_root.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/menutree/device_root.json";
	s_requestURL << "?SessionId=" << m_equipment.getSessionId();
	s_requestURL << "&SerialNumber=" << m_equipment.id.equipmentAddress;
	s_requestURL << "&TreeName=" << m_equipment.getTreeName();

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionDiscovery::subActionHttpGetDeviceRootCompleted);
}

Action::Result ActionDiscovery::subActionHttpGetDeviceRootCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"TreeItem": {
		"Id": ""
		},
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDeviceRootCompleted HTTP Fail") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mValue device_root_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), device_root_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDeviceRootCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	if(device_root_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDeviceRootCompleted subAction.responseValue() not a object type") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = device_root_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDeviceRootCompleted JSON Object null") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDeviceRootCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDeviceRootCompleted Result Object null") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	std::string success = "";
	json_spirit::mObject::const_iterator it_success = result.find("Success");
	if (it_success != result.end() && (it_success->second.type() == json_spirit::str_type))
		success = it_success->second.get_str();

	if(success == "false")
	{
		json_spirit::mObject err;
		it_success = result.find("Error");
		if (it_success != result.end() && (it_success->second.type() == json_spirit::obj_type))
			err = it_success->second.get_obj();

		std::string txt = "";
		std::string nr = "";
		if(err.size() != 0)
		{
			json_spirit::mObject::const_iterator it_txt = err.find("Txt");
			if (it_txt != err.end() && (it_txt->second.type() == json_spirit::str_type))
				txt = it_txt->second.get_str();

			it_txt = err.find("Nr");
			if (it_txt != err.end() && (it_txt->second.type() == json_spirit::str_type))
				nr = it_txt->second.get_str();
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDeviceRootCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	it = obj.find("TreeItem");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDeviceRootCompleted TreeItem not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject treeItem = it->second.get_obj();
	if(treeItem.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDeviceRootCompleted treeItem JSON Object null") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	it = treeItem.find("Id");
	if (it != treeItem.end() && (it->second.type() == json_spirit::str_type))
		m_deviceRootId = it->second.get_str();

	if(m_deviceRootId.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDeviceRootCompleted Id value null") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	//Request URI ->  https://mydevice/api/menutree/list.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/menutree/list.json";
	s_requestURL << "?SessionId=" << m_equipment.getSessionId();
	s_requestURL << "&Id=" << m_deviceRootId;

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionDiscovery::subActionHttpGetListCompleted);
}

Action::Result ActionDiscovery::subActionHttpGetListCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"MenuItems": ...,
		"DatapointItems": [
				{"Id": "", "Address": "", "DpSubKey": "", "WriteAccess": "",
				"Text" : { "CatId": "", "GroupId": "", "Id": "", "Long": "", "Short": "", }}, ...],
		"WidgetItems": ...,
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetListCompleted HTTP Fail") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mValue list_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), list_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetListCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	if(list_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetListCompleted subAction.responseValue() not a object type") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = list_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetListCompleted JSON Object null") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetListCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetListCompleted Result Object null") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	std::string success = "";
	json_spirit::mObject::const_iterator it1 = result.find("Success");
	if (it1 != result.end() && (it1->second.type() == json_spirit::str_type))
		success = it1->second.get_str();

	if(success == "false")
	{
		json_spirit::mObject err;
		it1 = result.find("Error");
		if (it1 != result.end() && (it1->second.type() == json_spirit::obj_type))
			err = it1->second.get_obj();

		std::string txt = "";
		std::string nr = "";
		if(err.size() != 0)
		{
			json_spirit::mObject::const_iterator it_txt = err.find("Txt");
			if (it_txt != err.end() && (it_txt->second.type() == json_spirit::str_type))
				txt = it_txt->second.get_str();

			it_txt = err.find("Nr");
			if (it_txt != err.end() && (it_txt->second.type() == json_spirit::str_type))
				nr = it_txt->second.get_str();
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetListCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	it = obj.find("DatapointItems");
	if (it != obj.end() && (it->second.type() == json_spirit::array_type))
	{
		json_spirit::mArray datapointItems = it->second.get_array();
		if(datapointItems.size() != 0)
		{
			std::string menuItemId, menuItemName;
			if(!m_menuItems.empty() && m_menuItemsCount != 0)
			{
				menuItemId = m_menuItems[m_menuItemsCount -1].id;
				menuItemName = m_menuItems[m_menuItemsCount -1].menuTreeName + "_" + m_menuItems[m_menuItemsCount -1].name;
			}
			else
			{
				menuItemId = m_deviceRootId;
				menuItemName = "Device_root";
			}
			
			getDataPointItems(datapointItems, menuItemId, menuItemName);
		}
	}
	
	it = obj.find("MenuItems"); // brose MenuItems
	if (it != obj.end() && (it->second.type() == json_spirit::array_type))
	{
		json_spirit::mArray menuItems = it->second.get_array();
		if(menuItems.size() != 0)
		{
			for (size_t i = 0; i < menuItems.size(); i++)
			{
				if(menuItems[i].type() != json_spirit::obj_type)
					continue;

				json_spirit::mObject menuItem = menuItems[i].get_obj();

				// get menuItem Id
				std::string menuId = "";
				json_spirit::mObject::const_iterator it_menuitem = menuItem.find("Id");
				if (it_menuitem != menuItem.end() && it_menuitem->second.type() == json_spirit::str_type)
					menuId = it_menuitem->second.get_str();

				// get menuItem short text
				std::string menuName = "";
				json_spirit::mObject text;
				it_menuitem = menuItem.find("Text");
				if (it_menuitem != menuItem.end() && it_menuitem->second.type() == json_spirit::obj_type)
					text = it_menuitem->second.get_obj();

				if(!text.empty())
				{
					json_spirit::mObject::const_iterator it_text = text.find("Short");
					if (it_text != text.end() && it_text->second.type() == json_spirit::str_type)
						menuName = it_text->second.get_str();

					// cleaning special characters
					if(!menuName.empty())
						m_equipment.cleanName(menuName);
				}

				if(!menuId.empty())
				{
					s_menuItem struct_menuItem;
					struct_menuItem.id = menuId;
					struct_menuItem.name = menuName;
					if(m_menuItemsCount != 0)
						struct_menuItem.menuTreeName = m_menuItems[m_menuItemsCount -1].name;
					m_menuItems.push_back(struct_menuItem);
				}
			}
		}	
	}

	if( m_menuItemsCount < m_menuItems.size())
	{
		//Request URI ->  https://mydevice/api/menutree/list.format
		std::stringstream s_requestURL;
		s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/menutree/list.json";
		s_requestURL << "?SessionId=" << m_equipment.getSessionId();
		s_requestURL << "&Id=" << m_menuItems[m_menuItemsCount].id;
		m_menuItemsCount++;

		std::string requestURL = s_requestURL.str();
		return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionDiscovery::subActionHttpGetListCompleted);
	}

	if(m_blocs.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetListCompleted no data point found") 
			% m_equipment.id;
		discoveryState(DEVIO_NO_DATA);
		return Completed;
	}

	if(Interface::global().trendChannels() != 0 && !m_equipment.noHistorical())
	{
		m_trendNr = Interface::global().trendChannels();
		return subActionTrend();
	}

	return subActionBloc();
}

void ActionDiscovery::getDataPointItems(json_spirit::mArray datapointItems, const std::string& menuItemId, const std::string& menuItemName)
{
	for (size_t i = 0; i < datapointItems.size(); i++)
	{
		if(datapointItems[i].type() != json_spirit::obj_type)
			continue;

		json_spirit::mObject datapointItem = datapointItems[i].get_obj();

		// get data Id
		std::string dataId = "";
		json_spirit::mObject::const_iterator itdatapoint = datapointItem.find("Id");
		if (itdatapoint != datapointItem.end() && itdatapoint->second.type() == json_spirit::str_type)
			dataId = itdatapoint->second.get_str();
		
		// get data type
		USHORT dataType = DEVIO_INPUT_OUTPUT;
		itdatapoint = datapointItem.find("WriteAccess");
		if (itdatapoint != datapointItem.end() && itdatapoint->second.type() == json_spirit::str_type)
		{
			std::string writeAccess = itdatapoint->second.get_str();
			if(writeAccess == "false")
				dataType = DEVIO_INPUT;
		}

		std::string dataAddress = "", dataDbSubKey = "";
		if(!m_equipment.indirectAccess())
		{
			json_spirit::mObject::const_iterator itdatapoint = datapointItem.find("Address");
			if (itdatapoint != datapointItem.end() && itdatapoint->second.type() == json_spirit::str_type)
				dataAddress = itdatapoint->second.get_str();

			itdatapoint = datapointItem.find("DpSubKey");
			if (itdatapoint != datapointItem.end() && itdatapoint->second.type() == json_spirit::str_type)
				dataDbSubKey = itdatapoint->second.get_str();

			if(dataAddress.empty() || dataDbSubKey.empty())
				continue;
		}

		if(!dataId.empty())
		{
			s_dataItem struct_dataItem;
			struct_dataItem.dataId = dataId;
			struct_dataItem.dataAddress = dataAddress;
			struct_dataItem.dataDpSubKey = dataDbSubKey;
			struct_dataItem.dataType = dataType;

			iblocs it= m_blocs.find(menuItemId);
			if(it != m_blocs.end())
			{
				it->second.datas.push_back(struct_dataItem);
			}
			else
			{
				s_bloc struct_bloc;
				struct_bloc.blocName = menuItemName;
				struct_bloc.datas.push_back(struct_dataItem);
				m_blocs.insert(blocs_pair(menuItemId, struct_bloc));
			}
		}
	}
}

Action::Result ActionDiscovery::subActionBloc()
{
	if(m_dataItemsCount!=0) m_dataItemsCount = 0;
	s_bloc bloc = m_blocs.begin()->second;

	std::string blocName = bloc.blocName;
	std::string blocAddress = m_blocs.begin()->first;

	DevIO::kit::DiscoveredBloc b;
	b.setAddress(blocAddress); 
	b.sHeaderIO.usIOType = DEVIO_INPUT;
	b.sHeaderIO.ulPeriodicity = (m_bloc.sHeaderIO.usIOType == DEVIO_OUTPUT ? 0 : 1000);
	b[DEVIO_ID_PARAMETER_DESCRIPTION] = blocName;

	m_dataItems = bloc.datas;
	for (USHORT us = 0; us < m_dataItems.size(); us ++)
	{
		if(m_dataItems[us].dataType == DEVIO_INPUT_OUTPUT)
		{
			b.sHeaderIO.usIOType = DEVIO_INPUT_OUTPUT;
			break;
		}
	}

	m_bloc = b;
	m_blocName = blocName;
	m_blocs.erase(m_blocs.begin()->first);
	return subActionDataPointdesc();
}

Action::Result ActionDiscovery::subActionTrend()
{
	//Request URI -> http://mydevice/api/trend/download.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/trend/download.json";
	s_requestURL << "?SessionId=" << m_equipment.getSessionId();
	s_requestURL << "&TrendNr=" << m_trendNr;

	time_t ulTime = time(NULL);
	startTimeAndDate(s_requestURL ,ulTime);
	endTimeAndDate(s_requestURL ,ulTime);

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionDiscovery::subActionHttpGetTrendCompleted);
}

Action::Result ActionDiscovery::subActionHttpGetTrendCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"Download": {},
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted HTTP Fail") % m_equipment.id;
		return Failed;
	}

	json_spirit::mValue download_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), download_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		return Failed;
	}

	if(download_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted subAction.responseValue() not a object type") % m_equipment.id;
		return Failed;
	}

	json_spirit::mObject obj = download_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted JSON Object null") % m_equipment.id;
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted Result Object null") % m_equipment.id;
		return Failed;
	}
	std::string success = "";
	json_spirit::mObject::const_iterator it_success = result.find("Success");
	if (it_success != result.end() && (it_success->second.type() == json_spirit::str_type))
		success = it_success->second.get_str();

	if(success == "false")
	{
		json_spirit::mObject err;
		it_success = result.find("Error");
		if (it_success != result.end() && (it_success->second.type() == json_spirit::obj_type))
			err = it_success->second.get_obj();

		std::string txt = "";
		std::string nr = "";
		if(err.size() != 0)
		{
			json_spirit::mObject::const_iterator it_txt = err.find("Txt");
			if (it_txt != err.end() && (it_txt->second.type() == json_spirit::str_type))
				txt = it_txt->second.get_str();

			it_txt = err.find("Nr");
			if (it_txt != err.end() && (it_txt->second.type() == json_spirit::str_type))
				nr = it_txt->second.get_str();
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;

		m_trendNr--;
		if(m_trendNr != 0)
			return subActionTrend();

		return subActionBloc();
	}

	it = obj.find("Download");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted Download not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		m_trendNr--;
		if(m_trendNr != 0)
			return subActionTrend();

		return subActionBloc();
	}

	json_spirit::mObject download = it->second.get_obj();
	if (download.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted Download JSON Object null") % m_equipment.id;
		m_trendNr--;
		if(m_trendNr != 0)
			return subActionTrend();

		return subActionBloc();
	}

	json_spirit::mObject::const_iterator it_data = download.find("Data");
	if (it_data == download.end() || (it_data->second.type() != json_spirit::str_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted Data not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		m_trendNr--;
		if(m_trendNr != 0)
			return subActionTrend();

		return subActionBloc();
	}

	std::string data = it_data->second.get_str();
	if(data.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted no data found") % m_equipment.id;
		m_trendNr--;
		if(m_trendNr != 0)
			return subActionTrend();

		return subActionBloc();
	}

	return subActionDownloadFile(data);
}

Action::Result ActionDiscovery::subActionDownloadFile(const std::string& data)
{	/*
	Linge 1		Information installation;
	Linge 2		;
	Linge 3		Nom installation;Adresse appareil;Type d'appareil;Numéro de série;Adresse IP;Création fichier;;Version fichier; 
	Linge 4		OZW772.16;1.0.4;OZW772.16;00FD00FF67C9;172.24.76.132;15:43;04.06.20;1.00;
	Linge 5		;
	Linge 6		Tendance canal 1;analyse CTA admin;
	Linge 7		Intervalle;15m;
	Linge 8		Début;15:43:00;04.06.2020;
	Linge 9		Fin;15:43:00;04.06.2020;
	Linge 10	;
	Linge 11    Date;Heure du jour;Home \u003E 1.1.51 CTA02 - Admin \u003E Inputs: Temp Reprise;Home \u003E 1.1.51 CTA02 - Admin \u003E Inputs: Temp Soufflage;Home \u003E 1.1.51 CTA02 - Admin \u003E Inputs: Temp ambiante A3.6;Home \u003E 1.1.51 CTA02 - Admin \u003E Inputs: Actual value outside temp;*/

	size_t numLine = 0;
	bool ko = false;
	std::istringstream trend_file(data);
	std::string line = "";
	std::string blocName = "", blocAddress ="";
	s_trend trend;
	while(std::getline(trend_file, line))
	{
		numLine += 1;
		if( numLine == 6 )
		{
			int index = 0;
			std::string trendName = "";
			while(!line.empty())
			{
				std::string param;
				csvLine(line, param);

				if(index == 0)
				{
					boost::smatch mr;
					if (boost::regex_match(param, mr, boost::regex("[a-zA-Z ]*([0-9]+)")))
					{
						std::string trendNumber = mr[1].str();
						USHORT usTrendNumber = atoi(trendNumber.c_str());
						if(usTrendNumber != m_trendNr)
						{
							DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted wrong trend number request trendNr>%s response trendNr>%s") 
								% m_equipment.id
								% m_trendNr
								% usTrendNumber;
							ko = true;
							break;
						}
					}
				}
				
				if(index == 1)
				{
					// cleaning special characters
					m_equipment.cleanName(param);
					blocName = param + "_H"; // param == analyse CTA admin
					blocAddress = param;
					trend.bloc.setAddress(blocAddress); 
					trend.bloc.sHeaderIO.usIOType = DEVIO_INPUT;
					trend.bloc.sHeaderIO.ulPeriodicity = 0;
					trend.bloc[DEVIO_ID_PARAMETER_DESCRIPTION] = blocName;

					std::ostringstream oss;
					oss << "TREND_" << m_trendNr;
					trend.histo.setAddress(oss.str());
					trend.histo.setName(oss.str());
				}
				index++;
			}
		}

		if(ko)
			break;

		if( numLine == 11 )
		{
			int index = 0;
			while(!line.empty())
			{
				std::string param;
				csvLine(line, param);
				boost::smatch mr;
				if (!boost::regex_match(param, mr, boost::regex("(.*)>\\s*([0-9]+\\.[0-9]+(\\.[0-9]+)*)(.*)>(.*)>(.*)\\:(.*)")))
				{
					index++;
					continue;
				}

				std::string deviceAddress = mr[2].str();
				if(deviceAddress != m_equipment.getDeviceAddr())
				{
					index++;
					continue;
				}

				// cleaning start& end spaces 
				cleanStartSpace(mr[5].str());
				cleanStartSpace(mr[6].str());
				cleanEndSpace(mr[5].str());
				cleanEndSpace(mr[6].str());

				std::string dataBlocName = mr[5].str() + "_" + mr[6].str();
				if(dataBlocName.empty())
				{
					index++;
					continue;
				}
				
				// cleaning special characters
				m_equipment.cleanName(dataBlocName);

				std::string dataName = mr[7].str();
				if(dataName.empty())
				{
					index++;
					continue;
				}

				// cleaning start spaces 
				cleanStartSpace(dataName);
				// cleaning special characters
				m_equipment.cleanName(dataName);
				s_trend_data trend_data;

				std::ostringstream oss;
				oss << index;
				trend_data.index = oss.str();
				trend_data.dataName = dataName;
				trend_data.dataBlocName = dataBlocName;
				trend_data.blocName = blocName;
				trend_data.blocAddress = blocAddress;

				itrends it= m_trends.find(m_trendNr);
				if(it != m_trends.end())
					it->second.trendData.push_back(trend_data);
				else
				{
					trend.trendData.push_back(trend_data);
					m_trends.insert(trends_pair(m_trendNr, trend));
				}

				index++;
			}

			break;
		}
	}

	if(!ko && m_trends[m_trendNr].trendData.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetTrendCompleted no data found in trend number %s") 
				% m_equipment.id
				% m_trendNr;
	}

	m_trendNr--;
	if(m_trendNr != 0)
		return subActionTrend();

	return subActionBloc();
}

Action::Result ActionDiscovery::subActionDataPointdesc()
{
	std::stringstream s_requestURL;
	if(m_equipment.indirectAccess())
	{
		// Request URI -> https://mydevice/api/menutree/datapoint_desc.format	
		s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/menutree/datapoint_desc.json";
		s_requestURL << "?SessionId=" << m_equipment.getSessionId();
		s_requestURL << "&Id=" << m_dataItems[m_dataItemsCount].dataId;
	}
	else
	{
		//Request URI -> https://mydevice/api/menutree/datapoint_desc_direct.format
		s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/menutree/datapoint_desc_direct.json";
		s_requestURL << "?SessionId=" << m_equipment.getSessionId();
		s_requestURL << "&SerialNumber=" << m_equipment.id.equipmentAddress;
		s_requestURL << "&Address=" << m_dataItems[m_dataItemsCount].dataAddress;
		s_requestURL << "&DpSubKey=" << m_dataItems[m_dataItemsCount].dataDpSubKey;
	}

	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionDiscovery::subActionHttpGetDatapointDescCompleted);

}

Action::Result ActionDiscovery::subActionHttpGetDatapointDescCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"Description": { "Type": "...", ...},
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted HTTP Fail") % m_equipment.id;
		return subActionNextDataPointdesc();
	}

	json_spirit::mValue data_description_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), data_description_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		return subActionNextDataPointdesc();
	}

	if(data_description_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted subAction.responseValue() not a object type") % m_equipment.id;
		return subActionNextDataPointdesc();
	}

	json_spirit::mObject obj = data_description_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted JSON Object null") % m_equipment.id;
		return subActionNextDataPointdesc();
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		return subActionNextDataPointdesc();
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted Result Object null") % m_equipment.id;
		return subActionNextDataPointdesc();
	}

	std::string success = "";
	json_spirit::mObject::const_iterator it1 = result.find("Success");
	if (it1 != result.end() && (it1->second.type() == json_spirit::str_type))
		success = it1->second.get_str();

	if(success == "false")
	{
		json_spirit::mObject err;
		it1 = result.find("Error");
		if (it1 != result.end() && (it1->second.type() == json_spirit::obj_type))
			err = it1->second.get_obj();

		std::string txt = "";
		std::string nr = "";
		if(err.size() != 0)
		{
			json_spirit::mObject::const_iterator it2 = err.find("Txt");
			if (it2 != err.end() && (it2->second.type() == json_spirit::str_type))
				txt = it2->second.get_str();

			it2 = err.find("Nr");
			if (it2 != err.end() && (it2->second.type() == json_spirit::str_type))
				nr = it2->second.get_str();
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;

		return subActionNextDataPointdesc();
	}

	it = obj.find("Description");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted Description not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		return subActionNextDataPointdesc();
	}

	json_spirit::mObject description_obj = it->second.get_obj();
	if (description_obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted Description JSON Object null") % m_equipment.id;
		return subActionNextDataPointdesc();
	}

	// Possible data types : String, Numeric, Enumeration, CheckBox, RadioButton, DateTime, TimeOfDay and Scheduler.
	std::string type = "";
	json_spirit::mObject::const_iterator it_desc = description_obj.find("Type");
	if (it_desc == description_obj.end() || (it_desc->second.type() != json_spirit::str_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted Type not found or not a JSON STRING_TYPE") % m_equipment.id;
		return subActionNextDataPointdesc();
	}
	type = it_desc->second.get_str();

	std::string dataName = "";
	it_desc = description_obj.find("Name");
	if (it_desc == description_obj.end() || (it_desc->second.type() != json_spirit::str_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted Name not found or not a JSON STRING_TYPE") % m_equipment.id;
		return subActionNextDataPointdesc();
	}
	dataName =  it_desc->second.get_str();
	// cleaning special characters
	if(!dataName.empty())
		m_equipment.cleanName(dataName);

	std::string dataParameters = "";
	std::string blocParameters = "";
	USHORT usLengthMax = 0;
	e_DEVIO_Objects devioType;

	DevIO::kit::DiscoveredData data;
	if(type == "String")
	{
		it_desc = description_obj.find("MaxLength");
		if (it_desc == description_obj.end() || (it_desc->second.type() != json_spirit::str_type))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted MaxLength not found or not a JSON STRING_TYPE") % m_equipment.id;
			return subActionNextDataPointdesc();
		}

		boost::regex numeric("[0-9]+");
		std::string maxLength = it_desc->second.get_str();
		if( !maxLength.empty() && boost::regex_match(maxLength, numeric))
		{
			usLengthMax = atoi(maxLength.c_str());
			usLengthMax = usLengthMax * sizeof(USHORT);
		}

		data.setType(DEVIO_DATA_STRING);
		data.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		data.sElectricalValue.sBuffer.usLength = 0;
		data.sElectricalValue.sBuffer.usLengthMax = (usLengthMax != 0) ? usLengthMax : 255;
	}
	else if(type == "Numeric")
	{
		// get devioType from Present value!!
		it_desc = description_obj.find("Value");
		if (it_desc == description_obj.end() || (it_desc->second.type() != json_spirit::str_type))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted Value not found or not a JSON STRING_TYPE") % m_equipment.id;
			return subActionNextDataPointdesc();
		}

		std::string presentValue = it_desc->second.get_str();
		if(!presentValue.empty() && numericType2DevIOType(devioType, presentValue))
			data.setType(devioType);
		else
			return subActionNextDataPointdesc();
	}
	else if(ozwToDevioType(devioType, type, dataParameters, usLengthMax))
	{
		data.setType(devioType);
		if((type == "DateTime") ||(type == "TimeOfDay"))
		{
			data.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			data.sElectricalValue.sBuffer.usLength = 0;
			data.sElectricalValue.sBuffer.usLengthMax = (usLengthMax != 0) ? usLengthMax : 255;
		}
	}
	else
		return subActionNextDataPointdesc();

	it_desc = description_obj.find("Unit"); // TimeOfDay - Numeric
	if (it_desc != description_obj.end() && (it_desc->second.type() == json_spirit::str_type))
	{
		std::string unit = it_desc->second.get_str();
		if(!unit.empty())
			data[DEVIO_ID_PARAMETER_UNIT] = unit;
	}
	
	std::string dataAddress = m_dataItems[m_dataItemsCount].dataId;
	if(!m_equipment.indirectAccess() && !m_dataItems[m_dataItemsCount].dataAddress.empty() &&
			!m_dataItems[m_dataItemsCount].dataDpSubKey.empty())
	{
		dataAddress = m_dataItems[m_dataItemsCount].dataAddress + "/";
		dataAddress+= m_dataItems[m_dataItemsCount].dataDpSubKey;
	}

	data.setAddress(dataAddress);
	data.sHeaderIO.usIOType = m_dataItems[m_dataItemsCount].dataType;
	data.sHeaderIO.ulPeriodicity = 0;
	data.setInfoFlags(DEVIO_NO_FLAG);
	data[DEVIO_ID_PARAMETER_DESCRIPTION] = dataName;
	if(!dataParameters.empty())
		data.setParameters(dataParameters);

	blocParameters += (blocParameters.length() ? " " : "");
	blocParameters += (m_bloc.sHeaderIO.usIOType == DEVIO_INPUT_OUTPUT ? "-SINGLEWRITE" : "");
	if(!blocParameters.empty())	
		m_bloc.setParameters(blocParameters);

	m_bloc.add(data);

	if(m_trends.size())
	{
		for(itrends it=m_trends.begin() ; it!=m_trends.end() ; it++)
		{
			trendsData t = it->second.trendData;
			trendsData::iterator it1 = std::find_if( t.begin(), t.end(), 
												boost::bind ( &s_trend_data::dataName, _1 ) == dataName );
			if(it1 == t.end())
				continue;

			if(_stricmp( it1->dataBlocName.c_str(), m_blocName.c_str()) != 0)
				continue;
			
			DevIO::kit::DiscoveredData discoveredHistoricalData = data;
			discoveredHistoricalData.sHeaderIO.usIOType = DEVIO_INPUT;
			discoveredHistoricalData[DEVIO_ID_PARAMETER_DESCRIPTION] = dataName + "_H";
			it->second.bloc.add(discoveredHistoricalData);

			DevIO::kit::DiscoveredHistoricalLink hlink;
			hlink.setBlocAddress(it1->blocAddress);
			hlink.setDataLinkAddress(dataAddress);
			hlink.setDataAddress(it1->index);
			hlink[DEVIO_ID_PARAMETER_DESCRIPTION] = discoveredHistoricalData[DEVIO_ID_PARAMETER_DESCRIPTION];
			hlink.setInfoFlags(DEVIO_NO_FLAG);
			it->second.histo.add(hlink);
			break;
		}
	}

	return subActionNextDataPointdesc();
}

Action::Result ActionDiscovery::subActionNextDataPointdesc()
{
	m_dataItemsCount++;
	if(m_dataItemsCount < m_dataItems.size())
		return subActionDataPointdesc();

	m_dataItems.clear();
	if(!m_bloc.empty())
		discoveredEquipment.add(m_bloc);

	if(m_blocs.size())
		return subActionBloc();

	// Add bloc INFO -> EnergyIndicator & Fault.
	blocInfo();
	if(!m_info.empty())
		discoveredEquipment.add(m_info);

	// Add Trends bloc_H & histo
	if(m_trends.size())
	{
		for(itrends it=m_trends.begin() ; it!=m_trends.end() ; it++)
		{
			if(!it->second.bloc.empty())
				discoveredEquipment.add(it->second.bloc);

			if(!it->second.histo.empty())
				discoveredEquipment.add(it->second.histo);
		}
	}

	discoveryState(DEVIO_OK);
	return Completed;
}

void ActionDiscovery::blocInfo()
{
	DevIO::kit::DiscoveredBloc& b = m_info;
	std::string blocName = INFO;
	b.setAddress(blocName); 
	b.sHeaderIO.usIOType = DEVIO_INPUT;
	b.sHeaderIO.ulPeriodicity = 1000;
	b[DEVIO_ID_PARAMETER_DESCRIPTION] = INFO;

	dataInformation(b, INDICATION_MESSAGE, "Indication_message");
	dataInformation(b, FAULT_MESSAGE, "Fault_message");
}

void ActionDiscovery::dataInformation(DevIO::kit::DiscoveredBloc& bloc, const std::string& dataAddress, const std::string& dataName)
{
	DevIO::kit::DiscoveredData data;
	data.setAddress(dataAddress);
	data.setInfoFlags(DEVIO_NO_FLAG);
	data.setType( DEVIO_DATA_STRING );
	data.sElectricalValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
	data.sElectricalValue.sBuffer.usLength = 0;
	data.sElectricalValue.sBuffer.usLengthMax = 255;
	data.sHeaderIO.usIOType = DEVIO_INPUT;
	data.sHeaderIO.ulPeriodicity = 0;
	data[ DEVIO_ID_PARAMETER_DESCRIPTION ] = dataName;
	bloc.add(data);
}

Action::Result ActionDiscovery::subActionDeviceVersion()
{
	//Request URI -> https://mydevice/api/device/version.format
	std::stringstream s_requestURL;
	s_requestURL << (Interface::global().isHttp()? "http":"https") << "://" << m_equipment.getDeviceIP()  << "/api/device/version.json";
	
	std::string requestURL = s_requestURL.str();
	return startSubAction( new ActionHttpGet(m_equipment, requestURL), this, &ActionDiscovery::subActionHttpGetVersionCompleted);
}

Action::Result ActionDiscovery::subActionHttpGetVersionCompleted(Result subActionResult, ActionHttp & subAction)
{
	/*{
		"Version": "",
		"Result": ...
	}*/

	if (subActionResult == Failed || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetVersionCompleted HTTP Fail") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mValue data_description_obj;
	try 
	{
		json_spirit::read_string_or_throw(subAction.responseValue(), data_description_obj);	
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetVersionCompleted json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	if(data_description_obj.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetVersionCompleted subAction.responseValue() not a object type") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject obj = data_description_obj.get_obj();
	if (obj.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetVersionCompleted JSON Object null") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject::const_iterator it = obj.find("Result");
	if (it == obj.end() || (it->second.type() != json_spirit::obj_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetVersionCompleted Result not found or not a JSON OBJECT_TYPE") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	json_spirit::mObject result = it->second.get_obj();
	if (result.size() == 0)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetVersionCompleted Result Object null") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	std::string success = "";
	json_spirit::mObject::const_iterator it1 = result.find("Success");
	if (it1 != result.end() && (it1->second.type() == json_spirit::str_type))
		success = it1->second.get_str();

	if(success == "false")
	{
		json_spirit::mObject err;
		it1 = result.find("Error");
		if (it1 != result.end() && (it1->second.type() == json_spirit::obj_type))
			err = it1->second.get_obj();

		std::string txt = "";
		std::string nr = "";
		if(err.size() != 0)
		{
			json_spirit::mObject::const_iterator it2 = err.find("Txt");
			if (it2 != err.end() && (it2->second.type() == json_spirit::str_type))
				txt = it2->second.get_str();

			it2 = err.find("Nr");
			if (it2 != err.end() && (it2->second.type() == json_spirit::str_type))
				nr = it2->second.get_str();

			// Session not valid, get new SessionId.
			if(nr == "2")
				return startSubAction(new ActionAuthentification(m_equipment), this, &ActionDiscovery::subActionAuthentificationCompleted);
		}

		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetVersionCompleted service error <%s><%s>") 
			% m_equipment.id 
			% txt
			% nr;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}

	std::string version = "";
	it = obj.find("Version");
	if (it == obj.end() || (it->second.type() != json_spirit::str_type))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetVersionCompleted Version not found or not a JSON STRING_TYPE") % m_equipment.id;
		discoveryState(DEVIO_NO_OK);
		return Failed;
	}
	version = it->second.get_str();
	discoveredEquipment[DEVIO_ID_PARAMETER_SOFTWARE_VERSION] = version;
	return subActionDiscovery();
}

bool ActionDiscovery::ozwToDevioType(e_DEVIO_Objects& devioType, const std::string& ozwType, std::string& dataParameters, USHORT& usLengthMax)
{
	if(ozwType == "DateTime") // "DD/MM/YY hh:mm"
	{
		dataParameters += (dataParameters.length() ? " " : "");
		dataParameters += "-DT";
		usLengthMax = 14 * sizeof(USHORT);
		devioType = DEVIO_DATA_STRING;
	}
	else if(ozwType == "TimeOfDay") //   "DD-hh:mm:ss" (Resolution!!)
	{
		dataParameters += (dataParameters.length() ? " " : "");
		dataParameters += "-TOD";
		usLengthMax = 11 * sizeof(USHORT);
		devioType = DEVIO_DATA_STRING;
	}
	else if(ozwType == "Enumeration")
	{
		devioType = DEVIO_DATA_BYTE;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted Type(%s) not supported") % m_equipment.id % ozwType;
		return false;
	}

	return true;
}

bool ActionDiscovery::numericType2DevIOType(e_DEVIO_Objects& devioType, std::string& numericValue)
{
	boost::regex i_numeric("[-+]*[0-9]+");
	boost::regex f_numeric("[-+]*[0-9]+\\.?[0-9 ]+");
	if(boost::regex_match(numericValue, i_numeric))
	{
		devioType = DEVIO_DATA_INT;
		return true;
	}

	if(boost::regex_match(numericValue, f_numeric))
	{
		devioType = DEVIO_DATA_DOUBLE;
		return true;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionDiscovery::subActionHttpGetDatapointDescCompleted get DevIOType from data point Numeric failed") % m_equipment.id;
	return false;
}

Action::Result ActionDiscovery::subActionAuthentificationCompleted(Result subActionResult, ActionAuthentification & subAction)
{	
	if (subActionResult == Failed)
	{
		m_equipment.setConnected(false);
		discoveryState(DEVIO_NO_OK);
		return subActionResult;
	}

	return subActionDeviceVersion();
}
void ActionDiscovery::cleanStartSpace(std::string& str)
{
	size_t pos_s = str.find_first_not_of(" ", 0);
	if (pos_s > 0 && pos_s != std::string::npos)
		str.erase(0, pos_s);
}
void ActionDiscovery::cleanEndSpace(std::string& str)
{
	size_t pos_e = str.find_last_not_of(" ", str.size());
	if (pos_e < str.length() - 1 && pos_e != std::string::npos)
		str.erase(pos_e + 1, str.size());
}
}}
