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
#include "ActionReadData.h"
#include "ActionReadStatistics.h"
#include "Equipment.h"

namespace DevIO { namespace CarelIE {


// class ActionReadData

ActionReadData::ActionReadData(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_READWRITE> readWriteRequest)
	: ActionReadWriteData( equipment, readWriteRequest )
{
}

std::string ActionReadData::traceName() const
{
	return "reading data";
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

	std::stringstream ss;
	if(m_equipment.isV2())
	{
		ss <<"<request>"
		   <<	"<login userName=\"" << m_equipment.getUser()<< "\" password=\"" << m_equipment.getPwd()<< "\" />"
		   <<	"<rq t=\"VL2\" >"
		   <<		"<dv did=\""<< blocAdr << "\" />"
		   <<   "</rq>"
		   <<"</request>";
		return startSubAction( new ActionHttpPost(m_equipment, "https://"+ callAdr + "/PlantVisorPRO/servlet/MasterXML",ss.str() ), this, &ActionReadData::subActionHttpVL2);
	}
	else
	{
		ss <<"<requests>"
		   <<	"<login userName=\"" << m_equipment.getUser()<< "\" password=\"" << m_equipment.getPwd()<< "\" />"
		   <<	"<request type=\"parametersList\" language=\"EN_en\" >"
		   <<		"<element idDevice=\""<< blocAdr << "\" idsVariable=\"";
						for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
						{
							std::string idVariable( (PSZ)m_readWriteRequest->sObject[i].aucAddress);
							ss << idVariable;
							if (i != (m_readWriteRequest->usNumberOfData-1) ) 
								ss << ",";
						}
		ss <<		"\"/>"
		   <<	"</request>"
		   <<"</requests>";
		return startSubAction( new ActionHttpPost(m_equipment, "https://"+ callAdr + "/PlantVisorPRO/servlet/MasterXML",ss.str() ), this, &ActionReadData::subActionHttpParameterList);
	}

	
}

Action::Result ActionReadData::subActionHttpVL2(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		setAllDataState( httpStatusToDevioStatus(subAction.httpStatus()) );
		return Failed;
	}
	if(!subAction.responseValue().length() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpVL2 empty response") % m_equipment.id;
		setAllDataState(DEVIO_NO_OK);
		return Failed;
	}

	if(!VL2Decoder(subAction.responseValue()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpVL2 bad response type:\"%s\" t:\"%s\"") % m_equipment.id % m_response2.type % m_response2.t;
		setAllDataState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}
	std::string blocAdr((PSZ)m_readWriteRequest->aucBlocAddress);
	iDevices id = m_response2.devices.find(blocAdr);
	if(id == m_response2.devices.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpVL2 not found device:\"%s\"") % m_equipment.id % blocAdr;
		setAllDataState(DEVIO_BAD_OBJECT);
		return Failed;
	}
	dv device = id->second;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) ActionReadData::subActionHttpVL2 found dv did=\"%s\" st=:\"%s\" en\"%s\"") % m_equipment.id % device.did % device.st % device.en;
	DevIOTime now = DevIOTime::now();
	for(int i=0;i < m_readWriteRequest->usNumberOfData;i++)
	{
		m_readWriteRequest->sObject[i].sTime = now;
		m_readWriteRequest->sObject[i].usState = DEVIO_OK;
		std::string idvar = blocAdr + ":" + std::string( (PSZ)m_readWriteRequest->sObject[i].aucAddress);
		iVrs iv = m_response2.vrs.find(idvar);
		if(iv != m_response2.vrs.end())
		{
			vr v = iv->second;
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) ActionReadData::subActionHttpVL2: found vr uuid:\"%s\" v=\"%s\"") % m_equipment.id % v.uuid % v.v;
			if( m_readWriteRequest->sObject[i].usType == DEVIO_DATA_DOUBLE)
				m_readWriteRequest->sObject[i].sValue.d = ::atof(v.v.c_str());
			else if(m_readWriteRequest->sObject[i].usType == DEVIO_DATA_INT)
				m_readWriteRequest->sObject[i].sValue.i = ::atoi(v.v.c_str());
			else if(m_readWriteRequest->sObject[i].usType == DEVIO_DATA_BOOL)
				m_readWriteRequest->sObject[i].sValue.b = (v.v == "0.0")? FALSE:TRUE;
			else
				m_readWriteRequest->sObject[i].usState = DEVIO_NOT_SUPPORTED;	
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpVL2 not found uuid:\"%s\"") % m_equipment.id % idvar;
			m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
		}
	}
	return Completed;
}

