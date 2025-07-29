//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadPlanning.h"
#include "Equipment.h"
#include "Interface.h"
#include "ActionReadSchedule.h"
#include "ActionReadHolidays.h"
#include "ActionReadStoreSchedule.h"
#include "ActionReadLighting.h"

namespace DevIO { namespace AK255IE {


template <class CharArray>
void setId(unsigned short id, CharArray & charArray)
{
	std::ostringstream osId;
	osId << id;
	osId.str().copy(charArray, sizeof(charArray) - 1);
}

//  class ActionReadPlanning
ActionReadPlanning::ActionReadPlanning(Equipment & equipment, const char * planningFileName, const std::string& adrInfos)
		: Action( equipment )
		, m_planningFileName( planningFileName )
		, m_adrInfos(adrInfos)
		, m_status( DEVIO_OK )
		, m_currentId(0)
{
}

USHORT ActionReadPlanning::status() const
{
	return m_status;
}

std::string ActionReadPlanning::traceName() const
{
	return "reading planning";
}

Action::Result ActionReadPlanning::start()
{
	m_status = DevIOTimeZoneReadFile(m_planningFileName.c_str(), &m_fileOrder.put(), TRUE);

	if ( m_status != DEVIO_OK )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't read file %s")
			% m_equipment.id
			% m_planningFileName;

		return Failed;
	}

	return startSubAction(new ActionReadStoreSchedule(m_equipment), this, &ActionReadPlanning::subActionReadStoreScheduleCompleted);
}

Action::Result ActionReadPlanning::subActionReadStoreScheduleCompleted(Result subActionResult, ActionReadStoreSchedule & subAction)
{
	if (subActionResult == Completed)
	{
		m_vStoreShedule = subAction.getStoreSheduleInfos();
		addToFileStoreScuedule();
	}

	return startSubAction(new ActionReadHolidays(m_equipment), this, &ActionReadPlanning::subActionReadHolidaysCompleted);
}

Action::Result ActionReadPlanning::subActionReadHolidaysCompleted(Result subActionResult, ActionReadHolidays & subAction)
{
	if (subActionResult == Failed)
	{
		return Failed;
	}

	m_vHolidays = subAction.getHolidaysInfos();

	if (addToFileHolidays() == Failed)
		return Failed;


	return startSubAction(new ActionReadSchedules(m_equipment), this, &ActionReadPlanning::subActionReadSchedulesCompleted);
}

Action::Result ActionReadPlanning::subActionReadSchedulesCompleted(Result subActionResult, ActionReadSchedules & subAction)
{
	m_ScheduleIndex = subAction.getSchedulesIndex();

	if (!m_ScheduleIndex.empty())
	{
		m_currentId = m_ScheduleIndex.back();
		m_ScheduleIndex.pop_back();
		return startSubAction(new ActionReadSchedule(m_equipment, m_currentId), this, &ActionReadPlanning::subActionReadScheduleCompleted);
	}

	return startSubAction(new ActionReadLighting(m_equipment), this, &ActionReadPlanning::subActionReadLightingCompleted);
}
Action::Result ActionReadPlanning::subActionReadScheduleCompleted(Result subActionResult, ActionReadSchedule & subAction)
{
	m_schedules[m_currentId] = subAction.getScheduleInfos();

	if (!m_ScheduleIndex.empty())
	{
		m_currentId = m_ScheduleIndex.back();
		m_ScheduleIndex.pop_back();
		return startSubAction(new ActionReadSchedule(m_equipment, m_currentId), this, &ActionReadPlanning::subActionReadScheduleCompleted);
	}

	addToFileScuedule();
	return startSubAction(new ActionReadLighting(m_equipment), this, &ActionReadPlanning::subActionReadLightingCompleted);
}
Action::Result ActionReadPlanning::subActionReadLightingCompleted(Result subActionResult, ActionReadLighting & subAction)
{
	if (subActionResult == Failed)
	{
		return Completed;
	}

	m_vZones = subAction.getZones();

	if (!m_vZones.empty())
	{
		ZoneInfos zone = m_vZones.back();
		m_vZones.pop_back();
		return startSubAction(new ActionReadLightingZone(m_equipment, zone), this, &ActionReadPlanning::subActionReadLightingZoneCompleted);
	}

	return Completed;
}

Action::Result ActionReadPlanning::subActionReadLightingZoneCompleted(Result subActionResult, ActionReadLightingZone & subAction)
{
	if (subActionResult == Failed)
	{
		return Completed;
	}

	m_vScheduleLightInfos.insert(subAction.getScheduleLightInfos().begin(), subAction.getScheduleLightInfos().end());

	if (!m_vZones.empty())
	{
		ZoneInfos zone = m_vZones.back();
		m_vZones.pop_back();
		return startSubAction(new ActionReadLightingZone(m_equipment, zone), this, &ActionReadPlanning::subActionReadLightingZoneCompleted);
	}
	
	addToFileLightingZone();
	return Completed;
}


Action::Result ActionReadPlanning::addToFileStoreScuedule()
{
	if (m_vStoreShedule.size() == 0)
		return Failed;

	DevIO::kit::TimeZone::PlanningAutoPtr planningPtr(DevIOTimeZoneAllocPlanning());
	std::ostringstream oss;
	oss << DEFAULT_NAME_STORE_SCHEDULE;
	strcpy((PSZ)planningPtr->achIDPlanning, oss.str().c_str());
	strcpy((PSZ)planningPtr->achName, oss.str().c_str());

	for (int j = 0; j < 7; ++j)
	{
		oss.str("");
		oss << getNameDay((e_DevIOTimeZoneIdDay)j) << "_" << DEFAULT_NAME_STORE_OPEN;

		bool bDay = false;
		DevIO::kit::TimeZone::DayAutoPtr dayPtr;
		dayPtr.put() = DevIOTimeZoneAllocDay();

		for (size_t i = 0; i < m_vStoreShedule.size(); ++i)
		{
			if (m_vStoreShedule[i].m_DayId % 7 == j)
			{
				bDay = true;
				DayAdd(dayPtr, m_vStoreShedule[i].m_openHour, m_vStoreShedule[i].m_openMinute, m_vStoreShedule[i].m_closeHour, m_vStoreShedule[i].m_closeMinute, 1, oss.str(), "Active",  true);
			}
		}

		if (bDay)
		{
			dayPtr->eIDDay = (e_DevIOTimeZoneIdDay)j;
			DevIOTimeZoneAddPlanningDay(planningPtr.get(), dayPtr.release());
		}
	}

	DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtr.release());
	m_status = DevIOTimeZoneWriteFile(m_planningFileName.c_str(), m_fileOrder.get());

