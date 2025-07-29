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
#include "ActionReadSchedule.h"
#include "ActionReadHolidays.h"
#include "ActionReadStoreSchedule.h"
#include "ActionReadLighting.h"
#include "Equipment.h"

namespace DevIO { namespace AK255IE {


// class ActionWritePlanning

ActionWritePlanning::ActionWritePlanning(Equipment & equipment, const char * planningFileName, const std::string& adrInfos)
	: Action( equipment)
	, m_planningFileName(planningFileName)
	, m_adrInfos(adrInfos)
	, m_status(DEVIO_OK)
{
}

USHORT ActionWritePlanning::status() const
{
	return m_status;
}

Action::Result ActionWritePlanning::start()
{
	if ( !checkEquipmentConnected() )
	{
		return Failed;
	}

	m_status = DevIOTimeZoneReadFile(m_planningFileName.c_str(), &m_fileOrder.put(), FALSE);

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Le fichier :  %s") % m_planningFileName;

	if (m_status != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't read file %s")
			% m_equipment.id
			% m_planningFileName;
		return Failed;
	}

	if (!ParseAllPlanning())
		return Failed;

	if (m_vHolidays.size())
	{
		return startSubAction(new ActionWriteHoliday(m_equipment, m_vHolidays), this, &ActionWritePlanning::subActionWriteHolidaysCompleted);
	}
	else if (m_schedules.size())
	{
		return startSubAction(new ActionWriteSchedule(m_equipment, m_schedules), this, &ActionWritePlanning::subActionWriteScheduleCompleted);
	}
	else if (m_vScheduleLightInfos.size())
	{
		return startSubAction(new ActionWriteLightingZone(m_equipment, m_vScheduleLightInfos), this, &ActionWritePlanning::subActionWeadLightingZoneCompleted);
	}

	return Failed;
}

std::string ActionWritePlanning::traceName() const
{
	return "writing Planning";
}

Action::Result  ActionWritePlanning::subActionWriteHolidaysCompleted(Result subActionResult, ActionWriteHoliday & subAction)
{
	if (subActionResult == Failed)
	{
		return Failed;
	}

	if(m_schedules.size())
	{
		return startSubAction(new ActionWriteSchedule(m_equipment, m_schedules), this, &ActionWritePlanning::subActionWriteScheduleCompleted);
	}
	else if(m_vScheduleLightInfos.size() )
	{
		return startSubAction(new ActionWriteLightingZone(m_equipment, m_vScheduleLightInfos), this, &ActionWritePlanning::subActionWeadLightingZoneCompleted);
	}

	return Completed;
}
Action::Result  ActionWritePlanning::subActionWriteScheduleCompleted(Result subActionResult, ActionWriteSchedule & subAction)
{
	if (subActionResult == Failed)
	{
		return Failed;
	}

	if (m_vScheduleLightInfos.size())
	{
		return startSubAction(new ActionWriteLightingZone(m_equipment, m_vScheduleLightInfos), this, &ActionWritePlanning::subActionWeadLightingZoneCompleted);
	}

	return Completed;
}

Action::Result  ActionWritePlanning::subActionWeadLightingZoneCompleted(Result subActionResult, ActionWriteLightingZone & subAction)
{
	if (subActionResult == Failed)
	{
		return Failed;
	}

	return Completed;
}

bool ActionWritePlanning::ParseAllPlanning()
{
	PDEVIO_TIME_ZONE_PLANNING planning = m_fileOrder->pFirstPlanning;

	while (planning)
	{
		std::string planningID(planning->achIDPlanning);

		/*if (boost::algorithm::icontains(planningID, DEFAULT_NAME_STORE_SCHEDULE)) // pas d'écriture des plannings d'ouverture du magasin
		{
			if (!parseStorePlanning(planning))
				return false;
		}*/
		if (boost::algorithm::icontains(planningID, DEFAULT_NAME_HOLIDAY))
		{
			if (!parseHolidayPlanning(planning))
				return false;
		}
		else if (boost::algorithm::icontains(planningID, DEFAULT_NAME_SCHEDULE))
		{
			if (!parseSchedulePlanning(planning))
				return false;
		}
		else if (boost::algorithm::icontains(planningID, DEFAULT_NAME_LIGHT_SCHEDULE))
		{
			if (!parseLightZonePlanning(planning))
				return false;
		}

		planning = planning->pNextPlanning;
	}

	return true;
}

bool ActionWritePlanning::parseStorePlanning(PDEVIO_TIME_ZONE_PLANNING planning)
{
	PDEVIO_TIME_ZONE_DAY day = planning->pFirstDay;

	while (day)
	{
		StoreScheduleInfos storeInfos;

		if(day->eIDDay == 0)
			storeInfos.m_DayId = 7;
		else
			storeInfos.m_DayId = day->eIDDay;

		PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod = day->pFirstTimePeriod;

		if (timePeriod)
		{
			storeInfos.m_openHour = timePeriod->usStartHour;
			storeInfos.m_openMinute = timePeriod->usStartMinute;
			storeInfos.m_closeHour = timePeriod->usStopHour;
			storeInfos.m_closeMinute = timePeriod->usStopMinute;
			m_vStoreShedule.push_back(storeInfos);
		}
		else
			return false;

		day = day->pNextDay;
	}

	return true;
}

bool ActionWritePlanning::parseHolidayPlanning(PDEVIO_TIME_ZONE_PLANNING planning)
{
	PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod = planning->pFirstExceptionPeriod;

	while (exceptionPeriod)
	{
		HolidaysInfos holidayInfos;
		std::string planningID(planning->achIDPlanning);
		std::string desc(planning->achName);
		size_t found = planningID.find("_");

		if (found == std::string::npos)
			return false;

		planningID = planningID.substr(found + 1);

		if (!StringToValue<UINT>(planningID.c_str(), holidayInfos.m_id))
			return false;

		holidayInfos.m_desc = desc;

		if (exceptionPeriod->bActive == TRUE)
		{
			holidayInfos.m_startDay = exceptionPeriod->usStartDay;
			holidayInfos.m_startMonth = exceptionPeriod->usStartMonth;
			holidayInfos.m_openHour = exceptionPeriod->usStartHour;
			holidayInfos.m_openMinute = exceptionPeriod->usStartMinute;
			holidayInfos.m_endDay = exceptionPeriod->usStopDay;
			holidayInfos.m_endMonth = exceptionPeriod->usStopMonth;
			holidayInfos.m_closeHour = exceptionPeriod->usStopHour;
			holidayInfos.m_closeMinute = exceptionPeriod->usStopMinute;

			if (holidayInfos.m_startDay != 0 && holidayInfos.m_startMonth != 0 && holidayInfos.m_endDay != 0 && holidayInfos.m_endMonth != 0)
				m_vHolidays.push_back(holidayInfos);
		}

		exceptionPeriod = exceptionPeriod->pNextExceptionPeriod;
	}

	return true;
}

bool ActionWritePlanning::parseSchedulePlanning(PDEVIO_TIME_ZONE_PLANNING planning)
{
	std::string planningID(planning->achIDPlanning);
	UINT id = decodeName(planningID, DEFAULT_NAME_SCHEDULE, SEPARATOR);

	std::vector<SceduleInfos> vSceduleInfos;

	PDEVIO_TIME_ZONE_DAY day = planning->pFirstDay;

	while (day)
	{
		PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod = day->pFirstTimePeriod;

		while (timePeriod)
		{
			std::string timePeriodeName(timePeriod->achName);
			std::string inPerdiodValue(timePeriod->achInPeriodValue);

			if (!boost::algorithm::icontains(inPerdiodValue, INACTIVE_PERIODE))
			{
				const boost::regex itemInfoFilter("[SMTWRFA]{0,7}(/[1-8]{1,8})?");
				boost::smatch matchResult;

				if (boost::regex_match(inPerdiodValue, matchResult, itemInfoFilter))
				{
					size_t found = inPerdiodValue.find(SEPARATOR2);
					UINT programmeID = decodeName(timePeriodeName, DEFAULT_NAME_PROGRAM, SEPARATOR);

					if (programmeID == 0)
						return false;

					SceduleInfos sceduleInfos;
					sceduleInfos.m_numSchedule = programmeID;
					sceduleInfos.m_scheduleId = id;

					if (found != std::string::npos)
					{
						sceduleInfos.m_sWeeksDays = inPerdiodValue.substr(0, found);
						sceduleInfos.m_sHolidays = inPerdiodValue.substr(found + 1);
					}
					else
					{
						sceduleInfos.m_sWeeksDays = inPerdiodValue;
					}

					sceduleInfos.m_startHour = timePeriod->usStartHour;
					sceduleInfos.m_startMinute = timePeriod->usStartMinute;
					sceduleInfos.m_endHour = timePeriod->usStopHour;
					sceduleInfos.m_endMinute = timePeriod->usStopMinute;

					bool bFound = false;

					for (size_t i = 0; i < vSceduleInfos.size(); i++)
					{
						if (vSceduleInfos[i].m_numSchedule == sceduleInfos.m_numSchedule)
						{
							bFound = true;
							vSceduleInfos[i] = sceduleInfos;
						}
					}

					if (!bFound)
						vSceduleInfos.push_back(sceduleInfos);
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n InperiodValue<%s> dont match :  %s") % inPerdiodValue;
					return false;
				}
			}

			timePeriod = timePeriod->pNextTimePeriod;
		}

		day = day->pNextDay;
	}

	if(vSceduleInfos.size())
		m_schedules[id] = vSceduleInfos;

	return true;
}

bool ActionWritePlanning::parseLightZonePlanning(PDEVIO_TIME_ZONE_PLANNING planning)
{
	std::string planningID(planning->achIDPlanning);
	UINT index = decodeName(planningID, DEFAULT_NAME_LIGHT_SCHEDULE, SEPARATOR);
	ZoneInfos zoneInfos;
	zoneInfos.index = index;
	zoneInfos.name = planning->achName;

	if (index == 0)
		return false;

	std::vector<SceduleLightingInfos> vSceduleLightInfos;
	PDEVIO_TIME_ZONE_DAY day = planning->pFirstDay;

	while (day)
	{
		PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod = day->pFirstTimePeriod;

		while (timePeriod)
		{
			std::string timePeriodeName(timePeriod->achName);
			std::string inPerdiodValue(timePeriod->achInPeriodValue);

			if (!boost::algorithm::icontains(inPerdiodValue, INACTIVE_PERIODE))
			{
				const boost::regex itemInfoFilter("[SMTWRFA]{0,7}(/[1-8]{1,8})?");
				boost::smatch matchResult;

				if (boost::regex_match(inPerdiodValue, matchResult, itemInfoFilter))
				{
					size_t found = inPerdiodValue.find(SEPARATOR2);
					UINT programmeID = decodeName(timePeriodeName, DEFAULT_NAME_PROGRAM, SEPARATOR);

					if (programmeID == 0)
						return false;

					SceduleLightingInfos sceduleInfos;
					sceduleInfos.m_scheduleId = programmeID;
					if (found != std::string::npos)
					{
						sceduleInfos.m_sWeekDays = inPerdiodValue.substr(0, found);
						sceduleInfos.m_sHolidays = inPerdiodValue.substr(found + 1);
					}
					else
					{
						sceduleInfos.m_sWeekDays = inPerdiodValue;
					}

					sceduleInfos.m_startHour = timePeriod->usStartHour;
					sceduleInfos.m_startMinute = timePeriod->usStartMinute;
					sceduleInfos.m_endHour = timePeriod->usStopHour;
					sceduleInfos.m_endMinute = timePeriod->usStopMinute;

					bool bFound = false;

					for (size_t i = 0; i < vSceduleLightInfos.size(); i++)
					{
						if (vSceduleLightInfos[i].m_scheduleId == sceduleInfos.m_scheduleId)
						{
							bFound = true;
							vSceduleLightInfos[i] = sceduleInfos;
						}
					}

					if (!bFound)
						vSceduleLightInfos.push_back(sceduleInfos);
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n InperiodValue<%s> dont match :  %s") % inPerdiodValue;
					return false;
				}
			}
			
			timePeriod = timePeriod->pNextTimePeriod;
		}

		day = day->pNextDay;
	}

	if (vSceduleLightInfos.size())
		m_vScheduleLightInfos[zoneInfos] = vSceduleLightInfos;

	return true;
}

UINT ActionWritePlanning::decodeName(std::string name, std::string prefix, std::string sep)
{
	size_t found2 = name.find(prefix);

	if (found2 == std::string::npos)
		return false;

	name = name.substr(found2 + prefix.length());

	found2 = name.find(sep);

	if (found2 == std::string::npos)
		return 0;

	name = name.substr(found2 + sep.length());

	UINT num = 0;

	if (!StringToValue<UINT>(name.c_str(), num))
		return 0;

	return num;
}

//****************************************************** ActionWritePlanningCommun ***********************************************************************************
ActionWritePlanningCommun::ActionWritePlanningCommun(Equipment & equipment)
	: Action(equipment)
{
}

Action::Result ActionWritePlanningCommun::checkHttpRespnse(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed || subAction.httpStatus() != 200)
	{
		return Failed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): subActionHttpPostCompleted with response(%s)") % m_equipment.id % subAction.xmlResponse().c_str();
	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	std::string xmlError;

