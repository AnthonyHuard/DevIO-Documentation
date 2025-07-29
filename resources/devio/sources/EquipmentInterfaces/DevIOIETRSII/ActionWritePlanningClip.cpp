#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251)
#endif

#include <windows.h>
#include <wchar.h>
#include "ActionWritePlanningClip.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "Interface.h"
#include "AdressTrsii.h"
#include "EventRetry.h"
#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE {

ActionWritePlanningClip::ActionWritePlanningClip( Equipment &equipment, DevIO::kit::TimeZone::FileOrderAutoPtr & fileOrder)
	: ActionTRSII( equipment ),
		m_fileOrder(fileOrder)
{
}

std::string ActionWritePlanningClip::traceName() const
{
	return "Writing Planning for CLIP equipments";
}

Action::Result ActionWritePlanningClip::start()
{
	BOOL exptionFound(false);
	PDEVIO_TIME_ZONE_PLANNING planning = m_fileOrder->pFirstPlanning;

	while ( planning )
	{
		PDEVIO_TIME_ZONE_DAY day = planning->pFirstDay;
		std::string numBoucle, numRess;
		std::string tabJour[9], tabEx[41];
		bool test1(false), test2(false);

		numBoucle = planning->achIDPlanning;
		numRess = planning->achName;

		if( Interface::global().isWit() )
		{
			if( numRess.find( "(PH" ) != std::string::npos )
			{
				numRess = numRess.substr(0, numRess.find( "(PH" ));
			}
		}

		std::ostringstream oss, ossExp1, ossExp2;
		oss << "PB!" << m_equipment.getSeparateur() << numBoucle
					 << m_equipment.getSeparateur() << numRess
					 << m_equipment.getSeparateur();

		if( !exptionFound )
		{
			ossExp1 << "PE!" << m_equipment.getSeparateur() << "1"
							<< m_equipment.getSeparateur();
			ossExp2 << "PE!" << m_equipment.getSeparateur() << "2"
							<< m_equipment.getSeparateur();
		}

		m_trame = oss.str(); // sauvegarder la trame de commande de chaque boucle (PB!<09>NumBoucle<09>NumRess<09>HHMM<09>HHMM..........)
		oss.str("");

		while (day)
		{
			PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod = day->pFirstTimePeriod;
			std::string trame2;

			while ( timePeriod )
			{
				std::ostringstream oss2; //HHMM<09>HHMM<09>
				oss2  << std::setfill('0') << std::setw(2) << timePeriod->usStartHour
					  << std::setfill('0') << std::setw(2) << timePeriod->usStartMinute
					  << m_equipment.getSeparateur()
					  << std::setfill('0') << std::setw(2) << timePeriod->usStopHour
				      << std::setfill('0') << std::setw(2) << timePeriod->usStopMinute
					  << m_equipment.getSeparateur();

				tabJour[day->eIDDay] = oss2.str(); // Tab de 0 a 6 ( du dimanche au lundi)
				timePeriod = timePeriod->pNextTimePeriod;
			}
			day = day->pNextDay;
		}

		PDEVIO_TIME_ZONE_EXCEPTION_PERIOD exceptionPeriod = planning->pFirstExceptionPeriod;

		while ( exceptionPeriod )
		{
			std::string listEx;
			listEx = exceptionPeriod->achName;

			if( !exptionFound )
			{
				std::string numList, numEx;
				std::ostringstream oss4;

				numList = listEx.substr(0,listEx.find("_"));
				numList = numList.substr(numList.find("t")+1); 				//  numListe=01; liste exception Num "01"

				numEx = listEx.substr(listEx.rfind("_")+1);
				numEx = numEx.substr(numEx.rfind("t")+1);  				// numExep = 02 ; Exception numéro "02" ( 20 exception pour chaque liste)
			

				//JJMM<09>NBRJOURS<09>
				oss4 << std::setfill('0') << std::setw(2) << exceptionPeriod->usStartDay << std::setfill('0') << std::setw(2) << exceptionPeriod->usStartMonth
					 << m_equipment.getSeparateur()
					 << std::setfill('0') << std::setw(3)
					 << getUlTime(exceptionPeriod->usStartMonth, exceptionPeriod->usStopMonth, exceptionPeriod->usStartDay,exceptionPeriod->usStopDay )
					 << m_equipment.getSeparateur();

				std::istringstream iss;
				int iNumList, iNumExcep;

				iss.str(numList); iss >> iNumList;
				iss.clear();
				iss.str(numEx); iss >> iNumExcep;// i=1 ( Si i=1 la liste d'éxception de 1 a 20 et si i=2 la liste d'éxception de 21 a 40  )
				
				if(iNumList == 2)
				{
					iNumExcep += 20;
					tabEx[iNumExcep] = oss4.str();	
				}
				else if(iNumList == 1)
				{
					tabEx[iNumExcep] = oss4.str();
				}
			}

			if(! test1 || ! test2) // Les heures de debut et de fin des exception se répétent pour chaque liste d'exception
			{
				PDEVIO_TIME_ZONE_DAY dayEx = exceptionPeriod->pFirstDay;

				while (dayEx)
				{
					PDEVIO_TIME_ZONE_TIME_PERIOD timePeriodEx = dayEx->pFirstTimePeriod;

					while ( timePeriodEx )
					{
						std::ostringstream oss3;

						oss3  << std::setfill('0') << std::setw(2) << timePeriodEx->usStartHour  //HHMM<09>HHMM<09>
							  << std::setfill('0') << std::setw(2) << timePeriodEx->usStartMinute
							  << m_equipment.getSeparateur()
							  << std::setfill('0') << std::setw(2) << timePeriodEx->usStopHour
							  << std::setfill('0') << std::setw(2) << timePeriodEx->usStopMinute
							  << m_equipment.getSeparateur();

						if ( listEx.substr(0,5) == "List1") //HeureDebutetFin de la liste d'exception 1
						{
							tabJour[7] = oss3.str();
							test1=true;
						}
						else if ( listEx.substr(0,5) == "List2") //HeureDebutetFin de la liste d'exception 2
						{
							tabJour[8] = oss3.str();
							test2=true;
						}

						timePeriodEx = timePeriodEx->pNextTimePeriod;
					}
					dayEx = dayEx->pNextDay;
				}
			}
			exceptionPeriod = exceptionPeriod->pNextExceptionPeriod;
		}

		for ( int i = 1 ; i <= 6 ; ++i) // LUNDI jusqu'a VENDREDI
			oss << tabJour[i];

		m_trame += oss.str();
		m_trame += tabJour[0]; //DIMANCHE
		m_trame += tabJour[7]; //Exception 1
		m_trame += tabJour[8]; //Exception 2

		if( !exptionFound )
		{
			m_trameExcep1 += ossExp1.str();
			m_trameExcep2 += ossExp2.str();

			for( int i=1; i < 41; i++)
			{
				if( i<=20 )
				{
					m_trameExcep1 += tabEx[i];
				}
				else
				{
					m_trameExcep2 += tabEx[i];
				}
			}
			exptionFound = true;
		}

		m_listPb.push_back(m_trame);
		m_trame="";
		planning = planning->pNextPlanning; //Planning suivant
	}
	//************ Action PB! ********************************************
	m_actionWritePb.reset( new ActionWritePB(m_equipment,m_listPb.back()) );
	m_listPb.pop_back();
	return startSubAction( castDevIOSharedPtr(m_actionWritePb) );
}