	if (m_status != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't write file %s")
			% m_equipment.id
			% m_planningFileName;
		return Failed;
	}

	return Completed;
}

Action::Result ActionReadPlanning::addToFileHolidays()
{
	for (UINT i = 1; i <= 8; ++i)
	{
		DevIO::kit::TimeZone::PlanningAutoPtr planningPtr(DevIOTimeZoneAllocPlanning());
		PDEVIO_TIME_ZONE_EXCEPTION_PERIOD pExceptionPeriod = 0;
		std::ostringstream oss;
		oss << DEFAULT_NAME_HOLIDAY << "_" << i;
		strcpy((PSZ)planningPtr->achIDPlanning, oss.str().c_str());
		bool bFound = false;

		for (size_t j = 0; j < m_vHolidays.size(); ++j)
		{
			if (i == m_vHolidays[j].m_id)
			{
				if (m_vHolidays[j].m_desc.length())
				{
					strcpy((PSZ)planningPtr->achName, m_vHolidays[j].m_desc.c_str());

				}
				else
				{
					oss.str("");
					oss << DEFAULT_NAME_SCHEDULE_UNAMED;
					strcpy((PSZ)planningPtr->achName, oss.str().c_str());
				}

				bFound = true;
				pExceptionPeriod = ExceptionAdd(planningPtr, m_vHolidays[j].m_startMonth, m_vHolidays[j].m_startDay, m_vHolidays[j].m_endMonth, m_vHolidays[j].m_endDay, m_vHolidays[j].m_openHour, m_vHolidays[j].m_openMinute, m_vHolidays[j].m_closeHour, m_vHolidays[j].m_closeMinute, i, true);
			}
		}

		if(!bFound)
		{
			HolidaysInfos holidayInfos;
			holidayInfos.m_id = i;
			m_vHolidays.push_back(holidayInfos);
		}
		else
		{
			DevIOTimeZoneAddExceptionPeriod(planningPtr.get(), pExceptionPeriod);
			DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtr.release());
		}
	}

	m_status = DevIOTimeZoneWriteFile(m_planningFileName.c_str(), m_fileOrder.get());

	if (m_status != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't write file %s")
			% m_equipment.id
			% m_planningFileName;
		return Failed;
	}

	return Completed;
}