	if (checkXmlError(xmlDoc, xmlError) == Failed)
	{
		return Failed;
	}

	xmlFreeDoc(xmlDoc);
	return Completed;
}

//****************************************************** ActionWriteStoreShedule ***********************************************************************************

ActionWriteStoreShedule::ActionWriteStoreShedule(Equipment & equipment, const std::vector<StoreScheduleInfos>& vStoreInfos)
	: ActionWritePlanningCommun(equipment)
	, m_vStoreShedule(vStoreInfos)
{
}

Action::Result ActionWriteStoreShedule::start()
{
	if (!checkEquipmentConnected() )
	{
		return Failed;
	}

	if (m_vStoreShedule.empty())
		return Completed;

	StoreScheduleInfos storeInfos = m_vStoreShedule.back();
	m_vStoreShedule.pop_back();

	std::ostringstream oss;
	oss << "<cmd action= \"write_store_schedule\" lang = \"E\" date_format=\"2\" time_format=\"1\" ";

	if (m_equipment.getEqVersion() == Equipment::AKCS)
	{
		oss << " user = \"" << m_equipment.getUser() << "\""
			<< " password = \"" << m_equipment.getPwd() << "\" ";
	}
	else if (m_equipment.getEqVersion() == Equipment::AK2555)
	{
		oss << " auth = \"" << m_equipment.getPwd() << "\""
			<< " acct = \"" << m_equipment.getUser() << "\" ";
	}

	oss << "id = \"" << storeInfos.m_DayId << "\">"
		<< "<open>"
		<< "<hour>" << storeInfos.m_openHour << "</hour>"
		<< "<minute>" << storeInfos.m_openMinute << "</minute>"
		<< "</open>"
		<< "<close>"
		<< "<hour>" << storeInfos.m_closeHour << "</hour>"
		<< "<minute>" << storeInfos.m_closeMinute << "</minute>"
		<< "</close>"
		<< "< / cmd>";

	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", oss.str()), this, &ActionWriteStoreShedule::subActionHttpPostCompleted);
}

std::string ActionWriteStoreShedule::traceName() const
{
	return "writing Store Shedule Planning";
}

Action::Result ActionWriteStoreShedule::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if(subActionResult == Failed)
		return Failed;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): subActionHttpPostCompleted with response(%s)") % m_equipment.id % subAction.xmlResponse().c_str();
	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	std::string xmlError;

	if (checkXmlError(xmlDoc, xmlError) == Failed)
	{
		return Failed;
	}

	if (!m_vStoreShedule.empty())
	{
		xmlFreeDoc(xmlDoc);
		return Completed;
	}

	xmlFreeDoc(xmlDoc);
	return start();
}


