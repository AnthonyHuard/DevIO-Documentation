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
#include "ActionSaveVS.h"
#include "Equipment.h"
#include "Interface.h"
#include <fstream>

namespace DevIO { namespace CarelIE {

// class ActionReadPlannings

ActionSaveVS::ActionSaveVS(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWritePlannings( equipment, fileRequest )
	, m_planningFileName( (PCSTR) fileRequest->sFile.aucDirFileSource )
	, m_planningParameter( (PCSTR) fileRequest->aucFileParameters)
{	 
}

std::string ActionSaveVS::traceName() const
{
	return "writing Plannings";
}

bool ActionSaveVS::QueryEncoder()
{

	m_query.scheduler.ver = std::string((PSZ) m_fileOrder.get()->achType);

	PDEVIO_TIME_ZONE_PLANNING pPlanning = m_fileOrder.get()->pFirstPlanning;
	while(pPlanning != NULL)
	{
		std::string address = std::string((PSZ) pPlanning->achAddress);
		const boost::regex itemInfoFilter("([0-9]+)_([0-9]+)");
		boost::smatch what;
		if ( boost::regex_search(address, what, itemInfoFilter ) )
		{
			bool newCat=false;
			std::string catId = what[1].str();
			std::string grpId = what[2].str();
			iCategoryNodes iCat = m_query.scheduler.categorys.find(catId);
			cat category;
			if(iCat != m_query.scheduler.categorys.end())
				category = iCat->second;
			else
				newCat = true;
			iGroupNodes iGrp = category.groups.find(grpId);
			if(iGrp != category.groups.end())
				return false;
			grp group;
			group.id = grpId;
			std::string OffPeriodValue= std::string(pPlanning->achOffPeriodValue);
			if(OffPeriodValue == "Disable")
				group.e = "0";
			else
				group.e = "1";
			group.tp = std::string(pPlanning->achUnit);
			PDEVIO_TIME_ZONE_DAY pDay = pPlanning->pFirstDay;
			while(pDay != NULL)
			{
				sc schedule;
				schedule.tp = "s";
				switch(pDay->eIDDay)
				{
					case DEVIO_TIME_ZONE_ID_DAY_MONDAY:
						schedule.d = "1";
						break;
					case DEVIO_TIME_ZONE_ID_DAY_TUESDAY:
						schedule.d = "2";
						break;
					case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY:
						schedule.d = "3";
						break;
					case DEVIO_TIME_ZONE_ID_DAY_THURSDAY:
						schedule.d = "4";
						break;
					case DEVIO_TIME_ZONE_ID_DAY_FRIDAY:
						schedule.d = "5";
						break;
					case DEVIO_TIME_ZONE_ID_DAY_SATURDAY:
						schedule.d = "6";
						break;
					case DEVIO_TIME_ZONE_ID_DAY_SUNDAY:
						schedule.d = "7";
						break;
					default:
						return false;
						break;
				}
				bool havePeriod = false;
				PDEVIO_TIME_ZONE_TIME_PERIOD pPeriod = pDay->pFirstTimePeriod;
				while(pPeriod != NULL)
				{
					if(pPeriod->usStartHour != 0 || pPeriod->usStartMinute != 0 || pPeriod->usStopHour != 0 || pPeriod->usStopMinute != 0 )
					{
						i interval;
						std::ostringstream oss0,oss1;
						oss0 << pPeriod->usStartHour << ':' << pPeriod->usStartMinute;
						oss1 << pPeriod->usStopHour << ':' << pPeriod->usStopMinute;
						interval.s0 = oss0.str(); 
						interval.s1 = oss1.str(); 
						if(group.tp != "d")
							interval.a = std::string(pPeriod->achInPeriodValue);
						schedule.intervals.push(interval);
						havePeriod = true;
					}
					pPeriod = pPeriod->pNextTimePeriod;
				}
				if(havePeriod)
					group.scheduleWeek.push(schedule);
				pDay = pDay->pNextDay;
			}
			PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = pPlanning->pFirstExceptionPeriod;
			while(pExceptionPeriod != NULL)
			{
				sc schedule;
				schedule.tp = "e";
				std::ostringstream osd,osm,osy;
				osd << pExceptionPeriod->usStartDay;
				osm << pExceptionPeriod->usStartMonth;
				schedule.d = osd.str();
				schedule.m = osm.str();
				struct tm*				psTime;
				time_t now;
				time( &now );
				psTime = localtime( &now );
				osy << ( psTime->tm_year + 1900);
				schedule.y = osy.str();
				if(pExceptionPeriod->bActive)
					schedule.e = "1";
				else
					schedule.e = "0";
				schedule.r = "r";
				bool havePeriod = false;
				if(pExceptionPeriod->pFirstDay != NULL)
				{
					PDEVIO_TIME_ZONE_TIME_PERIOD pPeriod = pExceptionPeriod->pFirstDay->pFirstTimePeriod;
					while(pPeriod != NULL)
					{
						if(pPeriod->usStartHour != 0 || pPeriod->usStartMinute != 0 || pPeriod->usStopHour != 0 || pPeriod->usStopMinute != 0 )
						{
							i interval;
							std::ostringstream oss0,oss1;
							oss0 << pPeriod->usStartHour << ':' << pPeriod->usStartMinute;
							oss1 << pPeriod->usStopHour << ':' << pPeriod->usStopMinute;
							interval.s0 = oss0.str(); 
							interval.s1 = oss1.str(); 
							if(group.tp != "d")
								interval.a = std::string(pPeriod->achInPeriodValue);
							schedule.intervals.push(interval);
							havePeriod = true;
						}
						pPeriod = pPeriod->pNextTimePeriod;
					}
				}
				if(havePeriod)
					group.exceptionSchedule.push(schedule);

				pExceptionPeriod = pExceptionPeriod->pNextExceptionPeriod;
			}
			category.groups.insert(GroupNodes_Pair(grpId,group));
			if(!newCat)
				m_query.scheduler.categorys.erase(catId);
			category.id = catId;
			m_query.scheduler.categorys.insert(CategoryNodes_Pair(catId,category));
		}
		else
		{
			return false;
		}
		pPlanning = pPlanning->pNextPlanning;
	}
	return true;
}

Action::Result ActionSaveVS::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}
	unsigned short usError = DevIOTimeZoneReadFile(m_planningFileName.c_str(), &m_fileOrder.put(), FALSE);

