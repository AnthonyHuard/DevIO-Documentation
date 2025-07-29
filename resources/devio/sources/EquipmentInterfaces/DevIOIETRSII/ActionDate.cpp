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


#include "ActionDate.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"

#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE {

// ********************** READ DATE **************************************
ActionReadDate::ActionReadDate( Equipment &equipment, std::string &date )
	: ActionTRSII( equipment ),
	m_date( date )
{
	m_equipment.resetRetry();
}

std::string ActionReadDate::traceName() const
{
	return "sending Command read Date";
}

Action::Result ActionReadDate::start()
{
	std::ostringstream trame;
	trame << ADR_DATE << "?" << m_equipment.getSeparateur() ;
	
	Send send(m_equipment);	

	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_DATE);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionReadDate::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}

	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );
	
	if(trameField[0] == "D=")
	{
		m_date = trameField[1];
		return Completed;
	}
	// DATE jj/mm/aaaa
	return Failed;
}


//********************** WRITE DATE  ************************************
ActionWriteDate::ActionWriteDate( Equipment &equipment, std::string  date )
	: ActionTRSII( equipment ),
	 m_date( date)
{
}

std::string ActionWriteDate::traceName() const
{
	return "sending Command write Date";
}

Action::Result ActionWriteDate::start()
{
	std::ostringstream trame;
	trame << ADR_DATE << "!" << m_equipment.getSeparateur() << m_date << m_equipment.getSeparateur() ;
	
	Send send(m_equipment);	
	
	if( send.sendTrame(trame.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_STATUT);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionWriteDate::processEvent(const EventChannel & event)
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

} }