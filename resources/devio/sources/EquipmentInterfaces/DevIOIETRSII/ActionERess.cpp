//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2013					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251)
#endif

#include <windows.h>
#include <wchar.h>
#include "ActionEress.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"
#include "Interface.h"

#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE {


//************************************************************************
template <class CharArray>
void setId(unsigned short id, CharArray& charArray)
{
	std::ostringstream osId;
	osId << id;
	osId.str().copy( charArray, sizeof(charArray) - 1 );
}
int setJour(std::string jour)
{
	if(jour == "Index.Monday")
		return 1;
	else if(jour == "Index.Tuesday")
		return 2;
	else if(jour == "Index.Wednesday")
		return 3;
	else if(jour == "Index.Thursday")
		return 4;
	else if(jour == "Index.Friday")
		return 5;
	else if(jour == "Index.Saturday")
		return 6;
	else if(jour == "Index.Sunday")
		return 0;
	else if(jour == "Index.Day")
		return 7;
	else 
		return 7;
}
//******************************************** Read eRESS ? *******************************************************************
	ActionReadEress::ActionReadEress( Equipment &equipment, std::string numRess, std::string numClass, DevIO::kit::TimeZone::FileOrderAutoPtr & fileOrder)
	: ActionTRSII( equipment ),
	m_numRess( numRess ),
	m_numClass( numClass ),
	m_fileOrder(fileOrder)
{
}

std::string ActionReadEress::traceName() const
{
	return "sending Command <<eRess ?>> to  request the list of labels";
}

Action::Result ActionReadEress::start()
{
	std::ostringstream oss;
	if(m_numClass=="341")   // Planning hebdomadaire
	{
		oss << ADR_ERESS<< "?" << m_equipment.getSeparateur()<< m_numRess << m_equipment.getSeparateur() 
			<<"Index.Monday"<< m_equipment.getSeparateur()
			<<"Index.Tuesday"<< m_equipment.getSeparateur()
			<<"Index.Wednesday"<< m_equipment.getSeparateur()
			<<"Index.Thursday"<< m_equipment.getSeparateur()
			<<"Index.Friday"<< m_equipment.getSeparateur()
			<<"Index.Saturday"<< m_equipment.getSeparateur()
			<<"Index.Sunday"<< m_equipment.getSeparateur();
	}
	else if (m_numClass == "340")  //  Planning Quotidien
	{
		oss << ADR_ERESS<< "?" << m_equipment.getSeparateur()<< m_numRess << m_equipment.getSeparateur()
			<< "Index.Day" << m_equipment.getSeparateur();
	}

	for(int i=1;i<=14;i++)  // demander tous les index de 1 Ã  14
	{
		oss <<"Index.P"<< i <<  m_equipment.getSeparateur();
	}

	Send send(m_equipment);	

	if( send.sendTrame(oss.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_ERESS);

	return StillActive;
}

Action::Result ActionReadEress::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}
	return decodeTrame(trame);
}