	if ( usError != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't read planning file \"%s\"")
			% m_equipment.id
			% m_planningFileName;
		setState( DEVIO_ERROR_OPEN );
		return Failed;
	}
	
	std::string EqAdr((PSZ)m_fileRequest->aucEquipmentAddress);
	std::string callAdr((PSZ)m_fileRequest->aucEquipmentCallAddress);
	if(( callAdr == "" )||( callAdr == "null" ))
		callAdr = EqAdr;

	if(!QueryEncoder())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't encode saveVS file with this file \"%s\"")
			% m_equipment.id
			% m_planningFileName;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}

	iCategoryNodes iCat;
	std::stringstream ss;
	ss  <<"<request>"
		<<	"<login userName=\"" << m_equipment.getUser()<< "\" password=\"" << m_equipment.getPwd()<< "\" />"
		<<	"<rq type=\"saveVS\">"
		<<		"<scheduler ver=\"" << m_query.scheduler.ver << "\">";
	for(iCat = m_query.scheduler.categorys.begin(); iCat != m_query.scheduler.categorys.end(); iCat++ )
	{
		iGroupNodes iGrp;
		ss <<		"<cat id=\"" << iCat->second.id << "\">";
		for(iGrp = iCat->second.groups.begin(); iGrp != iCat->second.groups.end() ; iGrp++)
		{
			ss <<		"<grp id=\"" << iGrp->second.id << "\" e=\"" << iGrp->second.e << "\" tp=\"" << iGrp->second.tp << "\">";
			while(!iGrp->second.scheduleWeek.empty())
			{
				sc schedule = iGrp->second.scheduleWeek.front();
				ss <<		"<sc d=\"" << schedule.d << "\" tp=\"" << schedule.tp << "\" f=\"n\">";
				while(!schedule.intervals.empty())
				{
					i interval = schedule.intervals.front();
					ss <<		"<i s0=\"" << interval.s0 << "\" s1=\"" << interval.s1;
					if(iGrp->second.tp != "d")
						ss << "\" a=\"" << interval.a << "\"/>";
					else
						ss << "\"/>";
					schedule.intervals.pop();
				}
				ss <<		"</sc>";
				iGrp->second.scheduleWeek.pop();
			}
			while(!iGrp->second.exceptionSchedule.empty())
			{
				sc schedule = iGrp->second.exceptionSchedule.front();
				ss <<		"<sc d=\"" << schedule.d << "\" e=\"" << schedule.e << "\" r=\"" << schedule.r
					<<				"\" tp=\"" << schedule.tp << "\" m=\"" << schedule.m << "\" y=\"" << schedule.y << "\" f=\"n\">";
				while(!schedule.intervals.empty())
				{
					i interval = schedule.intervals.front();
					ss <<		"<i s0=\"" << interval.s0 << "\" s1=\"" << interval.s1;
					if(iGrp->second.tp != "d")
						ss << "\" a=\"" << interval.a << "\"/>";
					else
						ss << "\"/>";
					schedule.intervals.pop();
				}
				ss <<		"</sc>";
				iGrp->second.exceptionSchedule.pop();
			}
			ss <<		"</grp>";
		}
		ss <<		"</cat>";
	}
	ss	<<		"</scheduler>"    
		<<  "</rq>"
		<<"</request>";
	return startSubAction( new ActionHttpPost(m_equipment, "https://"+ callAdr + "/PlantVisorPRO/servlet/MasterXML",ss.str() ), this, &ActionSaveVS::subActionHttp);
}

