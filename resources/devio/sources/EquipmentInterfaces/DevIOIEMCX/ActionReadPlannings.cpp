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
   #pragma warning( disable : 4251 4275 4786 4503 )
#endif

#include "stdafx.h"
#include "ActionReadPlannings.h"
#include "Equipment.h"

namespace DevIO { namespace MCXIE {

// class ActionReadPlannings

ActionReadPlannings::ActionReadPlannings(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWritePlannings( equipment, fileRequest )
	, m_planningFileName( (PCSTR) fileRequest->sFile.aucDirFileSource )
	, m_planningParameter( (PCSTR) fileRequest->aucFileParameters)
{
	 HVACList.clear();
	 LightList.clear();
	 MiscellaneousList.clear();
	 BankHolidaysList.clear();
	 currentNumberHVAC = 0;
	 currentNumberLight = 0;
	 currentNumberMiscellaneous = 0;
	 currentNumberBankHolidays = 0;
}

std::string ActionReadPlannings::traceName() const
{
	return "reading Plannings";
}
std::string ActionReadPlannings::RangeHVAC(std::string start)
{
	std::stringstream ss;
	int istart = atoi(start.c_str());
	int istop = istart + RANGE_HVAC;
	ss <<  istart <<'-'<< istop;
	return ss.str();
}
std::string ActionReadPlannings::RangeLight(std::string start)
{
	std::stringstream ss;
	int istart = atoi(start.c_str());
	int istop = istart + RANGE_LIGHT;
	ss <<  istart <<'-'<< istop;
	return ss.str();
}
std::string ActionReadPlannings::RangeBank(std::string start)
{
	std::stringstream ss;
	int istart = atoi(start.c_str());
	int istop = istart + RANGE_BANK;
	ss <<  istart <<'-'<< istop;
	return ss.str();
}


bool ActionReadPlannings::GetAddress()
{
	const boost::regex itemInfoFilter("H([0-9]+)L([0-9]+)M([0-9]+)B([0-9]+)");
	boost::smatch what;
	if ( boost::regex_search(m_planningParameter, what, itemInfoFilter ) )
	{
		std::string hvac = what[1].str();
		std::string light = what[2].str();
		std::string miscellaneous = what[3].str();
		std::string bankHolidays = what[4].str();
		if(hvac != "0")
		{
			if((hvac.length() >= 4)&&((hvac.length() % 4) == 0))
			{
				while(hvac.length())
				{
					std::string address = hvac.substr(0,4);
					hvac = hvac.erase(0,4);
					HVACList.push_back(RangeHVAC(address));
				}
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error in plannings parameter \"%s\" HVAC \"%s\"")
					% m_equipment.id
					% m_planningParameter % hvac;
				return false;
			}
		}
		if(light != "0")
		{
			if((light.length() >= 4)&&((light.length() % 4) == 0))
			{
				while(light.length())
				{
					std::string address = light.substr(0,4);
					light = light.erase(0,4);
					LightList.push_back(RangeLight(address));
				}
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error in plannings parameter \"%s\" LIGHT \"%s\"")
					% m_equipment.id
					% m_planningParameter % light;
				return false;
			}
		}
		if(miscellaneous != "0")
		{
			if((miscellaneous.length() >= 4)&&((miscellaneous.length() % 4) == 0))
			{
				while(miscellaneous.length())
				{
					std::string address = miscellaneous.substr(0,4);
					miscellaneous = miscellaneous.erase(0,4);
					MiscellaneousList.push_back(RangeLight(address));
				}
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error in plannings parameter \"%s\" Miscellaneous \"%s\"")
					% m_equipment.id
					% m_planningParameter % miscellaneous;
				return false;
			}
		}
		if(bankHolidays != "0")
		{
			if((bankHolidays.length() >= 4)&&((bankHolidays.length() % 4) == 0))
			{
				while(bankHolidays.length())
				{
					std::string address = bankHolidays.substr(0,4);
					bankHolidays = bankHolidays.erase(0,4);
					BankHolidaysList.push_back(RangeBank(address));
				}
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error in plannings parameter \"%s\" bankHolidays \"%s\"")
					% m_equipment.id
					% m_planningParameter % bankHolidays;
				return false;
			}
		}
	}
	else
	{
		HVACList.push_back("3001-3019");
		LightList.push_back("3112-3134");
		LightList.push_back("3142-3164");
		LightList.push_back("3172-3194");
		LightList.push_back("3202-3224");
		MiscellaneousList.push_back("3234-3256");
		MiscellaneousList.push_back("3264-3286");
		BankHolidaysList.push_back("3294-3315");
	}
	return true;
}
Action::Result ActionReadPlannings::NextAction()
{ 
	if(HVACList.size())
	{
		std::string rangeHVAC = HVACList.front();
		HVACList.pop_front();
		currentNumberHVAC++;
		return startSubAction(new ActionReadHVAC(m_equipment,rangeHVAC) , this, &ActionReadPlannings::subActionReadHVAC);
	}
	if(LightList.size())
	{
		std::string rangeLight = LightList.front();
		LightList.pop_front();
		currentNumberLight++;
		return startSubAction(new ActionReadLight(m_equipment,rangeLight) , this, &ActionReadPlannings::subActionReadLight);
	}
	if(MiscellaneousList.size())
	{
		std::string rangeMisc = MiscellaneousList.front();
		MiscellaneousList.pop_front();
		currentNumberMiscellaneous++;
		return startSubAction(new ActionReadMiscellaneous(m_equipment,rangeMisc) , this, &ActionReadPlannings::subActionReadMiscellaneous);
	}
	if(BankHolidaysList.size())
	{
		std::string rangeBank = BankHolidaysList.front();
		BankHolidaysList.pop_front();
		currentNumberBankHolidays++;
		return startSubAction(new ActionReadBankHolidays(m_equipment,rangeBank) , this, &ActionReadPlannings::subActionReadBankHolidays);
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



Action::Result ActionReadPlannings::start()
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
	if(!GetAddress())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): error parameter \"%s\"")
			% m_equipment.id
			% m_planningParameter;
		setState( DEVIO_BAD_PARAMETERS );
		return Failed;
	}
	return NextAction();
}

