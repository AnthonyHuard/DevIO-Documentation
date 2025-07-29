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
#include "ActionPe.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"

#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE {

ActionReadPe::ActionReadPe( Equipment &equipment, int numListe)
	: ActionTRSII( equipment ),
	m_numListe( numListe )
{
}

std::string ActionReadPe::traceName() const
{
	return "Beginning to read exeption-table with << PE?NumExeption >>";
}

Action::Result ActionReadPe::start()
{
	std::string trame = ADR_PE;
	std::ostringstream oss;
	oss << ADR_PE << "?" << m_equipment.getSeparateur() << m_numListe << m_equipment.getSeparateur();

	Send send(m_equipment);	

	if( send.sendTrame(oss.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_PE);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionReadPe::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	return decodeTrame(trame);
}

Action::Result ActionReadPe::decodeTrame(std::string &trame)
{
	m_data.clear();
	size_t m=1;
	time_t debut, fin;
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );

	if( trameField[0] == ADR_STATUT )
	{
		return decodeStatutRead(trameField) ;
	}
	else if (trameField[0] == "PE=" )
	{
		m_data.setListeNum(trameField[1]);

		while ((m+2) < trameField.size() && m <=80)
		{
			if(trameField[m+1] != "0000")
			{
				debut=m_data.getUlTime(trameField[m+1].substr(0,2), trameField[m+1].substr(2,2)); //: pour calculer la date de la fin (JJ, MM)
				struct tm * ltm =  localtime(&debut);
				std::ostringstream oss;
				oss << std::setfill('0') << std::setw(2) << ltm->tm_mday << std::setfill('0') << std::setw(2) << (ltm->tm_mon +1) ;

				int nbrJours ; istringstream iss;
				iss.str(trameField[m+2]);
				iss >> nbrJours;
				fin = (nbrJours*24)*3600 + debut; //: UlTime(DateDebut) + UlTime(NombreJours) ===== UlTime (DateFin)
				struct tm * ltm2 =  localtime(&fin);
				oss << std::setfill('0') << std::setw(2) << ltm2->tm_mday << std::setfill('0') << std::setw(2) << (ltm2->tm_mon +1) ;
				m_data.setExceptList(oss.str());
			}
			else
			{
				std::ostringstream oss;
				oss << std::setfill('0') << std::setw(4) << trameField[m+1]
					<< std::setfill('0') << std::setw(4) <<trameField[m+2];
				m_data.setExceptList(oss.str());
			}
			m+=2;
		}
		return Action::Completed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <<<< decodeTrameReadPe Error >>> ") ;
	return Action::Failed;
}
//***************************** envoie de <<PE !>> pour ecrire les labels des ressources planning ********************************************

ActionWritePE::ActionWritePE( Equipment &equipment, std::string trame)
	: ActionTRSII( equipment ),
	m_trame(trame)
{
}

std::string ActionWritePE::traceName() const
{
	return "Beginning to write exeption-table";
}

Action::Result ActionWritePE::start()
{
	Send send(m_equipment);	

	if( send.sendTrame(m_trame) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionWritePE::processEvent(const EventChannel & event)
{
	std::vector<std::string> trameField;
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	return decodeStatutWrite( trameField );
}

}}