Action::Result ActionSaveVS::subActionHttp(Result subActionResult, ActionHttp & subAction)
{
	if( subActionResult == Failed  || subAction.httpStatus() != 200 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionSaveVS::subActionHttp HTTP Fail") % m_equipment.id;
		setState( httpStatusToDevioStatus(subAction.httpStatus()) );
		return Failed;
	}
	if(!subAction.responseValue().length() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionSaveVS::subActionHttp empty response") % m_equipment.id;
		setState(DEVIO_NO_OK);
		return Failed;
	}
	if(!ValuesDecoder(subAction.responseValue()))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionSaveVS::subActionHttp bad response type") % m_equipment.id ;
		setState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}
	if(m_response.scheduler.state == "OK") 
		setState(DEVIO_OK);
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionSaveVS::subActionHttp response: state=%s err=%s ") % m_equipment.id % m_response.scheduler.state % m_response.scheduler.err;
		setState(DEVIO_BAD_CONFIG);
	}
	return Completed;
}

bool ActionSaveVS::ValuesDecoder(std::string xmldata)
{
	
	std::stringstream ss;
	ss << xmldata;
	boost::property_tree::ptree pt;
	boost::property_tree::xml_parser::read_xml(ss, pt);
	m_response.type = pt.get<std::string>("responses.response.<xmlattr>.type","");
	if(m_response.type != "saveVS")
		return false;

	m_response.scheduler.ver = pt.get<std::string>("responses.response.scheduler.<xmlattr>.ver","");
	m_response.scheduler.state = pt.get<std::string>("responses.response.scheduler.<xmlattr>.state","");
	if(m_response.scheduler.state == "KO")
		m_response.scheduler.err = pt.get<std::string>("responses.response.scheduler.<xmlattr>.err","");
	
	return true;
}

}}