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
#include "Interface.h"
#include "Equipment.h"
#include "ActionWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace MCXIE {

// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
}

extern unsigned int GetModbusMCXAddrInInt(std::string addr);
extern std::string GetModbusMCXAddr(std::string addr);

std::string convertValueToWrite(DEVIO_SRV_OBJECT sObject)
{
	std::string value = "";
	std::stringstream ss;
	switch(sObject.usType)
	{
		case DEVIO_DATA_BOOL:
			value = sObject.sValue.b ? "1":"0";
			break;
		case DEVIO_DATA_BYTE:
		case DEVIO_DATA_UCHAR:
		case DEVIO_DATA_CHAR:
			ss << (USHORT) sObject.sValue.by;
			value = ss.str(); 
			break;
		case DEVIO_DATA_USHORT:
			ss << sObject.sValue.us;
			value = ss.str(); 
			break;
		case DEVIO_DATA_SHORT: 
			ss << sObject.sValue.s;
			value = ss.str(); 
			break;
		case DEVIO_DATA_UINT:
			ss << sObject.sValue.ui;
			value = ss.str(); 
			break;
		case DEVIO_DATA_INT:
			ss << sObject.sValue.i;
			value = ss.str(); 
			break;
		case DEVIO_DATA_ULONG:
			ss << sObject.sValue.ul;
			value = ss.str(); 
			break;
		case DEVIO_DATA_LONG:		
			ss << sObject.sValue.l;
			value = ss.str(); 
			break;
		case DEVIO_DATA_DOUBLE:	
			ss << std::fixed << std::setprecision(0) << (sObject.sValue.d *10);
			value = ss.str();
			break;
		case DEVIO_DATA_FLOAT:
			ss << std::fixed << std::setprecision(0) << (((double) sObject.sValue.f )*10);
			value = ss.str();
			break;
		default:
			break;
	}
	return value;
}

Action::Result ActionWriteData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_OUTPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for output")
			% m_equipment.id;
		setAllDataState( DEVIO_ILLEGAL );
		return Failed;
	}

	std::string EqAdr((PSZ)m_readWriteRequest->aucEquipmentAddress);
	std::string callAdr((PSZ)m_readWriteRequest->aucEquipmentCallAddress);
	if(( callAdr == "" )||( callAdr == "null" ))
		callAdr = EqAdr;

	std::map<unsigned int,std::string> addrs;
	addrs.clear();
	DevIOTime now = DevIOTime::now();
	unsigned int countAddr=0;
	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		std::string addr((PSZ) m_readWriteRequest->sObject[i].aucAddress);
		unsigned int iaddr = GetModbusMCXAddrInInt(addr);
		if(!iaddr)
		{
			m_readWriteRequest->sObject[i].sTime = now;
			m_readWriteRequest->sObject[i].usState = DEVIO_BAD_CONFIG;
		}
		else
		{
			std::string value = convertValueToWrite(m_readWriteRequest->sObject[i]);
			if(value == "")
			{
				m_readWriteRequest->sObject[i].sTime = now;
				m_readWriteRequest->sObject[i].usState = DEVIO_NOT_SUPPORTED;
			}
			else
			{
				unsigned long Len;
				Interface::global().parameters[ Interface::ParamDataLen ].in((PSZ)m_readWriteRequest->sObject[i].aucParameters).getValue(Len);
				if( addrs.find(iaddr) == addrs.end())
				{
					std::stringstream ss;
					ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << iaddr;
					ss << "&len" << std::dec << countAddr << "=0x" << std::hex << Len;
					ss << "&val" << std::dec << countAddr << "=" << value;
					countAddr++;
					addrs.insert(std::pair<unsigned int,std::string>(iaddr,ss.str()));
				}
			}
		}		
	}
	if(!addrs.size())
	{
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}
	std::stringstream ss;
	ss << "rq=0x401";
	
	for ( std::map<unsigned int,std::string>::iterator it = addrs.begin() ; it != addrs.end(); it++ )
	{
		ss << it->second;
	}
	std::string prefix =  m_equipment.isHttpS() ? "https://":"http://";
	return startSubAction( new ActionHttpPost(m_equipment, prefix + callAdr + "/cgi-bin/req.cgi",m_equipment.getUser(),m_equipment.getPwd(),ss.str() ), this, &ActionWriteData::subActionHttp);

	
}

Action::Result ActionWriteData::subActionHttp(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		setAllDataState( httpStatusToDevioStatus(subAction.httpStatus()) );
		return Failed;
	}
	if(!subAction.responseValue().length() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttp empty response") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}
	if(!ValuesDecoder(subAction.responseValue()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttp bad response type") % m_equipment.id;
		setAllDataState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}
	DevIOTime now = DevIOTime::now();
	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		m_readWriteRequest->sObject[i].sTime = now;
		m_readWriteRequest->sObject[i].usState = DEVIO_OK;
		std::string addrMCX = GetModbusMCXAddr(std::string((PSZ) m_readWriteRequest->sObject[i].aucAddress));
		iElems ii = m_response.elems.find(addrMCX);
		if(ii != m_response.elems.end())
		{
			Elem v = ii->second;
			if(v.err != "0")
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttp found in error elem addr:\"%s\" err:\"%s\"") % m_equipment.id % v.addr  % v.err;
				m_readWriteRequest->sObject[i].usState = DEVIO_NO_OK;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) ActionWriteData::subActionHttp found elem addr:\"%s\" err:\"%s\"") % m_equipment.id % v.addr % v.err;
				m_readWriteRequest->sObject[i].usState = DEVIO_OK;
			}	
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttp not found elem addr:\"%s\"") % m_equipment.id % addrMCX;
			m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
		}
	}
	
	return Completed;
}

bool ActionWriteData::ValuesDecoder(std::string xmldata)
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



} }
