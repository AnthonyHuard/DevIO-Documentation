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
#include "ActionReadData.h"
#include "ActionReadStatistics.h"
#include "Equipment.h"

namespace DevIO { namespace MCXIE {

// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
}

unsigned int GetModbusMCXAddrInInt(std::string addr)
{
	unsigned int ret;
	ret = ::atoi(addr.c_str());
	if(ret > 0x10000)
		return 0;
	if(ret < 1)
		return 0;
	ret += 0x1550000;
	ret--;
	return(ret);
}

bool GetModbusOffSetAddr(std::string addr,int * offset)
{
	std::size_t found = addr.find(".");
	if (found == std::string::npos)
		return false;

	std::string soffset = addr.erase(0,found+1);
	if(!soffset.length())
		return false;

	*offset = ::atoi(soffset.c_str());
	return true;
}


std::string GetModbusMCXAddr(std::string addr)
{
	int iaddr = GetModbusMCXAddrInInt(addr);
	if(!iaddr)
		return std::string("");
	std::stringstream ss;
	ss << "0x" << std::hex << iaddr;
	return ss.str();
}

Action::Result ActionReadData::start()
{
	if ( !checkEquipmentConnected() )
	{
		setAllDataState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}

	if (m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT &&
		m_readWriteRequest->sObject[0].usTypeIO != DEVIO_INPUT_OUTPUT)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Bad IO Type for input") % m_equipment.id;
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}
	std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);
	if (blocAdr == "STATISTICS")
		return startSubAction(new ActionReadStatistics(m_equipment, m_readWriteRequest), this, &ActionReadData::subActionReadStatisticsCompleted); 

	std::string EqAdr((PSZ)m_readWriteRequest->aucEquipmentAddress);
	std::string callAdr((PSZ)m_readWriteRequest->aucEquipmentCallAddress);
	if(( callAdr == "" )||( callAdr == "null" ))
		callAdr = EqAdr;
	
	std::set<unsigned int> addrs;
	addrs.clear();
	DevIOTime now = DevIOTime::now();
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
			if( addrs.find(iaddr) == addrs.end())
				addrs.insert(iaddr);
		}		
	}
	if(!addrs.size())
	{
		setAllDataState( DEVIO_BAD_CONFIG );
		return Failed;
	}
	std::stringstream ss;
	ss << "rq=0x400";
	unsigned int countAddr=0;
	for ( std::set<unsigned int>::iterator it = addrs.begin() ; it != addrs.end(); it++ )
	{
		ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << *it;
		countAddr++;
	}
	std::string prefix =  m_equipment.isHttpS() ? "https://":"http://";
	return startSubAction( new ActionHttpPost(m_equipment, prefix + callAdr + "/cgi-bin/req.cgi",m_equipment.getUser(),m_equipment.getPwd(),ss.str() ), this, &ActionReadData::subActionHttp);
}


Action::Result ActionReadData::subActionHttp(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		setAllDataState( httpStatusToDevioStatus(subAction.httpStatus()) );
		return Failed;
	}
	if(!subAction.responseValue().length() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpParameterList empty response") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	if(!ValuesDecoder(subAction.responseValue()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpParameterList bad response type") % m_equipment.id ;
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
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttp found in error elem addr:\"%s\" val:\"%s\" err:\"%s\"") % m_equipment.id % v.addr % v.val % v.err;
				m_readWriteRequest->sObject[i].usState = DEVIO_NO_OK;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) ActionReadData::subActionHttp found elem addr:\"%s\" val:\"%s\" err:\"%s\"") % m_equipment.id % v.addr % v.val % v.err;
				switch(m_readWriteRequest->sObject[i].usType)
				{
					case DEVIO_DATA_BOOL:
						{
							int offset=0;
							if(!GetModbusOffSetAddr(std::string((PSZ) m_readWriteRequest->sObject[i].aucAddress), &offset))
								m_readWriteRequest->sObject[i].sValue.b = (v.val == "0")? FALSE:TRUE;
							else
							{
								bits Bits;
								Bits.monUInt = (unsigned int) ::atoi(v.val.c_str());
								switch(offset)
								{
									case 0:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit00)? TRUE:FALSE;
										break;
									case 1:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit01)? TRUE:FALSE;
										break;
									case 2:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit02)? TRUE:FALSE;
										break;
									case 3:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit03)? TRUE:FALSE;
										break;
									case 4:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit04)? TRUE:FALSE;
										break;
									case 5:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit05)? TRUE:FALSE;
										break;
									case 6:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit06)? TRUE:FALSE;
										break;
									case 7:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit07)? TRUE:FALSE;
										break;
									case 8:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit08)? TRUE:FALSE;
										break;
									case 9:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit09)? TRUE:FALSE;
										break;
									case 10:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit10)? TRUE:FALSE;
										break;
									case 11:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit11)? TRUE:FALSE;
										break;
									case 12:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit12)? TRUE:FALSE;
										break;
									case 13:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit13)? TRUE:FALSE;
										break;
									case 14:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit14)? TRUE:FALSE;
										break;
									case 15:
										m_readWriteRequest->sObject[i].sValue.b = (Bits.Bit15)? TRUE:FALSE;
										break;
									default:
										m_readWriteRequest->sObject[i].usState = DEVIO_BAD_CONFIG;
									break;
								}
							}
						}
						break;
					case DEVIO_DATA_BYTE:
					case DEVIO_DATA_UCHAR:
					case DEVIO_DATA_CHAR:
					case DEVIO_DATA_USHORT:
					case DEVIO_DATA_SHORT:       
					case DEVIO_DATA_UINT:
					case DEVIO_DATA_INT:
					case DEVIO_DATA_ULONG:
					case DEVIO_DATA_LONG:
						m_readWriteRequest->sObject[i].sValue.i = ::atoi(v.val.c_str());
						break;
					case DEVIO_DATA_DOUBLE:
						m_readWriteRequest->sObject[i].sValue.d =  ((double) ::atoi(v.val.c_str()))/10;
						break;
					case DEVIO_DATA_FLOAT:
						m_readWriteRequest->sObject[i].sValue.f=  (float) ((double) ::atoi(v.val.c_str()))/10;
						break;
					default:
						m_readWriteRequest->sObject[i].usState = DEVIO_NOT_SUPPORTED;
						break;
				}
			}	
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttp not found elem addr:\"%s\"") % m_equipment.id % addrMCX;
			m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
		}
	}
	return Completed;
}

Action::Result ActionReadData::subActionReadStatisticsCompleted(Result subActionResult, ActionReadStatistics & subAction)
{
	return subActionResult;
}

bool ActionReadData::ValuesDecoder(std::string xmldata)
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

} }
