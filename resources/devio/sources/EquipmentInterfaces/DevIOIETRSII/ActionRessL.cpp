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
#include "ActionRessL.h"
#include "Equipment.h"
#include "DevIOKitTrace.h"
#include "Send.h"
#include "AdressTrsii.h"
#include "EventRetry.h"

#include <boost/tokenizer.hpp>

namespace DevIO { namespace TrsIIIE {

ActionReadRessL::ActionReadRessL( Equipment &equipment, std::map<std::string, std::string>& ressClass, std::string const& typeResource)
	: ActionTRSII( equipment)
	, m_RessClass(ressClass)
	, m_typeResource(typeResource)
{
}

std::string ActionReadRessL::traceName() const
{
	return "reading " ADR_ERESSL " " + m_typeResource;
}

Action::Result ActionReadRessL::start()
{
	std::ostringstream oss;
	oss << ADR_ERESSL<< "?" << m_equipment.getSeparateur()  << m_equipment.getSeparateur() << m_equipment.getSeparateur() << m_typeResource << m_equipment.getSeparateur();

	Send send(m_equipment);	

	if( send.sendTrame(oss.str()) != DEVIO_OK )
		return Failed;

	m_equipment.setRequeteEnAttente(ADR_ERESSL);
	m_equipment.startTimer(m_equipment.timeout());

	return StillActive;
}

Action::Result ActionReadRessL::processEvent(const EventChannel & event)
{
	std::string trame = m_equipment.m_createTrame.getTrame();
	m_equipment.m_createTrame.clear();

	if(event.isDisconnection())
	{
		return Failed;
	}
	return decodeTrame(trame);
}

Action::Result ActionReadRessL::decodeTrame(std::string & trame)
{
	size_t i=1;
	std::vector<std::string> trameField;
	tokenize2( trameField, trame, m_equipment.getSeparateur() );

	if( trameField[0] == ADR_STATUT )
	{
		return decodeStatutRead(trameField) ;
	}

	else if (  trameField[0] == ADR_ERESSL "=" )
	{
		while ( i < trameField.size())
		{
			if(trameField[i].substr(trameField[i].find("|")+1) == "340" || trameField[i].substr(trameField[i].find("|")+1) == "341")  //Si c'est Quotidien ou Hebdomadaire on sauvegarde la ressource
			{
				m_RessClass[trameField[i].substr(0, trameField[i].find("|"))] = trameField[i].substr(trameField[i].find("|")+1);
			}
			++i;
		}
		return Action::Completed;
	}
	return Action::Failed;
}


}}