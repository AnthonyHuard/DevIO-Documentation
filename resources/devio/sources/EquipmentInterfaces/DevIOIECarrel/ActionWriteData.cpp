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

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "ActionWriteData.h"
#include "ActionHttp.h"

namespace DevIO { namespace CarelIE {


// class ActionWriteData

ActionWriteData::ActionWriteData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionWriteData::traceName() const
{
	return "writing data";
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

	std::string BlocAdr((PSZ)m_readWriteRequest->aucBlocAddress);

	std::stringstream ss;
	
	if(m_equipment.isV2())
	{
		ss.imbue(std::locale::classic());
		ss <<"<request>"
		   <<	"<login userName=\"" << m_equipment.getUser()<< "\" password=\"" << m_equipment.getPwd()<< "\" />"
		   <<	"<rq t=\"ST2\"  >";
				for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
				{
					std::string idVariable = BlocAdr + ":" + std::string( (PSZ)m_readWriteRequest->sObject[i].aucAddress);
				
					switch(m_readWriteRequest->sObject[i].usType)
					{
						case DEVIO_DATA_BOOL:
							ss << "<set uuid=\"" << idVariable << "\" v=\"" << ((m_readWriteRequest->sObject[i].sValue.b == FALSE)? "0.0":"1.0") << "\" />";
							break;
						case DEVIO_DATA_INT:
							ss << "<set uuid=\"" << idVariable << "\" v=\"" << m_readWriteRequest->sObject[i].sValue.i << "\" />";
							break;
						case DEVIO_DATA_DOUBLE:
							ss << "<set uuid=\"" << idVariable << "\" v=\"" << std::fixed << std::setprecision(1) << m_readWriteRequest->sObject[i].sValue.d << "\" />";
							break;
						default:
							break;
					}
				}
		 ss <<   "</rq>"
		    <<"</request>";	
		 return startSubAction( new ActionHttpPost(m_equipment, "https://"+ callAdr + "/PlantVisorPRO/servlet/MasterXML",ss.str() ), this, &ActionWriteData::subActionHttpST2);
	}
	else
	{
		ss.imbue(std::locale::classic());
		ss <<"<requests>"
		   <<	"<login userName=\"" << m_equipment.getUser()<< "\" password=\"" << m_equipment.getPwd()<< "\" />"
		   <<	"<request type=\"setParameters\" waittime=\"0\" >";
				for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
				{
					std::string idVariable( (PSZ)m_readWriteRequest->sObject[i].aucAddress);
				
					switch(m_readWriteRequest->sObject[i].usType)
					{
						case DEVIO_DATA_BOOL:
							ss << "<element idVariable=\"" << idVariable << "\" value=\"" << ((m_readWriteRequest->sObject[i].sValue.b == FALSE)? "0":"1") << "\" />";
							break;
						case DEVIO_DATA_INT:
							ss << "<element idVariable=\"" << idVariable << "\" value=\"" << m_readWriteRequest->sObject[i].sValue.i << "\" />";
							break;
						case DEVIO_DATA_DOUBLE:
							ss << "<element idVariable=\"" << idVariable << "\" value=\"" << std::fixed << std::setprecision(1) << m_readWriteRequest->sObject[i].sValue.d << "\" />";
							break;
						default:
							break;
					}
				}
		ss <<	"</request>"
		   <<"</requests>";
		return startSubAction( new ActionHttpPost(m_equipment, "https://"+ callAdr + "/PlantVisorPRO/servlet/MasterXML",ss.str() ), this, &ActionWriteData::subActionHttpSetParameters);
	}

	
}

Action::Result ActionWriteData::subActionHttpST2(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		setAllDataState( httpStatusToDevioStatus(subAction.httpStatus()) );
		return Failed;
	}
	if(!subAction.responseValue().length() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpST2 empty response") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}
	if(!ResponseST2Decoder(subAction.responseValue()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpST2 bad response type:\"%s\" t:\"%s\"") % m_equipment.id % m_response2.type % m_response2.t;
		setAllDataState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}
	
	DevIOTime now = DevIOTime::now();
	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		m_readWriteRequest->sObject[i].sTime = now;
		m_readWriteRequest->sObject[i].usState = DEVIO_OK;
		std::string idvar = std::string( (PSZ)m_readWriteRequest->aucBlocAddress) + ":" + std::string( (PSZ)m_readWriteRequest->sObject[i].aucAddress);
		iVs ii = m_response2.vs.find(idvar);
		if(ii != m_response2.vs.end())
		{	
			V v = ii->second;
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) ActionWriteData::subActionHttpST2 found uuid:\"%s\" state:\"%s\"") % m_equipment.id % v.uuid % v.state;
			if(v.state == "ok")
				m_readWriteRequest->sObject[i].usState = DEVIO_OK;
			else if(v.state == "denied")
				m_readWriteRequest->sObject[i].usState = DEVIO_ACCES_DENIED;
			else
				m_readWriteRequest->sObject[i].usState = DEVIO_NO_OK;
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData: not found id:\"%s\"") % m_equipment.id % idvar;
			m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
		}
	}
	

	return Completed;
}



