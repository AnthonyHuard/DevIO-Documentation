//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2014					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251)
#endif

#include "ActionTRSII.h"
#include <string.h>
#include "DevIOKitTrace.h"
#include "AdressTrsii.h"

namespace DevIO { namespace TrsIIIE {

ActionTRSII::ActionTRSII(Equipment &equipment)
			:Action(equipment)
			, m_retry(0)
{
}

Action::Result ActionTRSII::decodeStatutRead(std::vector<std::string> & trameField)
{
	if( trameField[0] == ADR_STATUT )
	{
		if (trameField[1] == "133" || trameField[1]=="001"||trameField[1]=="000" ) 
		{
			return Action::Completed;
		}
	}
	return Action::Failed;
}

Action::Result ActionTRSII::decodeStatutWrite(std::vector<std::string> & trameField)
{
	if( trameField[0] == ADR_STATUT )
	{
		if (trameField[1]=="000" ) 
		{
			return Action::Completed;
		}
	}
	return Action::Failed;
}


void ActionTRSII::tokenize( std::vector<std::string> &trameField, std::string trame, std::string & delim )
{
	while (trame.size() != 0)
	{
		std::string::size_type p = trame.find( delim );
		if (p == std::string::npos)
		{
			trameField.push_back(trame);
			trame = "";
		}
		else
		{
			trameField.push_back(trame.substr( 0, p )) ;
			trame.erase( 0, p + 1 );
		}
	}
}
void ActionTRSII::tokenize2( std::vector<std::string> &trameField, std::string trame, std::string & delim )
{
	while (trame.size() != 0)
	{
		std::string::size_type p = trame.find( delim );
		if (p == std::string::npos)
		{
			trameField.push_back(trame);
			trame = "";
		}
		else
		{
			if(p == 0)
			{
				trameField.push_back("");
				trame.erase( 0, p + 1 );
			}
			else
			{
				trameField.push_back(trame.substr( 0, p )) ;
				trame.erase( 0, p + 1 );
			}
		}
	}
}

//******************************************************
std::string ActionTRSII::formeHoro(std::string horoDate)
{
	if (horoDate.length() < 12)
		return "11/11/11 11:11:11";

	//AAMMJJHHmmss => jj/mm/aa hh:mm:ss
	std::string horoDateFormate;
	
	horoDateFormate = horoDate.substr(4,2);
	horoDateFormate += "/";
	horoDateFormate += horoDate.substr(2,2);
	horoDateFormate += "/";
	horoDateFormate += horoDate.substr(0,2);
	horoDateFormate += " ";
	horoDateFormate += horoDate.substr(6,2);
	horoDateFormate += ":";
	horoDateFormate += horoDate.substr(8,2);
	horoDateFormate += ":";
	horoDateFormate += horoDate.substr(10,2);

	return horoDateFormate;
}

//***********************************************************
time_t ActionTRSII::getUlTime(std::string horo)
{
	if(horo.length()< 17)
		return 0;

	struct tm sTime;
	memset( &sTime, 0, sizeof( sTime ));
	//jj/mm/aa hh:mm:ss
	std::string date = horo.substr(0,8);
	std::string heure = horo.substr(9,8);
	std::istringstream iss;
	std::vector<std::string> dateField, timeField;
	std::string delim = "/";

	tokenize(dateField, date, delim );
	delim = ":";
	tokenize(timeField, heure, delim );

	if( dateField.size() == 3 && timeField.size() == 3 )
	{
		iss.str(dateField[0]);
		iss >> sTime.tm_mday;
		iss.clear();
		
		int ii(0);
		iss.str(dateField[1]); iss >> ii;
		sTime.tm_mon = ii-1;
		iss.clear();
		
		iss.str(dateField[2]);
		iss >> ii;
		iss.clear();
		if(ii >=70) // de 1970 a 1999
		{
			sTime.tm_year =  (ii+1900)-1900;
		}
		else //de 2000 a 2069
		{
			sTime.tm_year =  (ii+2000)-1900;
		}

		iss.str(timeField[0]);
		iss >> sTime.tm_hour;
		iss.clear();
		
		iss.str(timeField[1]);
		iss >> sTime.tm_min;
		iss.clear();
			
		iss.str(timeField[2]);
		iss >> sTime.tm_sec;
		iss.clear();
		sTime.tm_isdst = -1;
	}

	return mktime( &sTime );
}
//*******************************************
time_t ActionTRSII::getUlTimeEress()
{
	struct tm sTime;
	memset( &sTime, 0, sizeof( sTime ));

	sTime.tm_mday =1;
	sTime.tm_mon = 1;	
	sTime.tm_year =  (14+2000)-1900; //Année courante	
	sTime.tm_hour = 0;
	sTime.tm_min = 0;
	sTime.tm_sec = 0;
	sTime.tm_isdst = -1;

	return mktime( &sTime );
}

// *********** Extraire la valeur des trames J= et EVEN= *****************
void ActionTRSII::extractVal( double & Val, std::string champVal)
{
	Val=0;
	if( champVal.find_first_of(":") != std::string::npos && champVal.find_first_of("-0123456789") != std::string::npos)
	{
		champVal = champVal.substr(champVal.find_first_of("-0123456789"));
		
		while(champVal.find_first_of(" ") != std::string::npos)
		{
			champVal = champVal.substr(champVal.find_first_of(" "));

			if( champVal.find_first_of("-0123456789") != std::string::npos)
			{
				champVal = champVal.substr(champVal.find_first_of("-0123456789"));
			}
			else
			{
				return;
			}
		}
		
		if (champVal.find_first_of(":") != std::string::npos && champVal.length() == 5 )
		{
			//HH:MM Compteur
			Val = atof(champVal.substr(0,2).c_str())*3600+atof(champVal.substr(3,2).c_str())*60;
		}
		else if (champVal.find_first_of(":") != std::string::npos && champVal.length() == 8 )
		{
			//HH:MM:SS  Compteur
			Val = atof(champVal.substr(0,2).c_str())*3600 + atof(champVal.substr(3,2).c_str())*60 + atof(champVal.substr(6,2).c_str()) ;
		}
		else if (champVal.find_first_of(":") != std::string::npos && champVal.find_first_of("'") != std::string::npos && champVal.length() == 10 )
		{
			//HHHHHH:MM'  Compteur
			Val = atof(champVal.substr(0,6).c_str())*3600 + atof(champVal.substr(7,2).c_str())*60;
		}
		else if (champVal.find_first_of(":") != std::string::npos && champVal.find_first_of("'") != std::string::npos 
				&& champVal.find_first_of('"') != std::string::npos && champVal.length() == 13 ) 
				//HHHHHH:MM'SS"  Compteur
		{
				Val = atof(champVal.substr(0,6).c_str())*3600 + atof(champVal.substr(7,2).c_str())*60 + atof(champVal.substr(10,2).c_str());
		}
		else if (champVal.find_first_of(":") != std::string::npos && champVal.find_first_of("'") != std::string::npos 
				&& champVal.find_first_of('"') != std::string::npos && champVal.find_first_of(".") != std::string::npos && champVal.length() == 14 ) 
		{
			//JJJJ.HH:MM'SS"  Compteur
			Val = atof(champVal.substr(0,4).c_str())*86400 + atof(champVal.substr(5,2).c_str())*3600 
				  + atof(champVal.substr(8,2).c_str())*60  + atof(champVal.substr(11,2).c_str());
		}
		else if (champVal.find_first_of(":") == std::string::npos && champVal.find_first_of("'") == std::string::npos 
				&& champVal.find_first_of('"') != std::string::npos && champVal.find_first_of(".") == std::string::npos ) 
		{	//ssssss" Compteur
			Val = atof(champVal.substr(0,champVal.find_first_of('"')).c_str());
		}
		else if (champVal.find_first_of(":")  == std::string::npos && champVal.find_first_of("'") == std::string::npos 
				&& champVal.find_first_of('"') == std::string::npos && champVal.find_first_of(".") == std::string::npos && champVal.length() == 6 ) 
		{	//HHHHHH Compteur
			Val = atof(champVal.c_str())*3600;
		}
		else if (champVal.find_first_of(":")  == std::string::npos && champVal.find_first_of("'") == std::string::npos 
				&& champVal.find_first_of('"') == std::string::npos )
		{
			// exemple : sec.    :125897,28
			if(champVal.find(",")!= std::string::npos)
			{
				champVal[champVal.find(",")]='.';    // REmplacer la ", " par un "."
			}

			Val = atof(champVal.c_str());
		}
	}
	else if(champVal.find_first_of("-0123456789")!= std::string::npos)
	{
		//ex 15,00  C (Manuel)
		champVal = champVal.substr(champVal.find_first_of("-0123456789"));
		if(champVal.find_first_of(" ") != std::string::npos)
			champVal = champVal.substr(0,champVal.find_first_of(" "));
		if(champVal.find(",")!= std::string::npos)
		{
			champVal[champVal.find(",")]='.';    // REmplacer la ", " par un "."
		}
		Val = atof(champVal.c_str());		
	}
}

Action::Result ActionTRSII::processEvent(const EventRetry & event) 
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n processEvent - Retry");

	if( ++m_retry < m_equipment.retryNumberMax() )
	{
		return start();
	}
	else
	{
		m_retry = 0;
		return Failed;
	}
}

Action::Result ActionTRSII::processEvent(const EventTimerEquipment & event) 
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n processEvent - TimerEquipment-Retry");

	if( ++m_retry < m_equipment.retryNumberMax() )
	{
		return start();
	}
	else
	{
		m_retry = 0;
		return Failed;
	} 
}

}}