//****************************************************** ActionWriteHoliday ***********************************************************************************

ActionWriteHoliday::ActionWriteHoliday(Equipment & equipment, const std::vector<HolidaysInfos>& vHolidayInfos)
	: ActionWritePlanningCommun(equipment)
	, m_vHolidays(vHolidayInfos)
{
}

Action::Result ActionWriteHoliday::start()
{
	if (!checkEquipmentConnected() )
	{
		return Failed;
	}

	if (m_vHolidays.empty())
		return Completed;

	HolidaysInfos holidayInfos = m_vHolidays.back();
	m_vHolidays.pop_back();

	std::ostringstream oss;

	oss << "<cmd action= \"write_holiday_sch\" lang = \"E\" date_format=\"2\" time_format=\"1\" ";

	if (m_equipment.getEqVersion() == Equipment::AKCS)
	{
		oss << " user = \"" << m_equipment.getUser() << "\""
			<< " password = \"" << m_equipment.getPwd() << "\" ";
	}
	else if (m_equipment.getEqVersion() == Equipment::AK2555)
	{
		oss << " auth = \"" << m_equipment.getPwd() << "\""
			<< " acct = \"" << m_equipment.getUser() << "\" ";
	}

	oss << "id = \"" << holidayInfos.m_id << "\">";

	if (!boost::algorithm::iequals(holidayInfos.m_desc, DEFAULT_NAME_SCHEDULE_UNAMED))
		//oss << "<desc>" << " " << "</desc>";
	//else
		oss << "<desc>" << holidayInfos.m_desc << "</desc>";

	oss << "<start>"
		<< "<day>" << holidayInfos.m_startDay << "</day>"
		<< "<month>" << holidayInfos.m_startMonth << "</month>"
		<< "</start>"

		<< "<end>"
		<< "<day>" << holidayInfos.m_startDay << "</day>"
		<< "<month>" << holidayInfos.m_startMonth << "</month>"
		<< "</end>"

		<< "<open>"
		<< "<hour>" << holidayInfos.m_openHour << "</hour>"
		<< "<minute>" << holidayInfos.m_openMinute << "</minute>"
		<< "</open>"

		<< "<close>"
		<< "<hour>" << holidayInfos.m_closeHour << "</hour>"
		<< "<minute>" << holidayInfos.m_closeMinute << "</minute>"
		<< "</close>"

		<< "< / cmd>";

	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", oss.str()), this, &ActionWriteHoliday::subActionHttpPostCompleted);
}