Action::Result ActionReadPlanning::addToFileScuedule()
{
	if (m_schedules.size() == 0)
		return Failed;

	std::map< UINT, std::vector<SceduleInfos> >::iterator it;

	for (it = m_schedules.begin(); it != m_schedules.end(); it++)
	{
		DevIO::kit::TimeZone::PlanningAutoPtr planningPtr(DevIOTimeZoneAllocPlanning());
		std::ostringstream oss;
		oss << DEFAULT_NAME_SCHEDULE << "_" << it->first;
		strcpy((PSZ)planningPtr->achIDPlanning, oss.str().c_str());
		DevIO::kit::TimeZone::DayAutoPtr dayPtr;
		dayPtr.put() = DevIOTimeZoneAllocDay();

		for (size_t i = 0; i < it->second.size(); i++)
		{
			SceduleInfos infos = it->second[i];
			strcpy((PSZ)planningPtr->achName, it->second[i].m_name.c_str());

			std::ostringstream oss, oss2;
			std::string sHolidays = getStringHolidays(it->second[i].m_holidays);
			std::string sWeekDays = getStringWeekDays(it->second[i].m_weekDays);
			oss << DEFAULT_NAME_PROGRAM << "_" << it->second[i].m_numSchedule;

			if (!sWeekDays.length() && !sHolidays.length())
				oss2 << INACTIVE_PERIODE;
			else if (!sHolidays.length())
				oss2 << sWeekDays;
			else
				oss2 << sWeekDays << SEPARATOR2 << sHolidays;

			DayAdd(dayPtr, it->second[i].m_startHour, it->second[i].m_startMinute, it->second[i].m_endHour, it->second[i].m_endMinute, it->second[i].m_numSchedule, oss.str().c_str(), oss2.str().c_str(), true);
			dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
		}

		for (size_t i = it->second.size()+1; i <= DEFAULT_PLANNING_COUNT; i++)
		{
			std::ostringstream oss, oss2;
			oss << DEFAULT_NAME_PROGRAM << "_" << i;
			oss2 << INACTIVE_PERIODE;
			DayAdd(dayPtr, 0, 0, 0, 0, i, oss.str().c_str(), oss2.str().c_str(), false);
			dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
		}

		DevIOTimeZoneAddPlanningDay(planningPtr.get(), dayPtr.release());
		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtr.release());
	}

	m_status = DevIOTimeZoneWriteFile(m_planningFileName.c_str(), m_fileOrder.get());

	if (m_status != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't write file %s")
			% m_equipment.id
			% m_planningFileName;
		return Failed;
	}

	return Completed;
}

