//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2006					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251)
#endif

#include <windows.h>
#include <wchar.h>
#include "ActionTime.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"

#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE {

// ********************** READ TIME **********************************
ActionReadTime::ActionReadTime( Equipment &equipment, std::string &time)
	: ActionTRSII( equipment ),
	m_time( time )
{
	m_equipment.resetRetry();
}

std::string ActionReadTime::traceName() const
{
	return "sending Command read Time";
}

Action::Result ActionReadTime::start()
{
	std::string trame = ADR_TIME;
	trame += "?";
	trame += m_equipment.getSeparateur();
	
	Send send(m_equipment);	

	if( send.sendTrame(trame) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_TIME);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionReadTime::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	// TIME/13:13:13/
	std::vector<std::string> output;
	tokenize2( output, trame, m_equipment.getSeparateur() );
	
	if(output[0] == "TIME=")
	{
		m_time = output[1];
		return Completed;
	}
	// DATE jj/mm/aaaa
	return Failed;
}

//************************ WRITE TIME ***********************************
ActionWriteTime::ActionWriteTime( Equipment &equipment, std::string time )
	: ActionTRSII( equipment ),
	 m_time( time )
{
}

std::string ActionWriteTime::traceName() const
{
	return "sending Command write Time";
}

Action::Result ActionWriteTime::start()
{
	std::string trame = ADR_TIME;
	trame += "!";
	trame += m_equipment.getSeparateur();
	trame += m_time;
	trame += m_equipment.getSeparateur();

	Send send(m_equipment);	

	if( send.sendTrame(trame) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionWriteTime::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	return decodeStatutWrite( trameField );
}
//************************ READ DATE TIME ***********************************
ActionReadDateTime::ActionReadDateTime(Equipment &equipment)
	: ActionTRSII(equipment),
	m_time(""),
	m_Date("")
{
	
	m_equipment.resetRetry();
}

std::string ActionReadDateTime::traceName() const
{
	return "sending Command read Date Time (D?)";
}

Action::Result ActionReadDateTime::start()
{
	std::string trame = ADR_DATE_TIME;
	trame += "?";
	trame += m_equipment.getSeparateur();

	Send send(m_equipment);

	if (send.sendTrame(trame) != DEVIO_OK)
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_DATE_TIME);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionReadDateTime::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if (event.isDisconnection())
	{
		return Failed;
	}

	// TIME/13:13:13/
	std::vector<std::string> output;
	tokenize2(output, trame, m_equipment.getSeparateur());

	if (output[0] == "D=")
	{
		m_Date = output[1];
		m_time = output[2];
		struct tm sTm;
		sTm.tm_isdst = -1;
		CHAR	achTmp[5];
		if (m_Date.length() >= 8) // DATE jj/mm/aaaa ou jj/mm/aa
		{
			// renseigne le jour 
			achTmp[0] = m_Date[0];
			achTmp[1] = m_Date[1];
			achTmp[2] = 0;
			sTm.tm_mday = atoi(achTmp);
			// renseigne le mois
			achTmp[0] = m_Date[3];
			achTmp[1] = m_Date[4];
			achTmp[2] = 0;
			sTm.tm_mon = atoi(achTmp) - 1;
			// renseigne l'annee
			if (m_Date.length() >= 10)
			{
				achTmp[0] = m_Date[6];
				achTmp[1] = m_Date[7];
				achTmp[2] = m_Date[8];
				achTmp[3] = m_Date[9];
				achTmp[4] = 0;
				sTm.tm_year = atoi(achTmp) - 1900;
				m_equipment.setYearWithCentury(true);
			}
			else
			{
				achTmp[0] = m_Date[6];
				achTmp[1] = m_Date[7];
				achTmp[2] = 0;
				if (atoi(achTmp) <= 70)
					sTm.tm_year = atoi(achTmp) + 100;
				else
					sTm.tm_year = atoi(achTmp);
				m_equipment.setYearWithCentury(false);
			}
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): ActionReadDateTime::processEvent Unable to decode JJ/MM/AA or JJ/MM/AAAA ") % m_equipment.id;
			return Failed;
		}
		// le champ suivant est l'heure
		// type heure reçue XX:XX:XX
		if (m_time.length() >= 8)
		{
			time_t atime;
			// renseigne l'heure
			achTmp[0] = m_time[0];
			achTmp[1] = m_time[1];
			achTmp[2] = 0;
			sTm.tm_hour = atoi(achTmp);
			// renseigne les minutes
			achTmp[0] = m_time[3];
			achTmp[1] = m_time[4];
			achTmp[2] = 0;
			sTm.tm_min = atoi(achTmp);
			// renseigne les secondes
			achTmp[0] = m_time[6];
			achTmp[1] = m_time[7];
			achTmp[2] = 0;
			sTm.tm_sec = atoi(achTmp);

			atime = mktime(&sTm);

			if (atime <= 0)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): ActionReadDateTime::processEvent Unable to convert JJ/MM/AA or JJ/MM/AAAA and HH:MM:SS ") % m_equipment.id;
				return Failed;
			}
			else
			{
				m_equipment.setEqTime(atime);
			}
		}
		else
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): ActionReadDateTime::processEvent Unable to decode HH:MM:SS ") % m_equipment.id;
			return Failed;
		}

		return Completed;
	}
	
	return Failed;
}
//************************ WRITE TIME ***********************************
ActionWriteDateTime::ActionWriteDateTime(Equipment &equipment)
	: ActionTRSII(equipment)
{
}

std::string ActionWriteDateTime::traceName() const
{
	return "sending Command write Date Time (D!)";
}

Action::Result ActionWriteDateTime::start()
{
	
	struct tm*  psTime;
	time_t  ulHoro;
	// Lire la date et l'heure.
	time(&ulHoro);
	psTime = localtime(&ulHoro);

	// D!|SEPARATOR|XX/XX/XXXX(Date)|SEPARATOR|XX:XX:XX(heure)
	std::string trame = ADR_DATE_TIME;
	trame += "!";
	trame += m_equipment.getSeparateur();
	std::ostringstream oss; //JJ/MM/AA HH:MM:SS
	oss << std::setfill('0') << std::setw(2) << psTime->tm_mday << '/' << std::setw(2) << (psTime->tm_mon + 1) << '/';
	if (m_equipment.yearWithCentury())
		oss << psTime->tm_year + 1900;		   //JJ/MM/AAAA
	else
		oss << std::setfill('0') << std::setw(2) <<(psTime->tm_year % 100); //JJ/MM/AA
	oss << m_equipment.getSeparateur() << std::setfill('0') << std::setw(2) << psTime->tm_hour << ':' << std::setw(2) << psTime->tm_min << ':' << std::setw(2) << psTime->tm_sec;
	trame += oss.str();
	trame += m_equipment.getSeparateur();

	Send send(m_equipment);

	if (send.sendTrame(trame) != DEVIO_OK)
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionWriteDateTime::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if (event.isDisconnection())
	{
		return Failed;
	}

	std::vector<std::string> trameField;
	tokenize2(trameField, trame, m_equipment.getSeparateur());
	return decodeStatutWrite(trameField);
}
} }