std::string ActionWriteHoliday::traceName() const
{
	return "writing Holidays";
}

Action::Result ActionWriteHoliday::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (subActionResult == Failed)
		return Failed;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): subActionHttpPostCompleted with response(%s)") % m_equipment.id % subAction.xmlResponse().c_str();
	xmlDocPtr xmlDoc = xmlParseDoc(reinterpret_cast<const xmlChar*>(subAction.xmlResponse().c_str()));
	std::string xmlError;

	if (checkXmlError(xmlDoc, xmlError) == Failed)
	{
		return Failed;
	}

	if (m_vHolidays.empty())
	{
		xmlFreeDoc(xmlDoc);
		return Completed;
	}

	xmlFreeDoc(xmlDoc);
	return start();
}

//****************************************************** ActionWriteSchedule ***********************************************************************************

ActionWriteSchedule::ActionWriteSchedule(Equipment & equipment, const std::map< UINT, std::vector<SceduleInfos> >& schedules)
	: ActionWritePlanningCommun(equipment)
	, m_schedules(schedules)
{
}

Action::Result ActionWriteSchedule::start()
{
	if (!checkEquipmentConnected())
	{
		return Failed;
	}

	std::map< UINT, std::vector<SceduleInfos> >::iterator it = m_schedules.begin();

	if (it == m_schedules.end())
		return Completed;;

	UINT id = it->first;
	std::vector<SceduleInfos> vSceduleInfos = it->second;
	m_schedules.erase(it);

	std::ostringstream oss;

	oss << "<cmd action= \"write_schedule_times\" lang = \"E\" date_format=\"2\" time_format=\"1\" ";

	if (m_equipment.getEqVersion() == Equipment::AKCS)
	{
		oss << " user = \"" << m_equipment.getUser() << "\""
			<< " password = \"" << m_equipment.getPwd() << "\" ";
	}
	else if (m_equipment.getEqVersion() == Equipment::AK2555)
	{
		oss << " auth = \"" << m_equipment.getPwd() << "\""
			<< " acct = \"" << m_equipment.getUser() << "\" ";
	}

	oss << "id = \"" << id << "\">"
		<< "<sch_number>" << vSceduleInfos.size() << "</sch_number>";

		for (size_t i = 0; i < vSceduleInfos.size(); i++)
		{
			oss << "<sch_detail>"
				<< "<on_time>"
				<< "<hour>" << vSceduleInfos[i].m_startHour << "</hour>"
				<< "<minute>" << vSceduleInfos[i].m_startMinute << "</minute>"
				<< "</on_time>"
				<< "<off_time>"
				<< "<hour>" << vSceduleInfos[i].m_endHour << "</hour>"
				<< "<minute>" << vSceduleInfos[i].m_endMinute << "</minute>"
				<< "</off_time>"
				<< "<weekdays>" << vSceduleInfos[i].m_sWeeksDays << "</weekdays>"
				<< "<holidays>" << vSceduleInfos[i].m_sHolidays << "</holidays>"
				<< "</sch_detail>";
		}

		oss << "< / cmd>";

	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", oss.str()), this, &ActionWriteSchedule::subActionHttpPostCompleted);
}

