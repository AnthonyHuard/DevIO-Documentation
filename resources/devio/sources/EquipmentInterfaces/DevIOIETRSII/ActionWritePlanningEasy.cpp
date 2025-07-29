#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251)
#endif

#include <windows.h>
#include <wchar.h>
#include "ActionWritePlanningEasy.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"
#include "Interface.h"
#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE {

ActionWritePlanningEasy::ActionWritePlanningEasy( Equipment &equipment, DevIO::kit::TimeZone::FileOrderAutoPtr & fileOrder)
	: ActionTRSII( equipment ),
		m_fileOrder(fileOrder)
{
}


std::string ActionWritePlanningEasy::traceName() const
{
	return "Writing Planning for EASY equipments";
}


Action::Result ActionWritePlanningEasy::start()
{
	PDEVIO_TIME_ZONE_PLANNING planning = m_fileOrder->pFirstPlanning;

	while ( planning )
	{
		std::string m_numRess = planning->achAddress;
		PDEVIO_TIME_ZONE_DAY day = planning->pFirstDay;
		
		while (day)
		{
			m_test =0; //Initialiser la variable pour chaque Day
			m_trame += "Index.";
			m_trame += setJour(day->eIDDay);
			m_trame +="=";

			PDEVIO_TIME_ZONE_TIME_PERIOD timePeriod = day->pFirstTimePeriod;
			std::string trame2;

			while ( timePeriod )
			{
				std::ostringstream oss3;
				oss3 << timePeriod->achInPeriodValue;
			
				trame2+= constructInfo(timePeriod->usStartHour, timePeriod->usStartMinute, 
										timePeriod->usStopHour, timePeriod->usStopMinute,
										oss3.str());
				if(m_trameLabel.find(oss3.str()) == std::string::npos)
				{
					if (Interface::global().isWit())
					{
						std::string label = oss3.str();
						label = label.replace(0,7,"Index.P");
						m_trameLabel += label;
					}
					else
					{
						m_trameLabel += oss3.str();
					}
					m_trameLabel += m_equipment.getSeparateur();
				}

				timePeriod = timePeriod->pNextTimePeriod;
			}

			m_trame += trame2;

			if(trame2.length()<96)  // Remplissage avec des "0" (INACTIF) si le nombre de quarts d heures est inferieur a 96
			{
				for(size_t i=1; i <= 96-trame2.length(); ++i)
				{
					m_trame +="0";
				}
			}
			m_trame +=  m_equipment.getSeparateur();
			day = day->pNextDay;
		}

		std::ostringstream oss;
		oss << ADR_ERESS << "!" << m_equipment.getSeparateur() << m_numRess << m_equipment.getSeparateur() 
						<<  m_trame  << m_trameLabel ;
		m_trame="";
		m_trameLabel="";

		m_listTrame.push_back(oss.str());
	
		planning = planning->pNextPlanning;
	}

	m_actionWriteEress.reset( new ActionWriteEress(m_equipment,m_listTrame.back()) );
	m_listTrame.pop_back();
	return startSubAction( castDevIOSharedPtr(m_actionWriteEress) );

}

Action::Result ActionWritePlanningEasy::processEvent(const EventEndSubAction & event)
{
	if(m_actionWriteEress.get())
	{
		m_actionWriteEress.reset();

		if ( event.result == Failed )
		{
			return Failed;
		}
		while (m_listTrame.size() > 0)
		{
			m_actionWriteEress.reset( new ActionWriteEress(m_equipment,m_listTrame.back()) );
			m_listTrame.pop_back();
			return startSubAction( castDevIOSharedPtr(m_actionWriteEress) );
		}
	}
	return Completed;
}

std::string ActionWritePlanningEasy::setJour(int i)
{
	switch (i)
	{
	case 0:
		return "Sunday";
		break;
	case 1:
		return "Monday";
		break;
	case 2:
		return "Tuesday";
		break;
	case 3 :
		return "Wednesday";
		break;
	case 4 :
		return "Thursday";
		break;
	case 5 :
		return "Friday";
		break;
	case 6: 
		return "Saturday";
		break;	
	}
	return"day";
}
// *********************** Construire les infos pour Index.Day = INFOS , Index.Monday = INFOS......etc (INFOS == 96 quarts d'heure) **********************
std::string ActionWritePlanningEasy::constructInfo (USHORT startH, USHORT startM, USHORT stopH, USHORT stopM, std::string & index )
{
	USHORT begin, end, k;
	std::ostringstream oss;

	begin=(60*startH + startM); // heure du début en Minutes

	end=(60*stopH + stopM);  // heure de la fin en Minutes

	if( (end==0) || ( Interface::global().isWit() && end==24*60) )      //  (Si l'heure de la fin == 0) =====> (hhmm == 0000) ====>>> (heure de la fin) = 24h00 == 24*60 Minutes
		end=24*60;

	if(m_test == 0 && begin != 0)  //  Si la premiere heure du début != 0 >>>>>>> on remplis avec des "0" ( Inactif) de l'heure "0000" à l'heure du début
	{
		//begin=begin/15;
		for(int j=1; j<=begin/15; j++)
		{
			oss << std::setw(1) << std::hex << m_test;
		}
		m_test=begin;
	}

	if( m_test== begin)           // Si l'heure de la Fin de la periode précédente == l'heure de début de la periode courante
	{
		begin = (end -begin)/15;

		if(index.find("P") == std::string::npos)
		{
			k=0; // periode inactive
		}
		else
		{
			std::istringstream iss;
			iss.str((index.substr(index.find("P")+1,index.find("=")-index.find("P")-1)));
			iss >> k;
		}

		for(int j=1; j<=begin; j++)
		{
			if(k>=10)
			{
				k+=55;
				oss  <<  static_cast<char> (k); // apparament quand on converti 10 en hexa il donne "a" miniscule
			}									// et l'EASY reconnais le"A" majuscule comme "10" donc j'ai converti (10 jusqu'a 13) en carcater majuscule ( A jusqua D)
			else	
				oss << k;
		}
		m_test=end;
	}
	else if( m_test != begin)   // Sinon on remplis avec des "0" (Inactif) durant cette intervalle
	{
		for(int k=1;k<=(begin-m_test)/15;k++)
			oss << std::setw(1) << std::hex <<  "0";

		begin = (end -begin)/15;

		for(int j=1; j<=begin; j++)  // Aprés remplissage de l'intervalle "INCATIF" on continue normalement
		{
			std::istringstream iss;
			iss.str((index.substr(index.find("P")+1,index.find("=")-index.find("P")-1)));
			iss >> k;
			if(k>=10)
			{
				k+=55;
				oss  <<  static_cast<char> (k);
			}
			else
				oss << k;
		}
		m_test=end;
	}
	return oss.str();
}

}}