extern std::string GetModbusMCXAddr(std::string addr);

std::string GetWeekDay(E_DEVIO_TIME_ZONE_ID_DAY		eIDDay)
{
	std::string nameDay = "";
	switch(eIDDay)
	{
		case DEVIO_TIME_ZONE_ID_DAY_SUNDAY:
			nameDay = "Sunday";
			break;
		case DEVIO_TIME_ZONE_ID_DAY_MONDAY:
			nameDay = "Monday";
			break;		
		case DEVIO_TIME_ZONE_ID_DAY_TUESDAY:
			nameDay = "Tuesday";
			break;			
		case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY:
			nameDay = "Wednesday";
			break;			
		case DEVIO_TIME_ZONE_ID_DAY_THURSDAY:
			nameDay = "Thursday";
			break;			
		case DEVIO_TIME_ZONE_ID_DAY_FRIDAY:
			nameDay = "Friday";
			break;			
		case DEVIO_TIME_ZONE_ID_DAY_SATURDAY:
			nameDay = "Saturday";
			break;			
	}	
	return nameDay;
}

int getstartAddress(std::string Query)
{
	std::size_t found = Query.find("-");
	if (found == std::string::npos)
		return -1;
	std::string addrFirst = Query.substr(0,found);
	return atoi(addrFirst.c_str());
}

template <typename T>  
std::string convert2string(const T& value)
{
	std::stringstream ss;
	ss << value;
	return ss.str();
}