Action::Result ActionReadPlanning::addToFileLightingZone()
{
	if (m_vScheduleLightInfos.size() == 0)
		return Completed;

	std::map< ZoneInfos, std::vector<SceduleLightingInfos> >::iterator it;

	for (it = m_vScheduleLightInfos.begin(); it != m_vScheduleLightInfos.end(); it++)
	{
		DevIO::kit::TimeZone::PlanningAutoPtr planningPtr(DevIOTimeZoneAllocPlanning());
		std::ostringstream oss;
		oss << DEFAULT_NAME_LIGHT_SCHEDULE << "_" << it->first.index;
		strcpy((PSZ)planningPtr->achIDPlanning, oss.str().c_str());
		strcpy((PSZ)planningPtr->achName, it->first.name.c_str());
		DevIO::kit::TimeZone::DayAutoPtr dayPtr;
		dayPtr.put() = DevIOTimeZoneAllocDay();

		for (size_t i = 0; i < it->second.size(); i++)
		{
			if (boost::algorithm::iequals(it->second[i].m_type, "standard") )
			{
				std::ostringstream oss, oss2;
				std::string sHolidays = getStringHolidays(it->second[i].m_holidays);
				std::string sWeekDays = getStringWeekDays(it->second[i].m_weekDays);
				oss << DEFAULT_NAME_PROGRAM << "_" << it->second[i].m_scheduleId;

				if (!sWeekDays.length() && !sHolidays.length())
					oss2 << INACTIVE_PERIODE;
				else if (!sHolidays.length())
					oss2 << sWeekDays;
				else
					oss2 << sWeekDays << SEPARATOR2 << sHolidays;

				DayAdd(dayPtr, it->second[i].m_startHour, it->second[i].m_startMinute, it->second[i].m_endHour, it->second[i].m_endMinute, it->second[i].m_scheduleId, oss.str().c_str(), oss2.str().c_str(), true);
				dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;	
			}
		}

		for (size_t i = it->second.size()+1; i <= DEFAULT_PLANNING_COUNT; i++)
		{
			std::ostringstream oss, oss2;
			oss << DEFAULT_NAME_PROGRAM << "_" << i;
			oss2 << INACTIVE_PERIODE;
			DayAdd(dayPtr, 0, 0, 0, 0, i, oss.str().c_str(), oss2.str().c_str(), false);
			dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
		}

		DevIOTimeZoneAddPlanningDay(planningPtr.get(), dayPtr.release());
		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtr.release());
	}

	m_status = DevIOTimeZoneWriteFile(m_planningFileName.c_str(), m_fileOrder.get());

	if (m_status != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Can't write file %s")
			% m_equipment.id
			% m_planningFileName;
		return Failed;
	}

	return Completed;
}
void ActionReadPlanning::DayAdd(DevIO::kit::TimeZone::DayAutoPtr &dayPtr, UINT startHour, UINT startMinute, UINT stopHour, UINT stopMinute, UINT numPeriode, const std::string& periodeName, const std::string& inPeriodeValue,  bool active)
{
	if (dayPtr.get() == 0)
	{
		dayPtr.put() = DevIOTimeZoneAllocDay();
	}

	DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod(DevIOTimeZoneAllocTimePeriod());
	setId(static_cast<unsigned short>(numPeriode), timePeriod->achIDTimePeriod);
	timePeriod->usStartHour = startHour;
	timePeriod->usStartMinute = startMinute;
	timePeriod->usStopHour = stopHour;
	timePeriod->usStopMinute = stopMinute;

	std::ostringstream oss;

	if (periodeName.length())
		oss << periodeName;
	else
		oss << numPeriode;

	strcpy((PSZ)timePeriod->achName, oss.str().c_str());

	strcpy((PSZ)timePeriod->achInPeriodValue, inPeriodeValue.c_str());

	DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod.release());
}

DEVIO_TIME_ZONE_EXCEPTION_PERIOD* ActionReadPlanning::ExceptionAdd(DevIO::kit::TimeZone::PlanningAutoPtr &planningPtr, UINT startMonth, UINT startDay, UINT stopMonth, UINT stopDay, UINT startHour, UINT startMinute, UINT stopHour, UINT stopMinute, UINT numHoliday, bool active)
{
	DevIO::kit::TimeZone::ExceptionPeriodAutoPtr exceptionPeriodPtr(DevIOTimeZoneAllocExceptionPeriod());

	exceptionPeriodPtr->usStartMonth = startMonth;
	exceptionPeriodPtr->usStartDay = startDay;
	exceptionPeriodPtr->usStartHour = startHour;
	exceptionPeriodPtr->usStartMinute = startMinute;
	exceptionPeriodPtr->usStopMonth = stopMonth;
	exceptionPeriodPtr->usStopDay = stopDay;
	exceptionPeriodPtr->usStopHour = stopHour;
	exceptionPeriodPtr->usStopMinute = stopMinute;

	setId(planningPtr.get()->usNbExceptionPeriods+1, exceptionPeriodPtr->achIDExceptionPeriod);

	std::ostringstream exceptionPeriodName;
	exceptionPeriodName << DEFAULT_NAME_HOLIDAY <<  "_" << numHoliday;

	strcpy((PSZ)exceptionPeriodPtr->achName, exceptionPeriodName.str().c_str());

	if (active)
		exceptionPeriodPtr->bActive = TRUE;
	else
		exceptionPeriodPtr->bActive = FALSE;

	return exceptionPeriodPtr.release();
}

