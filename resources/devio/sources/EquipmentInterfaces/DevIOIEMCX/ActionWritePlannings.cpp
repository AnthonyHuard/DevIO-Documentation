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
#include "ActionWritePlannings.h"
#include "Equipment.h"

namespace DevIO { namespace MCXIE {

// class ActionWritePlannings

ActionWritePlannings::ActionWritePlannings(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_FILE> fileRequest)
	: ActionReadWritePlannings( equipment, fileRequest )
	, m_planningFileName( (PCSTR) fileRequest->sFile.aucDirFileSource )
	, m_pCurrentPlanning( NULL )
	, m_pCurrentExceptionDay( NULL )
	, m_Query("")
{
}

std::string ActionWritePlannings::traceName() const
{
	return "writing Plannings";
}

Action::Result ActionWritePlannings::start()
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
	m_pCurrentPlanning = m_fileOrder->pFirstPlanning;
	m_pCurrentExceptionDay = m_fileOrder->pFirstExceptionDay;
	if(!EncodePlanningPartToSend())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): No Data to write in planning file \"%s\"")
			% m_equipment.id
			% m_planningFileName;
		setState( DEVIO_NO_DATA ); 
		return Failed;
	}

	return startSubAction(new ActionWritePlanning(m_equipment,m_Query) , this, &ActionWritePlannings::subActionWritePlanning);
}

extern unsigned int GetModbusMCXAddrInInt(std::string addr);