Action::Result ActionReadPlannings::subActionReadHVAC(Result subActionResult, ActionReadHVAC & subAction)
{
	if(subActionResult != Completed )
	{
		setState(DEVIO_NO_OK);
		return Failed;
	}
	if(subAction.checkResponse())
	{
		int start = getstartAddress(subAction.m_Query);
		DevIO::kit::TimeZone::PlanningAutoPtr planningPtrH0(DevIOTimeZoneAllocPlanning());
		
		//"3001-3006"
		strcpy((PSZ)planningPtrH0->achAddress,(convert2string(start)+"-"+convert2string(start+5)).c_str());
		sprintf((PSZ)planningPtrH0->achIDPlanning,"HVAC_Schedule0");
		sprintf((PSZ)planningPtrH0->achName,"HVAC_Schedule0");
		DevIO::kit::TimeZone::DayAutoPtr dayPtr;
		dayPtr.put() = DevIOTimeZoneAllocDay();
		dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod1(DevIOTimeZoneAllocTimePeriod());
		//"3001,3002,3003,3004"
		strcpy((PSZ)timePeriod1->achIDTimePeriod,(convert2string(start)+","+convert2string(start+1)+","+convert2string(start+2)+","+convert2string(start+3)).c_str());
		strcpy((PSZ)timePeriod1->achName,"Schedule0_Filling_Comfort");
		timePeriod1->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start))].val.c_str()); 
		timePeriod1->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+1))].val.c_str());
		timePeriod1->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+2))].val.c_str());
		timePeriod1->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+3))].val.c_str());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod1.release());

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod2(DevIOTimeZoneAllocTimePeriod());
		//"3003,3004,3005,3006"
		strcpy((PSZ)timePeriod2->achIDTimePeriod,(convert2string(start+2)+","+convert2string(start+3)+","+convert2string(start+4)+","+convert2string(start+5)).c_str());
		strcpy((PSZ)timePeriod2->achName,"Schedule0_Comfort_Vacancy");
		timePeriod2->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+2))].val.c_str());
		timePeriod2->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+3))].val.c_str());
		timePeriod2->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+4))].val.c_str());
		timePeriod2->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+5))].val.c_str());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod2.release());
		DevIOTimeZoneAddPlanningDay(planningPtrH0.get(), dayPtr.release());
		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtrH0.release());

		DevIO::kit::TimeZone::PlanningAutoPtr planningPtrH1(DevIOTimeZoneAllocPlanning());
		//"3007-3012"
		strcpy((PSZ)planningPtrH1->achAddress,(convert2string(start+6)+"-"+convert2string(start+11)).c_str());
		sprintf((PSZ)planningPtrH1->achIDPlanning,"HVAC_Schedule1");
		sprintf((PSZ)planningPtrH1->achName,"HVAC_Schedule1");
		dayPtr.put() = DevIOTimeZoneAllocDay();
		dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod3(DevIOTimeZoneAllocTimePeriod());
		//"3007,3008,3009,3010"
		strcpy((PSZ)timePeriod3->achIDTimePeriod,(convert2string(start+6)+","+convert2string(start+7)+","+convert2string(start+8)+","+convert2string(start+9)).c_str());
		strcpy((PSZ)timePeriod3->achName,"Schedule1_Filling_Comfort");
		timePeriod3->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+6))].val.c_str());
		timePeriod3->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+7))].val.c_str());
		timePeriod3->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+8))].val.c_str());
		timePeriod3->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+9))].val.c_str());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod3.release());

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod4(DevIOTimeZoneAllocTimePeriod());
		//"3009,3010,3011,3012"
		strcpy((PSZ)timePeriod4->achIDTimePeriod,(convert2string(start+8)+","+convert2string(start+9)+","+convert2string(start+10)+","+convert2string(start+11)).c_str());
		strcpy((PSZ)timePeriod4->achName,"Schedule1_Comfort_Vacancy");
		timePeriod4->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+8))].val.c_str());
		timePeriod4->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+9))].val.c_str());
		timePeriod4->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+10))].val.c_str());
		timePeriod4->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+11))].val.c_str());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod4.release());
		DevIOTimeZoneAddPlanningDay(planningPtrH1.get(), dayPtr.release());
		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtrH1.release());

		DevIO::kit::TimeZone::PlanningAutoPtr planningPtr(DevIOTimeZoneAllocPlanning());
		//"3013-3019"
		strcpy((PSZ)planningPtr->achAddress,(convert2string(start+12)+"-"+convert2string(start+18)).c_str());
		sprintf((PSZ)planningPtr->achIDPlanning,"HVAC_Week");
		sprintf((PSZ)planningPtr->achName,"HVAC_Week");
		strcpy((PSZ)planningPtr->achOffPeriodValue,"None");

		for(int i=start+12;i<start+19;i++)
		{
			std::stringstream ss;
			ss << i;
			DevIO::kit::TimeZone::DayAutoPtr wdayPtr;
			wdayPtr.put() = DevIOTimeZoneAllocDay();
			if(i == start+12)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_MONDAY;
			else if(i == start+13)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_TUESDAY;
			else if(i == start+14)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY;
			else if(i == start+15)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_THURSDAY;
			else if(i == start+16)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_FRIDAY;
			else if(i == start+17)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SATURDAY;
			else if(i == start+18)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;

			DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod(DevIOTimeZoneAllocTimePeriod());
			strcpy((PSZ)timePeriod->achIDTimePeriod,ss.str().c_str());
			strcpy((PSZ)timePeriod->achName,GetWeekDay(wdayPtr->eIDDay).c_str());
			int ival = atoi(subAction.m_response.elems[GetModbusMCXAddr(ss.str())].val.c_str());
			switch(ival)
			{
				case 0:
					strcpy((PSZ)timePeriod->achInPeriodValue,"Schedule0");
					break;
				case 1:
					strcpy((PSZ)timePeriod->achInPeriodValue,"Schedule1");
					break;
				default:
					strcpy((PSZ)timePeriod->achInPeriodValue,"None");
					break;
			}
			timePeriod->usStartHour = 0;
			timePeriod->usStartMinute = 0;
			timePeriod->usStopHour = 23;
			timePeriod->usStopMinute = 59;
			DevIOTimeZoneAddDayTimePeriod(wdayPtr.get(), timePeriod.release());
			DevIOTimeZoneAddPlanningDay(planningPtr.get(), wdayPtr.release());
		}
		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtr.release());
	}
	return NextAction();
}