void ActionReadPlanning::ExceptionPeriodAdd(DevIO::kit::TimeZone::PlanningAutoPtr &planningPtr, DevIO::kit::TimeZone::ExceptionPeriodAutoPtr &exceptionPeriodPtr, DevIO::kit::TimeZone::DayAutoPtr &dayPtr, UINT numHoliday, UINT numProgramme, bool active )
{
	if (exceptionPeriodPtr.get())
	{
		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod(DevIOTimeZoneAllocTimePeriod());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod.release());

		setId(dayPtr->usNbTimePeriods, timePeriod->achIDTimePeriod);

		std::ostringstream timePeriodName;
		timePeriodName << DEFAULT_NAME_PROGRAM << "_" << numProgramme;
		strcpy((PSZ)timePeriod->achName, timePeriodName.str().c_str());

		timePeriod->usStartHour = 0;
		timePeriod->usStartMinute = 0;
		timePeriod->usStopHour = 23;
		timePeriod->usStopMinute = 59;

		if (active)
			strcpy((PSZ)timePeriod->achInPeriodValue, ACTIVE_PERIODE);
		else
			strcpy((PSZ)timePeriod->achInPeriodValue, INACTIVE_PERIODE);

	}
}

std::string ActionReadPlanning::getNameDay(e_DevIOTimeZoneIdDay eDay)
{
	switch (eDay)
	{
	case DEVIO_TIME_ZONE_ID_DAY_SUNDAY:
		return "Sunday";
		break;
	case DEVIO_TIME_ZONE_ID_DAY_MONDAY:
		return "Monday";
		break;
	case DEVIO_TIME_ZONE_ID_DAY_TUESDAY:
		return "Tuesday";
		break;
	case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY:
		return "Wednesday";
		break;
	case DEVIO_TIME_ZONE_ID_DAY_THURSDAY:
		return "Thursday";
		break;
	case DEVIO_TIME_ZONE_ID_DAY_FRIDAY:
		return "Friday";
		break;
	case DEVIO_TIME_ZONE_ID_DAY_SATURDAY:
		return "Saturday";
		break;
	}
	return "";
}

std::string ActionReadPlanning::getStringWeekDays(IN const std::vector<bool> &vWeekDays)
{
	if (vWeekDays.size() != 7)
		return "";

	std::ostringstream oss;

	for (size_t i = 0; i < vWeekDays.size(); i++)
	{
		if (vWeekDays[i] && i == 0)
			oss << "S";
		else if (vWeekDays[i] && i == 1)
			oss << "M";
		else if (vWeekDays[i] && i == 2)
			oss << "T";
		else if (vWeekDays[i] && i == 3)
			oss << "W";
		else if (vWeekDays[i] && i == 4)
			oss << "R";
		else if (vWeekDays[i] && i == 5)
			oss << "F";
		else if (vWeekDays[i] && i == 6)
			oss << "A";
	}

	return oss.str();
}

std::string ActionReadPlanning::getStringHolidays(IN const std::vector<bool> &vHolidays)
{
	if (vHolidays.size() != 8)
		return "";

	std::ostringstream oss;

	for (size_t i = 0; i < vHolidays.size(); i++)
	{
		if (vHolidays[i])
			oss << i + 1;
	}

	return oss.str();
}

//*********************************************************************
//  class ActionReadPlanningCommun
ActionReadPlanningCommun::ActionReadPlanningCommun(Equipment & equipment)
	: Action(equipment){
}


std::string ActionReadPlanningCommun::traceName() const
{
	return "";
}

Action::Result ActionReadPlanningCommun::start()
{
	return Completed;
}

Action::Result ActionReadPlanningCommun::checkHttpRespnse(Result subActionResult, ActionHttp & subAction)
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
	xmlCleanupParser();
	return Completed;
}

