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
   #pragma warning( disable : 4275 4251 )
#endif

#include "ActionModemResponseData.h"
#include "EventReadResult.h"
#include "EventModemData.h"
#include "EventTimerModemResponse.h"
#include "interface.h"

namespace DevIO { namespace ICModem {


// class ActionModemResponseData

ActionModemResponseData::ActionModemResponseData(std::string & receivedData, unsigned long & delai)
	: m_receivedData( receivedData )
	, m_delai( delai )
{
}

ActionResult ActionModemResponseData::start()
{
	if ( !m_receivedData.empty() )
	{
		// Envoyer les données déja reçues à l'IE
		Interface::global().eventManager.pushPriorityEvent( new EventModemData( m_receivedData ) );

		// Vider m_receivedData
		m_receivedData.erase();
	}

	return ActionResult::StillActive;
}

ActionResult ActionModemResponseData::processEventReadResult(EventReadResult & event)
{
	detectModemUnplugged(event.eventMask);

	if ( m_modemUnplugged )
	{
		return ActionResult::Failed;
	}

	// On detecte la déconnexion du modem sur front descendant du signal RLSD
	if ( (event.eventMask & EV_RLSD) && !Interface::global().channel().rlsd() )
	{
		traceInLog("Modem disconnected");

		if ( !event.comErrors )
		{
			// Conserver les données arrivées après le front descendant du signal RLSD
			m_receivedData = event.data;
		}

		return ActionResult::Completed;
	}

	if ( event.comErrors || !event.data.empty() )
	{
		// Envoyer les données reçues à l'IE
		Interface::global().eventManager.pushPriorityEvent( new EventModemData( event.data, event.comErrors ) );
	}

	return ActionResult::StillActive;
}

ActionResult ActionModemResponseData::processEventTimerModemResponse(EventTimerModemResponse & event)
{
	if ( !event.isGeneratedBy(m_timerModemResponse) )
		return ActionResult::StillActive;

	event.trace();

	// On a pas détecté la déconnexion du modem sur front descendant du signal RLSD
	return ActionResult::Failed;
}

void ActionModemResponseData::startWaitingCommandResponse()
{
	// On attent la réponse d'une commande alors qu'on est connecté.
	// Cette commande doit donc normalement déconnecter le modem,
	// passer en mode commande, et retourner une réponse.
	// On attent donc m_delai pour laisser au modem le temps de passer en mode commande (front descendant du signal RLSD).
	startTimerModemResponse( m_delai );
}

void ActionModemResponseData::stopWaitingCommandResponse()
{
	stopTimerModemResponse();
}


} }
