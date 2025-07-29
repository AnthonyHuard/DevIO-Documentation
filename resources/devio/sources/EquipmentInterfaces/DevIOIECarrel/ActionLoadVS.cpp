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
#include "ActionLoadVS.h"
#include "Equipment.h"
#include "Interface.h"
#include <fstream>

namespace DevIO { namespace CarelIE {

// class ActionReadPlannings

ActionLoadVS::ActionLoadVS(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWritePlannings( equipment, fileRequest )
	, m_planningFileName( (PCSTR) fileRequest->sFile.aucDirFileSource )
	, m_planningParameter( (PCSTR) fileRequest->aucFileParameters)
{	 
}

std::string ActionLoadVS::traceName() const
{
	return "reading Plannings";
}

Action::Result ActionLoadVS::start()
{
	if ( !checkEquipmentConnected() )
	{
		setState( DEVIO_EQUIPMENT_DISCONNECTION );
		return Failed;
	}
	unsigned short usError = DevIOTimeZoneReadFile(m_planningFileName.c_str(), &m_fileOrder.put(), TRUE);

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

	std::stringstream ss;
	ss <<"<request>"
		<<	"<login userName=\"" << m_equipment.getUser()<< "\" password=\"" << m_equipment.getPwd()<< "\" />"
		<<	"<rq type=\"loadVS\"/>"
		<<"</request>";
	return startSubAction( new ActionHttpPost(m_equipment, "https://"+ callAdr + "/PlantVisorPRO/servlet/MasterXML",ss.str() ), this, &ActionLoadVS::subActionHttp);
}

Action::Result ActionLoadVS::subActionHttp(Result subActionResult, ActionHttp & subAction)
{
	std::string simul="";
	std::string file = Interface::global().dataBasePath() + "\\simulResponse.xml";
	std::ifstream is (file.c_str(),std::ifstream::binary | std::ifstream::in);
	if (is) {
		// get length of file:
		is.seekg (0, is.end);
		int length = is.tellg();
		is.seekg (0, is.beg);
		char * buffer = new char [length+1];
		// read data as a block:
		memset(buffer,0,length+1);
		is.read (buffer,length);

		if (is)
		  DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s) ActionLoadVS::subActionHttp reading simulResponse.xml") % m_equipment.id;
		else
		  DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionLoadVS::subActionHttp Error in reading simulResponse.xml") % m_equipment.id;
		is.close();		
		// ...buffer contains the entire file...
		simul = std::string(buffer);
		delete[] buffer;
	}
	if(simul != "")
	{
		if(!ValuesDecoder(simul))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionLoadVS::subActionHttp bad response type") % m_equipment.id ;
			setState(DEVIO_BAD_PARAMETERS);
			return Failed;
		}
	}
	else
	{
		if( subActionResult == Failed  || subAction.httpStatus() != 200 )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionLoadVS::subActionHttp HTTP Fail") % m_equipment.id;
			setState( httpStatusToDevioStatus(subAction.httpStatus()) );
			return Failed;
		}
		if(!subAction.responseValue().length() )
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionLoadVS::subActionHttp empty response") % m_equipment.id;
			setState(DEVIO_NO_OK);
			return Failed;
		}
		if(!ValuesDecoder(subAction.responseValue()))
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) ActionLoadVS::subActionHttp bad response type") % m_equipment.id ;
			setState(DEVIO_BAD_PARAMETERS);
			return Failed;
		}
	}
	while(m_response.scheduler.categorys.size())
	{
		cat category = m_response.scheduler.categorys.front();
		while(category.groups.size())
		{
			grp group = category.groups.front();
			DevIO::kit::TimeZone::PlanningAutoPtr planningPtr(DevIOTimeZoneAllocPlanning());
			strcpy((PSZ)planningPtr->achAddress,(category.id+"_"+group.id).c_str());
			strcpy((PSZ)planningPtr->achIDPlanning,(category.name+"_"+group.name).c_str());
			strcpy((PSZ)planningPtr->achName,(category.name+"_"+group.name).c_str());
			if(group.e == "1")
				strcpy((PSZ)planningPtr->achOffPeriodValue,"Enable");
			else
				strcpy((PSZ)planningPtr->achOffPeriodValue,"Disable");
			strcpy((PSZ)planningPtr->achUnit,group.tp.c_str());
			for(int d=1;d<8;d++)
			{
				std::stringstream ssd;
				ssd << d;
				DevIO::kit::TimeZone::DayAutoPtr wdayPtr;
				wdayPtr.put() = DevIOTimeZoneAllocDay();
				if(d == 1)
					wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_MONDAY;
				else if(d == 2)
					wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_TUESDAY;
				else if(d == 3)
					wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY;
				else if(d == 4)
					wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_THURSDAY;
				else if(d == 5)
					wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_FRIDAY;
				else if(d == 6)
					wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SATURDAY;
				else if(d == 7)
					wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;
				iScheduleNodes it = group.scheduleWeek.find(ssd.str());
				int period=1;
				if(it != group.scheduleWeek.end())
				{
					sc schedule = it->second;
					while(schedule.intervals.size())
					{
						std::stringstream ssp;
						ssp << period;
						i interval = schedule.intervals.front();
						DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod(DevIOTimeZoneAllocTimePeriod());
						strcpy((PSZ)timePeriod->achIDTimePeriod,ssp.str().c_str());
						strcpy((PSZ)timePeriod->achName,("Period"+ssp.str()).c_str());
						if(group.tp != "d")
							strcpy((PSZ)timePeriod->achInPeriodValue,interval.a.c_str());
						timePeriod->usStartHour = atoi(interval.s0.c_str());
						std::size_t posMinute = interval.s0.find(":"); 
						if(posMinute!=std::string::npos)
							timePeriod->usStartMinute = atoi(interval.s0.substr(posMinute+1).c_str());
						timePeriod->usStopHour = atoi(interval.s1.c_str());
						posMinute = interval.s1.find(":"); 
						if(posMinute!=std::string::npos)
							timePeriod->usStopMinute = atoi(interval.s1.substr(posMinute+1).c_str());
						schedule.intervals.pop();
						DevIOTimeZoneAddDayTimePeriod(wdayPtr.get(), timePeriod.release());
						period++;
					}
				}
				while(wdayPtr.get()->usNbTimePeriods < 5)
				{
					std::stringstream ssp;
					ssp << period;
					DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod(DevIOTimeZoneAllocTimePeriod());
					strcpy((PSZ)timePeriod->achIDTimePeriod,ssp.str().c_str());
					strcpy((PSZ)timePeriod->achName,("Reserve"+ssp.str()).c_str());
					timePeriod->usStartHour = timePeriod->usStartHour = timePeriod->usStartMinute = timePeriod->usStopMinute = 0;
					if(group.tp != "d")
						strcpy((PSZ)timePeriod->achInPeriodValue,"1");
					DevIOTimeZoneAddDayTimePeriod(wdayPtr.get(), timePeriod.release());
					period++;
				}
				DevIOTimeZoneAddPlanningDay(planningPtr.get(), wdayPtr.release());
			}
			int e=1;
			while(group.exceptionSchedule.size())
			{
				std::stringstream sse;
				sse << e;
				sc schedule = group.exceptionSchedule.front();
				DevIO::kit::TimeZone::ExceptionPeriodAutoPtr ExceptionPeriodPtr(DevIOTimeZoneAllocExceptionPeriod());
				strcpy((PSZ)ExceptionPeriodPtr->achIDExceptionPeriod,sse.str().c_str());
				strcpy((PSZ)ExceptionPeriodPtr->achName,("Exception"+sse.str()).c_str());
				if(schedule.e == "1")
					ExceptionPeriodPtr->bActive = TRUE;
				else
					ExceptionPeriodPtr->bActive = FALSE;
				ExceptionPeriodPtr->usStartDay = ExceptionPeriodPtr->usStopDay = atoi(schedule.d.c_str());
				ExceptionPeriodPtr->usStartMonth = ExceptionPeriodPtr->usStopMonth = atoi(schedule.m.c_str());
				ExceptionPeriodPtr->usStartHour = 0;
				ExceptionPeriodPtr->usStartMinute = 0;
				ExceptionPeriodPtr->usStopHour = 23;
				ExceptionPeriodPtr->usStopMinute = 59;

				DevIO::kit::TimeZone::DayAutoPtr wdayPtr;
				wdayPtr.put() = DevIOTimeZoneAllocDay();
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
				int period=1;
				while(schedule.intervals.size())
				{
					std::stringstream ssp;
					ssp << period;
					i interval = schedule.intervals.front();
					DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod(DevIOTimeZoneAllocTimePeriod());
					strcpy((PSZ)timePeriod->achIDTimePeriod,ssp.str().c_str());
					strcpy((PSZ)timePeriod->achName,("Period"+ssp.str()).c_str());
					if(group.tp != "d")
						strcpy((PSZ)timePeriod->achInPeriodValue,interval.a.c_str());
					timePeriod->usStartHour = atoi(interval.s0.c_str());
					std::size_t posMinute = interval.s0.find(":"); 
					if(posMinute!=std::string::npos)
						timePeriod->usStartMinute = atoi(interval.s0.substr(posMinute+1).c_str());
					timePeriod->usStopHour = atoi(interval.s1.c_str());
					posMinute = interval.s1.find(":"); 
					if(posMinute!=std::string::npos)
						timePeriod->usStopMinute = atoi(interval.s1.substr(posMinute+1).c_str());
					schedule.intervals.pop();
					DevIOTimeZoneAddDayTimePeriod(wdayPtr.get(), timePeriod.release());
					period++;
				}
				while(wdayPtr.get()->usNbTimePeriods < 5)
				{
					std::stringstream ssp;
					ssp << period;
					DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod(DevIOTimeZoneAllocTimePeriod());
					strcpy((PSZ)timePeriod->achIDTimePeriod,ssp.str().c_str());
					strcpy((PSZ)timePeriod->achName,("Reserve"+ssp.str()).c_str());
					timePeriod->usStartHour = timePeriod->usStartHour = timePeriod->usStartMinute = timePeriod->usStopMinute = 0;
					if(group.tp != "d")
						strcpy((PSZ)timePeriod->achInPeriodValue,"1");
					DevIOTimeZoneAddDayTimePeriod(wdayPtr.get(), timePeriod.release());
					period++;
				}
				DevIOTimeZoneAddExceptionPeriodDay(ExceptionPeriodPtr.get(), wdayPtr.release());
				DevIOTimeZoneAddExceptionPeriod(planningPtr.get(),ExceptionPeriodPtr.release());
				group.exceptionSchedule.pop();
				e++;
			}
			DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtr.release());
			category.groups.pop();
		}
		m_response.scheduler.categorys.pop();
		if(m_response.scheduler.ver != "")
			strcpy((PSZ)m_fileOrder->achType, m_response.scheduler.ver.c_str());
	}
	// ecrire le resultat final dans le fichier
	unsigned short usError = DevIOTimeZoneWriteFile(m_planningFileName.c_str(), m_fileOrder.get());

	if (usError != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't write file %s")
			% m_equipment.id
			% m_planningFileName;
		setState(DEVIO_BAD_OBJECT);
		return Failed;
	}
	setState(DEVIO_OK);
	return Completed;

}