bool ActionReadPlanningCommun::getStartAndEndTime(IN const std::string &OnTime, IN const std::string &OffTime, OUT UINT &onHour, OUT UINT &onMinute, OUT UINT &offHour, OUT UINT &offMinute )
{
	std::string OnHour, OnMinute, OffHour, OffMinute;
	UINT iOnHour, iOnMinute, iOffHour, iOffMinute;
	size_t found1;

	found1 = OnTime.find(":");

	if (found1 == std::string::npos)
		return false;

	OnHour = OnTime.substr(0, found1);
	OnMinute = OnTime.substr(found1 + 1);

	found1 = OffTime.find(":");

	if (found1 == std::string::npos)
		return false;

	OffHour = OffTime.substr(0, found1);
	OffMinute = OffTime.substr(found1 + 1);

	if (StringToValue<UINT>(OnHour.c_str(), iOnHour) && StringToValue<UINT>(OffHour.c_str(), iOffHour) && StringToValue<UINT>(OnMinute.c_str(), iOnMinute) && StringToValue<UINT>(OffMinute.c_str(), iOffMinute))
	{
		onHour = iOnHour;
		onMinute = iOnMinute;
		offHour = iOffHour;
		offMinute = iOffMinute;
		return true;
	}

	return false;
}

bool ActionReadPlanningCommun::getStartAndEndTDate(IN const std::string &OnDate, IN const std::string &OffDate, OUT UINT &onMonth, OUT UINT &onDay, OUT UINT &offMonth, OUT UINT &offDay)
{
	std::string OnMonth, OnDay, OffMonth, OffDay;
	size_t found1;

	found1 = OnDate.find("/");

	if (found1 == std::string::npos)
		return false;

	OnDay = OnDate.substr(0, found1);
	OnMonth = OnDate.substr(found1 + 1);

	found1 = OffDate.find("/");

	if (found1 == std::string::npos)
		return false;

	OffDay = OffDate.substr(0, found1);
	OffMonth  = OffDate.substr(found1 + 1);

	if (StringToValue<UINT>(OnMonth.c_str(), onMonth) && StringToValue<UINT>(OnDay.c_str(), onDay) && StringToValue<UINT>(OffMonth.c_str(), offMonth) && StringToValue<UINT>(OffDay.c_str(), offDay))
	{
		return true;
	}

	return false;
}

bool ActionReadPlanningCommun::getWeekDays(IN const std::string &weekdays, OUT std::vector<bool> &vWeekDays)
{
	if (weekdays.find("S") != std::string::npos)
	{
		vWeekDays[0] = true;
	}

	if (weekdays.find("M") != std::string::npos)
	{
		vWeekDays[1] = true;
	}

	if (weekdays.find("T") != std::string::npos)
	{
		vWeekDays[2] = true;
	}

	if (weekdays.find("W") != std::string::npos)
	{
		vWeekDays[3] = true;
	}

	if (weekdays.find("R") != std::string::npos)
	{
		vWeekDays[4] = true;
	}

	if (weekdays.find("F") != std::string::npos)
	{
		vWeekDays[5] = true;
	}

	if (weekdays.find("A") != std::string::npos)
	{
		vWeekDays[6] = true;
	}

	return true;
}

bool ActionReadPlanningCommun::getHolidays(IN const std::string &holidays, OUT std::vector<bool> &vHolidays)
{
	if (vHolidays.size() == 8)
	{
		if (holidays.find("1") != std::string::npos)
		{
			vHolidays[0] = true;
		}

		if (holidays.find("2") != std::string::npos)
		{
			vHolidays[1] = true;
		}

		if (holidays.find("3") != std::string::npos)
		{
			vHolidays[2] = true;
		}

		if (holidays.find("4") != std::string::npos)
		{
			vHolidays[3] = true;
		}

		if (holidays.find("5") != std::string::npos)
		{
			vHolidays[4] = true;
		}

		if (holidays.find("6") != std::string::npos)
		{
			vHolidays[5] = true;
		}

		if (holidays.find("7") != std::string::npos)
		{
			vHolidays[6] = true;
		}

		if (holidays.find("8") != std::string::npos)
		{
			vHolidays[7] = true;
		}

		return true;
	}
	return false;
}
}}