Action::Result ActionReadPlannings::subActionReadLight(Result subActionResult, ActionReadLight & subAction)
{
	if(subActionResult != Completed )
	{
		setState(DEVIO_NO_OK);
		return Failed;
	}
	if(subAction.checkResponse())
	{
		int start = getstartAddress(subAction.m_Query);
		DevIO::kit::TimeZone::PlanningAutoPtr planningPtrH0(DevIOTimeZoneAllocPlanning());
		//"3112-3119"
		strcpy((PSZ)planningPtrH0->achAddress,(convert2string(start)+"-"+convert2string(start+7)).c_str());
		//"Lighting(numéro)_Schedule0"
		sprintf((PSZ)planningPtrH0->achIDPlanning,("Lighting"+convert2string(currentNumberLight)+"_Schedule0").c_str());
		sprintf((PSZ)planningPtrH0->achName,("Lighting"+convert2string(currentNumberLight)+"_Schedule0").c_str());
		DevIO::kit::TimeZone::DayAutoPtr dayPtr;
		dayPtr.put() = DevIOTimeZoneAllocDay();
		dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod1(DevIOTimeZoneAllocTimePeriod());
		//"3112,3113,3114,3115"
		strcpy((PSZ)timePeriod1->achIDTimePeriod,(convert2string(start)+","+convert2string(start+1)+","+convert2string(start+2)+","+convert2string(start+3)).c_str());
		strcpy((PSZ)timePeriod1->achName,"Schedule0_Start1_Stop1");
		timePeriod1->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start))].val.c_str());
		timePeriod1->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+1))].val.c_str());
		timePeriod1->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+2))].val.c_str());
		timePeriod1->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+3))].val.c_str());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod1.release());

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod2(DevIOTimeZoneAllocTimePeriod());
		//"3116,3117,3118,3119"
		strcpy((PSZ)timePeriod2->achIDTimePeriod,(convert2string(start+4)+","+convert2string(start+5)+","+convert2string(start+6)+","+convert2string(start+7)).c_str());
		strcpy((PSZ)timePeriod2->achName,"Schedule0_Start2_Stop2");
		timePeriod2->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+4))].val.c_str());
		timePeriod2->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+5))].val.c_str());
		timePeriod2->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+6))].val.c_str());
		timePeriod2->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+7))].val.c_str());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod2.release());
		DevIOTimeZoneAddPlanningDay(planningPtrH0.get(), dayPtr.release());
		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtrH0.release());

		DevIO::kit::TimeZone::PlanningAutoPtr planningPtrH1(DevIOTimeZoneAllocPlanning());
		//"3120-3127"
		strcpy((PSZ)planningPtrH1->achAddress,(convert2string(start+8)+"-"+convert2string(start+15)).c_str());
		//"Lighting(numéro)_Schedule1"
		sprintf((PSZ)planningPtrH1->achIDPlanning,("Lighting"+convert2string(currentNumberLight)+"_Schedule1").c_str());
		sprintf((PSZ)planningPtrH1->achName,("Lighting"+convert2string(currentNumberLight)+"_Schedule1").c_str());
		dayPtr.put() = DevIOTimeZoneAllocDay();
		dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod3(DevIOTimeZoneAllocTimePeriod());
		//"3120,3121,3122,3123"
		strcpy((PSZ)timePeriod3->achIDTimePeriod,(convert2string(start+8)+","+convert2string(start+9)+","+convert2string(start+10)+","+convert2string(start+11)).c_str());
		strcpy((PSZ)timePeriod3->achName,"Schedule1_Start1_Stop1");
		timePeriod3->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+8))].val.c_str());
		timePeriod3->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+9))].val.c_str());
		timePeriod3->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+10))].val.c_str());
		timePeriod3->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+11))].val.c_str());

		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod3.release());

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod4(DevIOTimeZoneAllocTimePeriod());
		//"3124,3125,3126,3127"
		strcpy((PSZ)timePeriod4->achIDTimePeriod,(convert2string(start+12)+","+convert2string(start+13)+","+convert2string(start+14)+","+convert2string(start+15)).c_str());
		strcpy((PSZ)timePeriod4->achName,"Schedule1_Start2_Stop2");
		timePeriod4->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+12))].val.c_str());
		timePeriod4->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+13))].val.c_str());
		timePeriod4->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+14))].val.c_str());
		timePeriod4->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+15))].val.c_str());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod4.release());
		DevIOTimeZoneAddPlanningDay(planningPtrH1.get(), dayPtr.release());
		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtrH1.release());

		DevIO::kit::TimeZone::PlanningAutoPtr planningPtr(DevIOTimeZoneAllocPlanning());
		//"3128-3134"
		strcpy((PSZ)planningPtr->achAddress,(convert2string(start+16)+"-"+convert2string(start+22)).c_str());
		//"Lighting(numéro)_Week"
		sprintf((PSZ)planningPtr->achIDPlanning,("Lighting"+convert2string(currentNumberLight)+"_Week").c_str());
		sprintf((PSZ)planningPtr->achName,("Lighting"+convert2string(currentNumberLight)+"_Week").c_str());
		strcpy((PSZ)planningPtr->achOffPeriodValue,"None");

		for(int i=start+16;i<start+23;i++)
		{
			std::stringstream ss;
			ss << i;
			DevIO::kit::TimeZone::DayAutoPtr wdayPtr;
			wdayPtr.put() = DevIOTimeZoneAllocDay();
			if(i == start+16)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_MONDAY;
			else if(i == start+17)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_TUESDAY;
			else if(i == start+18)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY;
			else if(i == start+19)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_THURSDAY;
			else if(i == start+20)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_FRIDAY;
			else if(i == start+21)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SATURDAY;
			else if(i == start+22)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;

			DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod(DevIOTimeZoneAllocTimePeriod());
			strcpy((PSZ)timePeriod->achIDTimePeriod,ss.str().c_str());
			strcpy((PSZ)timePeriod->achName,GetWeekDay(wdayPtr->eIDDay).c_str());
			int ival = atoi(subAction.m_response.elems[GetModbusMCXAddr(ss.str())].val.c_str());
			switch(ival)
			{
				case 0:
					strcpy((PSZ)timePeriod->achInPeriodValue,"Schedule0");
					break;
				case 1:
					strcpy((PSZ)timePeriod->achInPeriodValue,"Schedule1");
					break;
				default:
					strcpy((PSZ)timePeriod->achInPeriodValue,"None");
					break;
			}
			timePeriod->usStartHour = 0;
			timePeriod->usStartMinute = 0;
			timePeriod->usStopHour = 23;
			timePeriod->usStopMinute = 59;
			DevIOTimeZoneAddDayTimePeriod(wdayPtr.get(), timePeriod.release());
			DevIOTimeZoneAddPlanningDay(planningPtr.get(), wdayPtr.release());
		}

		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtr.release());
	}
	return NextAction();
}