bool ActionLoadVS::ValuesDecoder(std::string xmldata)
{
	
	std::stringstream ss;
	ss << xmldata;
	boost::property_tree::ptree pt;
	boost::property_tree::xml_parser::read_xml(ss, pt);
	m_response.type = pt.get<std::string>("responses.response.<xmlattr>.type","");
	if(m_response.type != "loadVS")
		return false;

	m_response.scheduler.ver = pt.get<std::string>("responses.response.scheduler.<xmlattr>.ver","");
	
	BOOST_FOREACH(boost::property_tree::ptree::value_type &v,
            pt.get_child("responses.response.scheduler"))
	{
		if(v.first == "cat")
		{
			cat category;
			category.id = v.second.get<std::string>("<xmlattr>.id","");
			category.icon = v.second.get<std::string>("<xmlattr>.icon","");
			category.name = v.second.get<std::string>("<xmlattr>.name","");
			if(category.id  != "")
			{
				BOOST_FOREACH(	boost::property_tree::ptree::value_type &v2,
									v.second.get_child(""))
				{
					if(v2.first == "grp")
					{
						grp group;
						group.id = v2.second.get<std::string>("<xmlattr>.id","");
						group.e = v2.second.get<std::string>("<xmlattr>.e","");
						group.tp = v2.second.get<std::string>("<xmlattr>.tp","");
						group.name = v2.second.get<std::string>("<xmlattr>.name","");
						BOOST_FOREACH(	boost::property_tree::ptree::value_type &v3,
									v2.second.get_child(""))
						{
							if(v3.first == "sc")
							{
								sc schedule;
								schedule.d = v3.second.get<std::string>("<xmlattr>.d","");
								schedule.tp = v3.second.get<std::string>("<xmlattr>.tp","");
								schedule.e = v3.second.get<std::string>("<xmlattr>.e","");
								schedule.r = v3.second.get<std::string>("<xmlattr>.r","");
								schedule.m = v3.second.get<std::string>("<xmlattr>.m","");
								schedule.y = v3.second.get<std::string>("<xmlattr>.y","");
								BOOST_FOREACH(	boost::property_tree::ptree::value_type &v4,
									v3.second.get_child(""))
								{
									if(v4.first == "i")
									{
										i interval;
										interval.s0 = v4.second.get<std::string>("<xmlattr>.s0","");
										interval.s1 = v4.second.get<std::string>("<xmlattr>.s1","");
										interval.a = v4.second.get<std::string>("<xmlattr>.a","");
										if((interval.s0 != "")&&(interval.s1 != ""))
											schedule.intervals.push(interval);
									}
								}
								if((schedule.tp == "s")&&(schedule.d != ""))
								{
									group.scheduleWeek.insert(ScheduleNodes_Pair(schedule.d,schedule));
								}
								else if(schedule.tp == "e")
								{
									group.exceptionSchedule.push(schedule);
								}
							}
						}
						if(group.id != "")
						{
							category.groups.push(group);
						}
					}
				}
				m_response.scheduler.categorys.push(category);
			}
		}			
	}
	return true;
}

}}