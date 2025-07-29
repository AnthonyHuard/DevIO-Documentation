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
#include "ActionReadPlanning.h"
#include "Equipment.h"

namespace DevIO { namespace MCXIE {


// class ActionReadPlanning

ActionReadPlanning::ActionReadPlanning(Equipment & equipment, std::string Query)
	: Action( equipment)
	, m_Query(Query)
{

}

extern unsigned int GetModbusMCXAddrInInt(std::string addr);

Action::Result ActionReadPlanning::start()
{
	if ( !checkEquipmentConnected() )
	{
		return Failed;
	}
 
	std::size_t found = m_Query.find("-");
	if (found == std::string::npos)
		return Failed;

	std::string addrFirst = m_Query.substr(0,found);
	std::string addrLast = m_Query.substr(found+1);
	
	unsigned int iaddrFirst = GetModbusMCXAddrInInt(addrFirst);
	unsigned int iaddrLast = GetModbusMCXAddrInInt(addrLast);

	std::set<unsigned int> addrs;
	addrs.clear();

	for(unsigned int i=iaddrFirst;i <= iaddrLast;i++)
	{
		addrs.insert(i);		
	}
	if(!addrs.size())
		return Failed;
	
	std::stringstream ss;
	ss << "rq=0x400";
	unsigned int countAddr=0;
	for ( std::set<unsigned int>::iterator it = addrs.begin() ; it != addrs.end(); it++ )
	{
		ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << *it;
		countAddr++;
	}
		
	std::string prefix =  m_equipment.isHttpS() ? "https://":"http://";
	return startSubAction( new ActionHttpPost(m_equipment, prefix + m_equipment.id.equipmentAddress + "/cgi-bin/req.cgi",m_equipment.getUser(),m_equipment.getPwd(),ss.str() ), this, &ActionReadPlanning::subActionHttp);
}
Action::Result ActionReadPlanning::subActionHttp(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadPlanning::subActionHttp HTTP Fail") % m_equipment.id;
		return Failed;
	}
	if(!subAction.responseValue().length() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadPlanning::subActionHttpParameterList empty response") % m_equipment.id;
		return Failed;
	}

	if(!ValuesDecoder(subAction.responseValue()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadPlanning::subActionHttpParameterList bad response type") % m_equipment.id ;
		return Failed;
	}

	return Completed;
}
 
bool ActionReadPlanning::ValuesDecoder(std::string xmldata)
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
			elem.val = v.second.get<std::string>("val","");
			elem.err = v.second.get<std::string>("err","");
			
			if(elem.addr != "")
			{
				m_response.elems.insert(Elems_Pair(elem.addr,elem));
			}
		}			
	}
	return true;
}

bool ActionReadPlanning::checkResponse()
{
	std::size_t found = m_Query.find("-");
	if (found == std::string::npos)
		return false;
	std::string addrFirst = m_Query.substr(0,found);
	std::string addrLast = m_Query.substr(found+1);
	
	unsigned int iaddrFirst = GetModbusMCXAddrInInt(addrFirst);
	unsigned int iaddrLast = GetModbusMCXAddrInInt(addrLast);

	std::set<unsigned int> addrs;
	addrs.clear();

	for(unsigned int i=iaddrFirst;i <= iaddrLast;i++)
	{
		std::stringstream ss;
		ss << "0x" << std::hex << i;
		iElems ii = m_response.elems.find(ss.str());
		if(ii != m_response.elems.end())
		{
			Elem v = ii->second;
			if(v.err != "0")
			{
				return false;
			}
		}
		else
			return false;
	}
	return true;
}

// class ActionReadHVAC

ActionReadHVAC::ActionReadHVAC(Equipment & equipment,std::string range)
	: ActionReadPlanning( equipment, range )
{
}
std::string ActionReadHVAC::traceName() const
{
	std::string trace = "reading HVAC Planning ";
	trace += m_Query;
	return trace;
}

// class ActionReadLight

ActionReadLight::ActionReadLight(Equipment & equipment,std::string range)
	: ActionReadPlanning( equipment, range )
{
}
std::string ActionReadLight::traceName() const
{
	std::string trace = "reading Light Planning ";
	trace += m_Query;
	return trace;
}

// class ActionReadMiscellaneous

ActionReadMiscellaneous::ActionReadMiscellaneous(Equipment & equipment,std::string range)
	: ActionReadPlanning( equipment, range )
{
}
std::string ActionReadMiscellaneous::traceName() const
{
	std::string trace = "reading Miscellaneous Planning ";
	trace += m_Query;
	return trace;
}

// class ActionReadBankHolidays

ActionReadBankHolidays::ActionReadBankHolidays(Equipment & equipment,std::string range)
	: ActionReadPlanning( equipment, range )
{
}
std::string ActionReadBankHolidays::traceName() const
{
	return "reading Bank Holidays";
}


} }