//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionWritePlanning.h"
#include "Equipment.h"

namespace DevIO { namespace MCXIE {


// class ActionWritePlanning

ActionWritePlanning::ActionWritePlanning(Equipment & equipment, std::string Query)
	: Action( equipment)
	, m_Query(Query)
{

}

extern unsigned int GetModbusMCXAddrInInt(std::string addr);

Action::Result ActionWritePlanning::start()
{
	if ( !checkEquipmentConnected() )
	{
		return Failed;
	}
	
	std::stringstream ss;
	ss << "rq=0x401" << m_Query;
		
	std::string prefix =  m_equipment.isHttpS() ? "https://":"http://";
	return startSubAction( new ActionHttpPost(m_equipment, prefix + m_equipment.id.equipmentAddress + "/cgi-bin/req.cgi",m_equipment.getUser(),m_equipment.getPwd(),ss.str() ), this, &ActionWritePlanning::subActionHttp);
}

std::string ActionWritePlanning::traceName() const
{
	return "writing Planning Part";
}

Action::Result ActionWritePlanning::subActionHttp(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWritePlanning::subActionHttp HTTP Fail") % m_equipment.id;
		return Failed;
	}
	if(!subAction.responseValue().length() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWritePlanning::subActionHttpParameterList empty response") % m_equipment.id;
		return Failed;
	}

	if(!ValuesDecoder(subAction.responseValue()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWritePlanning::subActionHttpParameterList bad response type") % m_equipment.id ;
		return Failed;
	}

	return Completed;
}
 
bool ActionWritePlanning::ValuesDecoder(std::string xmldata)
{
	m_response.elems.clear();
	std::stringstream ss;
	ss << xmldata;
	boost::property_tree::ptree pt;
	boost::property_tree::xml_parser::read_xml(ss, pt);
	
	BOOST_FOREACH(boost::property_tree::ptree::value_type &v,
            pt.get_child("values"))
	{
		if(v.first == "elem")
		{
			Elem elem;
			elem.addr = v.second.get<std::string>("addr","");
			elem.err = v.second.get<std::string>("err","");
			
			if(elem.addr != "")
			{
				m_response.elems.insert(Elems_Pair(elem.addr,elem));
			}
		}			
	}
	return true;
}

bool ActionWritePlanning::checkResponse()
{
	for(iElems it = m_response.elems.begin();it != m_response.elems.end();it++)
	{	
		Elem v = it->second;
		if(v.err != "0")
		{
			return false;
		}
	}
	return true;
}

} }