Action::Result ActionReadPlannings::subActionReadMiscellaneous(Result subActionResult, ActionReadMiscellaneous & subAction)
{
	if(subActionResult != Completed )
	{
		setState(DEVIO_NO_OK);
		return Failed;
	}
	if(subAction.checkResponse())
	{
		int start = getstartAddress(subAction.m_Query);
		DevIO::kit::TimeZone::PlanningAutoPtr planningPtrH0(DevIOTimeZoneAllocPlanning());
		strcpy((PSZ)planningPtrH0->achAddress,(convert2string(start)+"-"+convert2string(start+7)).c_str());
		sprintf((PSZ)planningPtrH0->achIDPlanning,("Misc"+convert2string(currentNumberMiscellaneous)+"_Schedule0").c_str());
		sprintf((PSZ)planningPtrH0->achName,("Misc"+convert2string(currentNumberMiscellaneous)+"_Schedule0").c_str());
		DevIO::kit::TimeZone::DayAutoPtr dayPtr;
		dayPtr.put() = DevIOTimeZoneAllocDay();
		dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod1(DevIOTimeZoneAllocTimePeriod());
		strcpy((PSZ)timePeriod1->achIDTimePeriod,(convert2string(start)+","+convert2string(start+1)+","+convert2string(start+2)+","+convert2string(start+3)).c_str());
		strcpy((PSZ)timePeriod1->achName,"Schedule0_Start1_Stop1");
		timePeriod1->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start))].val.c_str());
		timePeriod1->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+1))].val.c_str());
		timePeriod1->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+2))].val.c_str());
		timePeriod1->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+3))].val.c_str());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod1.release());

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod2(DevIOTimeZoneAllocTimePeriod());
		strcpy((PSZ)timePeriod2->achIDTimePeriod,(convert2string(start+4)+","+convert2string(start+5)+","+convert2string(start+6)+","+convert2string(start+7)).c_str());
		strcpy((PSZ)timePeriod2->achName,"Schedule0_Start2_Stop2");
		timePeriod2->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+4))].val.c_str());
		timePeriod2->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+5))].val.c_str());
		timePeriod2->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+6))].val.c_str());
		timePeriod2->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+7))].val.c_str());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod2.release());
		DevIOTimeZoneAddPlanningDay(planningPtrH0.get(), dayPtr.release());
		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtrH0.release());

		DevIO::kit::TimeZone::PlanningAutoPtr planningPtrH1(DevIOTimeZoneAllocPlanning());
		strcpy((PSZ)planningPtrH1->achAddress,(convert2string(start+8)+"-"+convert2string(start+15)).c_str());
		sprintf((PSZ)planningPtrH1->achIDPlanning,("Misc"+convert2string(currentNumberMiscellaneous)+"_Schedule1").c_str());
		sprintf((PSZ)planningPtrH1->achName,("Misc"+convert2string(currentNumberMiscellaneous)+"_Schedule1").c_str());
		dayPtr.put() = DevIOTimeZoneAllocDay();
		dayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod3(DevIOTimeZoneAllocTimePeriod());
		strcpy((PSZ)timePeriod3->achIDTimePeriod,(convert2string(start+8)+","+convert2string(start+9)+","+convert2string(start+10)+","+convert2string(start+11)).c_str());
		strcpy((PSZ)timePeriod3->achName,"Schedule1_Start1_Stop1");
		timePeriod3->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+8))].val.c_str());
		timePeriod3->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+9))].val.c_str());
		timePeriod3->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+10))].val.c_str());
		timePeriod3->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+11))].val.c_str());

		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod3.release());

		DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod4(DevIOTimeZoneAllocTimePeriod());
		strcpy((PSZ)timePeriod4->achIDTimePeriod,(convert2string(start+12)+","+convert2string(start+13)+","+convert2string(start+14)+","+convert2string(start+15)).c_str());
		strcpy((PSZ)timePeriod4->achName,"Schedule1_Start2_Stop2");
		timePeriod4->usStartHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+12))].val.c_str());
		timePeriod4->usStartMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+13))].val.c_str());
		timePeriod4->usStopHour = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+14))].val.c_str());
		timePeriod4->usStopMinute = atoi(subAction.m_response.elems[GetModbusMCXAddr(convert2string(start+15))].val.c_str());
		DevIOTimeZoneAddDayTimePeriod(dayPtr.get(), timePeriod4.release());
		DevIOTimeZoneAddPlanningDay(planningPtrH1.get(), dayPtr.release());
		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtrH1.release());

		DevIO::kit::TimeZone::PlanningAutoPtr planningPtr(DevIOTimeZoneAllocPlanning());
		strcpy((PSZ)planningPtr->achAddress,(convert2string(start+16)+"-"+convert2string(start+22)).c_str());
		sprintf((PSZ)planningPtr->achIDPlanning,("Misc"+convert2string(currentNumberMiscellaneous)+"_Week").c_str());
		sprintf((PSZ)planningPtr->achName,("Misc"+convert2string(currentNumberMiscellaneous)+"_Week").c_str());
		strcpy((PSZ)planningPtr->achOffPeriodValue,"None");

		for(int i=start+16;i<start+23;i++)
		{
			std::stringstream ss;
			ss << i;
			DevIO::kit::TimeZone::DayAutoPtr wdayPtr;
			wdayPtr.put() = DevIOTimeZoneAllocDay();
			if(i == start+16)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_MONDAY;
			else if(i == start+17)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_TUESDAY;
			else if(i == start+18)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY;
			else if(i == start+19)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_THURSDAY;
			else if(i == start+20)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_FRIDAY;
			else if(i == start+21)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SATURDAY;
			else if(i == start+22)
				wdayPtr->eIDDay = DEVIO_TIME_ZONE_ID_DAY_SUNDAY;

			DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod(DevIOTimeZoneAllocTimePeriod());
			strcpy((PSZ)timePeriod->achIDTimePeriod,ss.str().c_str());
			strcpy((PSZ)timePeriod->achName,GetWeekDay(wdayPtr->eIDDay).c_str());
			int ival = atoi(subAction.m_response.elems[GetModbusMCXAddr(ss.str())].val.c_str());
			switch(ival)
			{
				case 0:
					strcpy((PSZ)timePeriod->achInPeriodValue,"Schedule0");
					break;
				case 1:
					strcpy((PSZ)timePeriod->achInPeriodValue,"Schedule1");
					break;
				default:
					strcpy((PSZ)timePeriod->achInPeriodValue,"None");
					break;
			}
			timePeriod->usStartHour = 0;
			timePeriod->usStartMinute = 0;
			timePeriod->usStopHour = 23;
			timePeriod->usStopMinute = 59;
			DevIOTimeZoneAddDayTimePeriod(wdayPtr.get(), timePeriod.release());
			DevIOTimeZoneAddPlanningDay(planningPtr.get(), wdayPtr.release());
		}

		DevIOTimeZoneAddPlanning(m_fileOrder.get(), planningPtr.release());
	}
	return NextAction();
}