std::string ActionWriteSchedule::traceName() const
{
	return "writing Store Shedule Planning";
}

Action::Result ActionWriteSchedule::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (checkHttpRespnse(subActionResult, subAction) == Failed)
		return Failed;

	return start();
}

//****************************************************** ActionWriteSchedule ***********************************************************************************

ActionWriteLightingZone::ActionWriteLightingZone(Equipment & equipment, const std::map< ZoneInfos, std::vector<SceduleLightingInfos> >& schedulesLightInfos)
	: ActionWritePlanningCommun(equipment)
	, m_vScheduleLightInfos(schedulesLightInfos)
{
}

Action::Result ActionWriteLightingZone::start()
{
	if (!checkEquipmentConnected())
	{
		return Failed;
	}

	std::map< ZoneInfos, std::vector<SceduleLightingInfos> >::iterator it = m_vScheduleLightInfos.begin();

	if (it == m_vScheduleLightInfos.end())
		return Completed;

	ZoneInfos zone = it->first;
	std::vector<SceduleLightingInfos> vSceduleLightInfos = it->second;
	m_vScheduleLightInfos.erase(it);

	std::ostringstream oss;

	oss << "<cmd action= \"write_lighting_zone\" lang = \"E\" date_format=\"2\" time_format=\"1\" ";

	if (m_equipment.getEqVersion() == Equipment::AKCS)
	{
		oss << " user = \"" << m_equipment.getUser() << "\""
			<< " password = \"" << m_equipment.getPwd() << "\" ";
	}
	else if (m_equipment.getEqVersion() == Equipment::AK2555)
	{
		oss << " auth = \"" << m_equipment.getPwd() << "\""
			<< " acct = \"" << m_equipment.getUser() << "\" ";
	}

	oss << "name = \"" << zone.name << "\" "
		<< "num_scheds = \"" << vSceduleLightInfos.size() << "\" "
		<< "index = \"" << zone.index << "\">";

	for (size_t i = 0; i < vSceduleLightInfos.size(); i++)
	{
		oss << "<schedule "<< "index=\"" << vSceduleLightInfos[i].m_scheduleId << "\" " << "sch_type=\"0\">"
			<< "<start>"	<< std::setw(2) << std::setfill('0') << vSceduleLightInfos[i].m_startHour << std::setw(2) << std::setfill('0') << vSceduleLightInfos[i].m_startMinute	<< "</start>"
			<< "<stop>"		<< std::setw(2) << std::setfill('0') << vSceduleLightInfos[i].m_endHour	 << std::setw(2) << std::setfill('0') << vSceduleLightInfos[i].m_endMinute	<< "</stop>"
			<< "<weekdays>" << vSceduleLightInfos[i].m_sWeekDays << "</weekdays>"
			<< "<holidays>" << vSceduleLightInfos[i].m_sHolidays << "</holidays>"
			<< "</schedule>";
	}

	oss << "< / cmd>";

	return startSubAction(new ActionHttpPost(m_equipment, "html/xml.cgi", oss.str()), this, &ActionWriteLightingZone::subActionHttpPostCompleted);
}

std::string ActionWriteLightingZone::traceName() const
{
	return "writing Lighting Zone Planning";
}

Action::Result ActionWriteLightingZone::subActionHttpPostCompleted(Result subActionResult, ActionHttp & subAction)
{
	if (checkHttpRespnse(subActionResult, subAction) == Failed)
		return Failed;

	return start();
}

} }