//**********************************************************************************
Action::Result ActionWritePlanningClip::processEvent(const EventEndSubAction & event)
{
	if ( event.result == Failed )
	{
		return Failed;
	}

	if(m_actionWritePb.get())
	{
		m_actionWritePb.reset();

		while (m_listPb.size()>0)
		{
			m_actionWritePb.reset( new ActionWritePB(m_equipment,m_listPb.back()) );
			m_listPb.pop_back();
			return startSubAction( castDevIOSharedPtr(m_actionWritePb) );
		}

		if( m_trameExcep1 != "" && m_trameExcep2 != "")
		{
			m_actionWritePe.reset( new ActionWritePE(m_equipment, m_trameExcep1) );
			m_trameExcep1 ="";
			return startSubAction( castDevIOSharedPtr(m_actionWritePe) );
		}
	}

	if(m_actionWritePe.get())
	{
		m_actionWritePe.reset();

		if(  m_trameExcep2 != "")
		{
			m_actionWritePe.reset( new ActionWritePE(m_equipment, m_trameExcep2) );
			m_trameExcep2 ="";
			return startSubAction( castDevIOSharedPtr(m_actionWritePe) );
		}
	}
	return Completed;
}

time_t ActionWritePlanningClip::getUlTime(int startMonth, int stopMonth, int startDay, int stopDay)
{
	struct tm sTimeStart;
	struct tm sTimeStop;
	memset( &sTimeStart, 0, sizeof( sTimeStart ));
	memset( &sTimeStop, 0, sizeof( sTimeStop ));

	sTimeStart.tm_mday	= startDay;
	sTimeStart.tm_mon	= startMonth-1;
	sTimeStart.tm_year	= (14+2000)-1900;
	sTimeStart.tm_hour	= 0;
	sTimeStart.tm_min	= 0;
	sTimeStart.tm_sec	= 0;
	sTimeStart.tm_isdst = -1;

	sTimeStop.tm_mday	= stopDay;
	sTimeStop.tm_mon	= stopMonth-1;
	sTimeStop.tm_year	= (14+2000)-1900;
	sTimeStop.tm_hour	= 0;
	sTimeStop.tm_min	= 0;
	sTimeStop.tm_sec	= 0;
	sTimeStop.tm_isdst	= -1;

	return(((mktime( &sTimeStop )-mktime( &sTimeStart))/3600)/24); // retourn le nombre de jours
}

}}