Action::Result ActionReadData::subActionHttpParameterList(Result subActionResult, ActionHttp & subAction)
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

	if(!ParametersDecoder(subAction.responseValue()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpParameterList bad response type:\"%s\"") % m_equipment.id % m_response.type;
		setAllDataState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}
	if(m_response.iddevice != std::string((PSZ)m_readWriteRequest->aucBlocAddress))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpParameterList bad iddevice:\"%s\"") % m_equipment.id % m_response.iddevice;
		setAllDataState(DEVIO_BAD_OBJECT);
		return Failed;
	}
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
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) ActionReadData::subActionHttpParameterList found id:\"%s\" name:\"%s\" value:\"%s\"") % m_equipment.id % v.idvar % v.name % v.value;
			if( m_readWriteRequest->sObject[i].usType == DEVIO_DATA_DOUBLE)
			{
				m_readWriteRequest->sObject[i].sValue.d = ::atof(v.value.c_str());
			}
			else if(( v.type == "1")||(v.type == "4"))
			{
				if(m_readWriteRequest->sObject[i].usType == DEVIO_DATA_BOOL)
					m_readWriteRequest->sObject[i].sValue.b = (v.value == "1.0")? TRUE:FALSE;
				else 
					m_readWriteRequest->sObject[i].usState = DEVIO_BAD_CONFIG;
			}
			else if( v.type == "3")
			{
				if(m_readWriteRequest->sObject[i].usType == DEVIO_DATA_INT)
					m_readWriteRequest->sObject[i].sValue.i = ::atoi(v.value.c_str());
				else 
					m_readWriteRequest->sObject[i].usState = DEVIO_BAD_CONFIG;
			}
			else
				m_readWriteRequest->sObject[i].usState = DEVIO_NOT_SUPPORTED;	
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionReadData::subActionHttpParameterList not found id:\"%s\"") % m_equipment.id % idvar;
			m_readWriteRequest->sObject[i].usState = DEVIO_NOT_FOUND;
		}
	}

	return Completed;
}

Action::Result ActionReadData::subActionReadStatisticsCompleted(Result subActionResult, ActionReadStatistics & subAction)
{
	return subActionResult;
}

bool ActionReadData::ParametersDecoder(std::string xmldata)
{
	m_response.deviceName = "";
	m_response.iddevice = "";
	m_response.type = "";
	m_response.Variables.clear();

	std::stringstream ss;
	ss << xmldata;
	boost::property_tree::ptree pt;
	boost::property_tree::xml_parser::read_xml(ss, pt);
	m_response.type = pt.get<std::string>("responses.response.<xmlattr>.type","");
	if(m_response.type != "parametersList")
		return false;
	m_response.deviceName = pt.get<std::string>("responses.response.device.<xmlattr>.name","");
	m_response.iddevice = pt.get<std::string>("responses.response.device.<xmlattr>.iddevice","");
	if(m_response.iddevice == "")
		return false;

	BOOST_FOREACH(boost::property_tree::ptree::value_type &v,
            pt.get_child("responses.response.device"))
	{
		if(v.first == "variable")
		{
			Variable variable;
			variable.name = v.second.get<std::string>("<xmlattr>.name","");
			variable.value = v.second.get<std::string>("<xmlattr>.value","");
			variable.type = v.second.get<std::string>("<xmlattr>.type","");
			variable.idvar = v.second.get<std::string>("<xmlattr>.idvar","");
			variable.islogic = v.second.get<std::string>("<xmlattr>.islogic","");
			variable.readwrite = v.second.get<std::string>("<xmlattr>.readwrite","");
			variable.minvalue = v.second.get<std::string>("<xmlattr>.minvalue","");
			variable.maxvalue = v.second.get<std::string>("<xmlattr>.maxvalue","");
			variable.shortdescr = v.second.get<std::string>("<xmlattr>.shortdescr","");
			variable.longdescr = v.second.get<std::string>("<xmlattr>.longdescr","");
			if(variable.idvar != "")
			{
				m_response.Variables.insert(Variables_Pair(variable.idvar,variable));
			}
		}			
	}
	return true;
}

bool ActionReadData::VL2Decoder(std::string xmldata)
{
	
	m_response2.type = "";
	m_response2.t = "";
	m_response2.devices.clear();

	std::stringstream ss;
	ss << xmldata;
	boost::property_tree::ptree pt;
	boost::property_tree::xml_parser::read_xml(ss, pt);
	m_response2.type = pt.get<std::string>("responses.response.<xmlattr>.type","");
	if(m_response2.type != "VL2")
		return false;

	m_response2.t = pt.get<std::string>("responses.response.rs.<xmlattr>.t","");
	if(m_response2.t != "VL2")
		return false;
	
	BOOST_FOREACH(boost::property_tree::ptree::value_type &v,
            pt.get_child("responses.response.rs"))
	{
		if(v.first == "dv")
		{
			dv device ;
			device.did = v.second.get<std::string>("<xmlattr>.did","");
			device.st = v.second.get<std::string>("<xmlattr>.st","");
			device.en = v.second.get<std::string>("<xmlattr>.en","");		
			if(device.did  != "")
			{
				BOOST_FOREACH(	boost::property_tree::ptree::value_type &v2,
								v.second.get_child(""))
				{
					if(v2.first == "vr")
					{
						vr variable;
						variable.uuid = v2.second.get<std::string>("<xmlattr>.uuid","");
						variable.v = v2.second.get<std::string>("<xmlattr>.v","");
						if(variable.uuid != "")
						{
							m_response2.vrs.insert(Vrs_Pair(variable.uuid,variable));
						}
					}
				}
				m_response2.devices.insert(Devices_Pair(device.did,device));
			}
		}			
	}
	return true;
}

} }