Action::Result ActionReadPlannings::subActionReadBankHolidays(Result subActionResult, ActionReadBankHolidays & subAction)
{
	if(subActionResult != Completed )
	{
		setState(DEVIO_NO_OK);
		return Failed;
	}
	if(subAction.checkResponse())
	{
		int jour = 1;
		int start = getstartAddress(subAction.m_Query);
		for(int i=start;i<start+21;i=i+2)
		{
			std::stringstream ssId,ssJour,ssMois,ssName;
			ssJour << i;
			ssMois << (i+1);
			ssId << ssJour.str() << ',' << ssMois.str();
			ssName << "Bank_Holiday" << jour;
			DevIO::kit::TimeZone::ExceptionDayAutoPtr  ExceptionDayPtr(DevIOTimeZoneAllocExceptionDay());
			strcpy((PSZ)ExceptionDayPtr->achIDExceptionDay,ssId.str().c_str());
			strcpy((PSZ)ExceptionDayPtr->achName,ssName.str().c_str());
			ExceptionDayPtr->usDay = atoi(subAction.m_response.elems[GetModbusMCXAddr(ssJour.str())].val.c_str());
			ExceptionDayPtr->usMonth = atoi(subAction.m_response.elems[GetModbusMCXAddr(ssMois.str())].val.c_str());
			DevIOTimeZoneAddExceptionDay(m_fileOrder.get(), ExceptionDayPtr.release());
			jour++;
		}
	}
	return NextAction();
}


} }