Action::Result ActionReadEress::decodeTrame(std::string & trame)
{
	size_t i=2;
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );

	if( trameField[0] == ADR_STATUT )
	{
		return decodeStatutRead(trameField) ;
	}

	else if (  trameField[0] == "eRESS=" )
	{
		DevIO::kit::TimeZone::DayAutoPtr dayPtr;
		dayPtr.put() = DevIOTimeZoneAllocDay();

		DevIO::kit::TimeZone::PlanningAutoPtr planningPtr( DevIOTimeZoneAllocPlanning() );
		strcpy((PSZ)planningPtr->achIDPlanning, trameField[1].c_str());
		strcpy((PSZ)planningPtr->achAddress,  trameField[1].c_str());
		strcpy((PSZ)planningPtr->achName, ("Boucle Wit Net "+ trameField[1]).c_str());
		strcpy((PSZ)planningPtr->achOffPeriodValue, "Inactif");

		while(i<trameField.size())
		{
			if(trameField[i].find("=") != std::string::npos)  // Tester si les différents Index sont vides
			{
				std::string creno, test;
				int count(0),mm(0), m(0);
				time_t fin,debut(getUlTimeEress());
				creno = trameField[i].substr(trameField[i].find("=")+1);
				std::string creno2=creno + " ";				// "" == creno.end()
				test = trameField[i].substr(trameField[i].find("=")+1,1);		// premier caractère aprés << = >> ( POUR LES INDEX.DAY ......)

				if( trameField[i].substr(0,7) != "Index.P")			//Si le champs est de type Index.Day ou Index.Monday .......Index.Sunday 
				{
					int jour = setJour(trameField[i].substr(0, trameField[i].find("=")));

					for ( std::string::iterator it2=creno2.begin(); it2!=creno2.end(); ++it2)
					{
						if((*it2) == test[0] && mm < 96)	// 96 quart d'heures par jour
						{
							mm++;
							count++;
						}	
						else 
						{
							std::string index;
							ostringstream oss;
							oss  << "Index.P" << strtol(test.c_str(), NULL, 16);
							index = rechercheIndex(trameField, oss.str());
							// Sauvegarder le champs Index.PX pour tirer aprés la Valeur
							fin = count*15*60+debut;								//Calcule heure de fin	(heure début == minuit)
							struct tm * ltm =  localtime(&debut);
							struct tm ltm3 = *ltm;
							struct tm * ltm2 =  localtime(&fin);
							
							if(test[0] != '0')   // On sauvegarde pas les plages horaires si l'état ou la valeur est 0 (Inactif)
								decodePlanningDayEasy(planningPtr, dayPtr, ltm3.tm_hour, ltm3.tm_min,ltm2->tm_hour, ltm2->tm_min, index, jour );

							debut=fin;
							count =1 ;		//Initialisation du compteur de quarts d'heures
							mm++;
							test[0] = (*it2);			
						}
					}				
				}
			}
			++i;
		}

		DevIOTimeZoneAddPlanning( m_fileOrder.get(), planningPtr.release() );

		if( m_equipment.getTypeEquipement() == EQU_EASY )
			strcpy((PSZ) m_fileOrder.get()->achType, "EASY" );
	}
	return Completed;
}
//*************************************************************************************************
std::string ActionReadEress::rechercheIndex(std::vector<std::string> & trameField,  std::string & index)
{
	for(size_t i =0 ; i < trameField.size(); i++)
	{
		if(trameField[i].rfind(index) != std::string::npos)
			return trameField[i];
	}
	return"";
}
//**************************************************************************************************************************************
void ActionReadEress::decodePlanningDayEasy(DevIO::kit::TimeZone::PlanningAutoPtr &planningPtr, DevIO::kit::TimeZone::DayAutoPtr &dayPtr, 
											int hDebut,int mDebut,int hFin,int mFin, std::string index, int jour )
{
	DevIO::kit::TimeZone::TimePeriodAutoPtr timePeriod( DevIOTimeZoneAllocTimePeriod() );
	DevIOTimeZoneAddDayTimePeriod( dayPtr.get(), timePeriod.release() );
	setId( dayPtr->usNbTimePeriods, timePeriod->achIDTimePeriod );
	strcpy((PSZ)timePeriod->achName, timePeriod->achIDTimePeriod);

	timePeriod->usStartHour = hDebut;
	timePeriod->usStartMinute = mDebut;
	timePeriod->usStopHour = hFin;
	timePeriod->usStopMinute = mFin;
	if( Interface::global().isWit() )
	{
		index = index.replace(0,7, "LABEL_P");
	}

	strcpy((PSZ)timePeriod->achInPeriodValue, index.c_str());

	DevIO::kit::TimeZone::DayAutoPtr day(dayPtr.release());

	if ( day.get() )
	{
		day->eIDDay=DEVIO_TIME_ZONE_ID_DAY_EVERYDAY;
		DevIOTimeZoneAddPlanningDay( planningPtr.get(), day.release() );
	}		
}
//****************************** envoie de <<eRess !>> pour ecrire les labels des ressources planning **********************************

ActionWriteEress::ActionWriteEress( Equipment &equipment, std::string & trame)
	: ActionTRSII( equipment ),
		m_trame( trame )
{
}
//*******************************************************************
std::string ActionWriteEress::traceName() const
{
	return "sending Command <<eRess !>> to  write the list of labels";
}


Action::Result ActionWriteEress::start()
{
	Send send(m_equipment);	

	if( send.sendTrame(m_trame) != DEVIO_OK )
	return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);

	return StillActive;
}

Action::Result ActionWriteEress::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame() ;
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	return decodeStatutWrite( trameField );	
}

}}