Action::Result ActionWriteData::subActionHttpSetParameters(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		setAllDataState( httpStatusToDevioStatus(subAction.httpStatus()) );
		return Failed;
	}
	if(!subAction.responseValue().length() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpSetParameters empty response") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}
	if(!ResponseSetParametersDecoder(subAction.responseValue()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpSetParameters bad response type:\"%s\"") % m_equipment.id % m_response.type;
		setAllDataState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}
	if(m_response.error)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpSetParameters server return internal error") % m_equipment.id ;
		setAllDataState(DEVIO_SYSTEM_ERROR);
		return Failed;
	}
	else
	{
		DevIOTime now = DevIOTime::now();
		for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
		{
			m_readWriteRequest->sObject[i].sTime = now;
			m_readWriteRequest->sObject[i].usState = DEVIO_OK;
			std::string idvar( (PSZ)m_readWriteRequest->sObject[i].aucAddress);
			iVariables ii = m_response.Variables.find(idvar);
			if(ii != m_response.Variables.end())
			{	
				Variable v = ii->second;
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) ActionWriteData::subActionHttpSetParameters found id:\"%s\" state:\"%s\"") % m_equipment.id % v.id % v.state;
				if(v.state == "ok")
					m_readWriteRequest->sObject[i].usState = DEVIO_OK;
				else if(v.state == "waittime")
					m_readWriteRequest->sObject[i].usState = DEVIO_NO_BD_REFRESH;
				else
					m_readWriteRequest->sObject[i].usState = DEVIO_NO_OK;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionWriteData::subActionHttpSetParameters not found id:\"%s\"") % m_equipment.id % idvar;
				m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
			}
		}
	}
	

	return Completed;
}
bool ActionWriteData::ResponseST2Decoder(std::string xmldata)
{
	
	m_response2.type = "";
	m_response2.t = "";
	m_response2.vs.clear();

	std::stringstream ss;
	ss << xmldata;
	boost::property_tree::ptree pt;
	boost::property_tree::xml_parser::read_xml(ss, pt);
	m_response2.type = pt.get<std::string>("responses.response.<xmlattr>.type","");
	if(m_response2.type != "ST2")
		return false;
	m_response2.t = pt.get<std::string>("responses.response.rs.<xmlattr>.t","");
	if(m_response2.t != "ST2")
		return false;
	
	BOOST_FOREACH(boost::property_tree::ptree::value_type &v,
            pt.get_child("responses.response.rs"))
	{
		
		if(v.first == "v")
		{
			V variable;
			variable.uuid = v.second.get<std::string>("<xmlattr>.uuid","");
			variable.state = v.second.get<std::string>("<xmlattr>.state","");
			if(variable.uuid != "")
			{
				m_response2.vs.insert(Vs_Pair(variable.uuid,variable));
			}
		}			
	}
	return true;
}
bool ActionWriteData::ResponseSetParametersDecoder(std::string xmldata)
{
	
	m_response.type = "";
	m_response.error = false;
	m_response.Variables.clear();

	std::stringstream ss;
	ss << xmldata;
	boost::property_tree::ptree pt;
	boost::property_tree::xml_parser::read_xml(ss, pt);
	m_response.type = pt.get<std::string>("responses.response.<xmlattr>.type","");
	if(m_response.type != "setParameters")
		return false;
	
	BOOST_FOREACH(boost::property_tree::ptree::value_type &v,
            pt.get_child("responses.response"))
	{
		if(v.first == "error")
		{
			m_response.error = true;
			break;
		}
		else if(v.first == "variable")
		{
			Variable variable;
			variable.id = v.second.get<std::string>("<xmlattr>.id","");
			variable.state = v.second.get<std::string>("<xmlattr>.state","");
			if(variable.id != "")
			{
				m_response.Variables.insert(Variables_Pair(variable.id,variable));
			}
		}			
	}
	return true;
}

} }
