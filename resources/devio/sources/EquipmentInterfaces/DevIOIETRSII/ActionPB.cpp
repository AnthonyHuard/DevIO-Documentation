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
#include "ActionPb.h"
#include "ActionTRSII.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"
#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE {

ActionReadPb::ActionReadPb( Equipment &equipment, int numBoucle)
	: ActionTRSII( equipment ),
	m_numBoucle( numBoucle )
{
}

std::string ActionReadPb::traceName() const
{
	return "Beginning to read timetable with << PB?NumBoucle >> ";
}

Action::Result ActionReadPb::start()
{
	std::ostringstream oss;
	oss << ADR_PB << "?" << m_equipment.getSeparateur() << m_numBoucle << m_equipment.getSeparateur();
	Send send(m_equipment);

	if( send.sendTrame(oss.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_PB);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionReadPb::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}
	return decodeTrame(trame);
}

Action::Result ActionReadPb::decodeTrame(std::string & trame)
{
	m_data.clear();
	std::ostringstream oss;
	size_t m=1;
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );

	if( trameField[0] == ADR_STATUT )
	{
		return decodeStatutRead(trameField) ;
	}

	else if (trameField[0] == "PB=" )
	{
		m_data.setBoucleNum(trameField[1]);
		m_data.setRess(trameField[2]);

		oss << trameField[15] << trameField[16];
		m_data.setBoucleJour(oss.str()); // Dimanche Indice 0

		while ((m+3) < trameField.size() && m <=11)
		{
			std::ostringstream oss;
			oss << trameField[m+2] << trameField[m+3];
			m_data.setBoucleJour(oss.str());
			m+=2;
		}

		oss.str("");
		oss << trameField[17] << trameField[18];
		m_data.setHDebutFinExcep1(oss.str());

		oss.str("");
		oss << trameField[19] << trameField[20];
		m_data.setHDebutFinExcep2(oss.str());

		return Action::Completed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n <<<< decodeTrameReadPb Error >>> ") ;
	return Action::Failed;
}
//************************ Envoie de <<PB !>> pour ecrire les labels des ressources planning ******************************

ActionWritePB::ActionWritePB( Equipment & equipment, std::string &trame)
	: ActionTRSII( equipment ),
	m_trame(trame)
{
}

std::string ActionWritePB::traceName() const
{
	return "sending Command <<PB !>> to  write time tables ";
}

Action::Result ActionWritePB::start()
{	
	Send send(m_equipment);	

	if( send.sendTrame(m_trame) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionWritePB::processEvent(const EventChannel & event)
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