bool ActionWritePlannings::EncodePlanningPartToSend()
{
	unsigned int countAddr=0;
	std::stringstream ss;
	if(m_pCurrentPlanning)
	{
		std::string name = m_pCurrentPlanning->achName;
		std::string Id = m_pCurrentPlanning->achAddress;
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s):ActionWritePlannings encoding planning \"%s\" @:%s")
			% m_equipment.id
			% name
			% Id;
		PDEVIO_TIME_ZONE_DAY pDay = m_pCurrentPlanning->pFirstDay;
		while(pDay)
		{
			if(pDay->eIDDay == DEVIO_TIME_ZONE_ID_DAY_EVERYDAY)
			{
				PDEVIO_TIME_ZONE_TIME_PERIOD pPeriod = pDay->pFirstTimePeriod;
				while(pPeriod)
				{
					std::string IdPeriod = pPeriod->achIDTimePeriod;
					std::string namePeriod = pPeriod->achName;

					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n	Equipment(%s):ActionWritePlannings encoding period \"%s\" @:%s")
						% m_equipment.id
						% namePeriod
						% IdPeriod;

					std::size_t found = IdPeriod.find(",");
					std::string addr;
					if (found == std::string::npos)
						return false;
					std::string addrStartHour = IdPeriod.substr(0,found);
					addr = IdPeriod.substr(found+1);
					found = addr.find(",");
					if (found == std::string::npos)
						return false;
					std::string addrStartMinute = addr.substr(0,found);
					addr = addr.substr(found+1);
					found = addr.find(",");
					if (found == std::string::npos)
						return false;
					std::string addrStopHour = addr.substr(0,found);
					std::string addrStopMinute = addr.substr(found+1);

					ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << GetModbusMCXAddrInInt(addrStartHour);
					ss << "&len" << std::dec << countAddr << "=0x2";
					ss << "&val" << std::dec << countAddr << "=" << pPeriod->usStartHour;
					countAddr++;
					ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << GetModbusMCXAddrInInt(addrStartMinute);
					ss << "&len" << std::dec << countAddr << "=0x2";
					ss << "&val" << std::dec << countAddr << "=" << pPeriod->usStartMinute;
					countAddr++;
					ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << GetModbusMCXAddrInInt(addrStopHour);
					ss << "&len" << std::dec << countAddr << "=0x2";
					ss << "&val" << std::dec << countAddr << "=" << pPeriod->usStopHour;
					countAddr++;
					ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << GetModbusMCXAddrInInt(addrStopMinute);
					ss << "&len" << std::dec << countAddr << "=0x2";
					ss << "&val" << std::dec << countAddr << "=" << pPeriod->usStopMinute;
					countAddr++;
					pPeriod = pPeriod->pNextTimePeriod;
				}
			}
			else
			{
				std::string nameDay = "";
				switch(pDay->eIDDay)
				{
					case DEVIO_TIME_ZONE_ID_DAY_SUNDAY:
						nameDay = "Dimanche";
						break;
					case DEVIO_TIME_ZONE_ID_DAY_MONDAY:
						nameDay = "Lundi";
						break;		
					case DEVIO_TIME_ZONE_ID_DAY_TUESDAY:
						nameDay = "Mardi";
						break;			
					case DEVIO_TIME_ZONE_ID_DAY_WEDNESDAY:
						nameDay = "Mercredi";
						break;			
					case DEVIO_TIME_ZONE_ID_DAY_THURSDAY:
						nameDay = "Jeudi";
						break;			
					case DEVIO_TIME_ZONE_ID_DAY_FRIDAY:
						nameDay = "Vendredi";
						break;			
					case DEVIO_TIME_ZONE_ID_DAY_SATURDAY:
						nameDay = "Samedi";
						break;			
				}	
				PDEVIO_TIME_ZONE_TIME_PERIOD pPeriod = pDay->pFirstTimePeriod;
				if(pPeriod)
				{
					std::string IdPeriod = pPeriod->achIDTimePeriod;
					std::string InPeriodValue = pPeriod->achInPeriodValue;

					DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n	Equipment(%s):ActionWritePlannings encoding %s InPeriodValue=%s")
						% m_equipment.id
						% nameDay
						% InPeriodValue;

					int ival;
					if(InPeriodValue == "Schedule0")
						ival = 0;
					else if(InPeriodValue == "Schedule1")
						ival = 1;
					else
						ival = 2;
					ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << GetModbusMCXAddrInInt(IdPeriod);
					ss << "&len" << std::dec << countAddr << "=0x2";
					ss << "&val" << std::dec << countAddr << "=" << ival;
					countAddr++;
				}
			}
			pDay = pDay->pNextDay;
		}
		m_Query = ss.str();
		return true;
	}
	else if(m_pCurrentExceptionDay)
	{
		while(m_pCurrentExceptionDay)
		{
			std::string IdDay = m_pCurrentExceptionDay->achIDExceptionDay;
			std::string nameDay = m_pCurrentExceptionDay->achName;
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s):ActionWritePlannings encoding ExceptionDay \"%s\" @:%s")
			% m_equipment.id
			% nameDay
			% IdDay;
			std::size_t found = IdDay.find(",");
			if(found == std::string::npos)
				return false;
			std::string addrDay = IdDay.substr(0,found);
			std::string addrMonth = IdDay.substr(found+1);
			ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << GetModbusMCXAddrInInt(addrDay);
			ss << "&len" << std::dec << countAddr << "=0x2";
			ss << "&val" << std::dec << countAddr << "=" << m_pCurrentExceptionDay->usDay;
			countAddr++;
			ss << "&addr" << std::dec << countAddr << "=0x" << std::hex << GetModbusMCXAddrInInt(addrMonth);
			ss << "&len" << std::dec << countAddr << "=0x2";
			ss << "&val" << std::dec << countAddr << "=" << m_pCurrentExceptionDay->usMonth;
			countAddr++;

			m_pCurrentExceptionDay = m_pCurrentExceptionDay->pNextExceptionDay;
		}
		m_Query = ss.str();
		return true;
	}
	return false;
}

Action::Result ActionWritePlannings::subActionWritePlanning(Result subActionResult, ActionWritePlanning & subAction)
{
	if(subActionResult != Completed )
	{
		setState(DEVIO_NO_OK);
		return Failed;
	}
	if(!subAction.checkResponse())
	{
		setState(DEVIO_BAD_PARAMETERS);
		return Failed;
	}
	if(m_pCurrentPlanning)
	{	
		m_pCurrentPlanning = m_pCurrentPlanning->pNextPlanning;
	}
	if(EncodePlanningPartToSend())
	{
		return startSubAction(new ActionWritePlanning(m_equipment,m_Query) , this, &ActionWritePlannings::subActionWritePlanning);
	}
	setState(DEVIO_OK);
	return Completed;
}
	

} }