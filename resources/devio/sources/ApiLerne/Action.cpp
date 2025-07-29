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
   #pragma warning( disable : 4786 4275 4251 4503 )
#endif

#include "Action.h"
#include "ActionLerne.h"
#include "EventLerne.h"
#include "Equipment.h"
#include "LerneFront.h"


extern LERNE_CONTEXT G_LerneCtx;
extern void sendErreur(MESSAGE msg,int iTypeInfo,int iVal=0);

// class Action

Action::Action(Equipment & equipment)
	: m_equipment( equipment )
{
}

Action::~Action()
{
}

Action::Result Action::doStart()
{
	traceStart();
	return start();
}

void Action::cleanSubAction()
{
	if ( m_subAction.get() )
	{
		m_subAction->cleanSubAction();
	}

	clean();

	G_LerneCtx.pLogMsg("DevioLerneFront Action", "Equipment(%s): Canceling %s",
						m_equipment.id.c_str(),
						traceName().c_str()	);;
}

void Action::traceStart() const
{
	G_LerneCtx.pLogMsg("DevioLerneFront Action", "Equipment(%s): Beginning %s",
						m_equipment.id.c_str(),
						traceName().c_str()	);
	
}

void Action::traceEnd(Result result) const
{
	if ( result == Completed )
	{
		G_LerneCtx.pLogMsg("DevioLerneFront Action", "Equipment(%s): Ending %s with success",
						m_equipment.id.c_str(),
						traceName().c_str()	);
	}
	else // result == Failed
	{
		G_LerneCtx.pLogMsg("DevioLerneFront Action", "Equipment(%s): Ending %s with error",
						m_equipment.id.c_str(),
						traceName().c_str()	);
		
	}
}

Action::Result Action::processEvent(const EventEndSubAction & event)
{
	return event.result;
}

bool Action::checkEquipmentConnected()
{
	if ( m_equipment.connected() ) return true;

	G_LerneCtx.pLogMsg("DevioLerneFront Action", "Equipment(%s): disconnected",
						m_equipment.id.c_str());
	
	return false;
}

Action::Result Action::startSubAction(Action * pAction)
{
	Action::Ptr action(pAction);
	return startSubAction( action );
}

Action::Result Action::startSubAction(Action::Ptr action)
{
	if ( m_subAction.get() )
	{
		// La sous-action ne s'est pas terminée. On la nettoie avant de la remplacer.
		m_subAction->cleanSubAction();
	}

	m_subAction = action;

	// Démarrer la sous-action
	Result result = m_subAction->doStart();
	if ( result == StillActive )
	{
		// La sous-action se poursuivra à la réception du prochain évenement
		return StillActive;
	}

	// La sous-action est terminée.
	m_subAction->traceEnd( result );
	m_subAction.reset();

	EventEndSubAction endSubAction( result );
	return processEvent( endSubAction );
}


// class EventEndSubAction

EventEndSubAction::EventEndSubAction(Action::Result aResult)
	: result( aResult )
{
}

// class ActionRafraichis
ActionRafraichis::ActionRafraichis(Equipment & equipment,MESSAGE aMsg)
	: Action( equipment )
	, msg(aMsg)
{
}

std::string ActionRafraichis::traceName() const
{
	return "Refreshing equipment";
}

void ActionRafraichis::clean()
{
	Action::clean();
}

Action::Result ActionRafraichis::start()
{
	if(!m_equipment.AsAllControlData())
	{
		sendErreur(msg,ERREUR,ERREUR_DONNEE_NON_TROUVEE);
		sendErreur(msg,DEF_TRANS,1);
		return Failed;
	}
	if(m_equipment.connected())
	{
		m_equipment.setConnected( true );
		m_state = e_WaitingRealTime;
		m_equipment.demandeRealTime();
		m_equipment.startTimerTimeout();
	}	
	else
	{
		m_equipment.setConnected( false );
		m_state = e_WaitingCnx;
		m_equipment.demandeCnx();
		
	}
	return StillActive;
}

Action::Result ActionRafraichis::processEvent(const EventCnx & event)
{
	m_equipment.setConnected( true );
	m_state = e_WaitingRealTime;
	m_equipment.demandeRealTime();
	m_equipment.startTimerTimeout();
	return StillActive;
}
Action::Result ActionRafraichis::processEvent(const EventNotCnx & event)
{
	m_equipment.setConnected( false );
	if( !m_equipment.getRetry())
	{
		sendErreur(msg,DEF_TRANS,1);
		return Failed;
	}
	if(!event.notavailable)
		m_equipment.removeRetry();

	m_equipment.stopTimerRetry();
	m_equipment.startTimerRetry();
	return StillActive;
}
Action::Result ActionRafraichis::processEvent(const EventIoCtrlState & event)
{
	m_equipment.stopTimerTimeout();

	switch(event.usIoCtrlState)
	{
		case DEVIO_REALTIME_DATA_UNCOMPLETE:
			sendErreur(msg,ERREUR,ERREUR_RAFRAICHIS);
		case DEVIO_REALTIME_DATA_COMPLETE:
			if(m_state == e_WaitingRealTime)
			{
				m_state = e_WaitingHisto;
				m_equipment.demandeHisto();
			}
		break;
		case DEVIO_HISTORICAL_DATA_UNCOMPLETE:
			sendErreur(msg,ERREUR,ERREUR_HISTORIQUE);
		case DEVIO_HISTORICAL_DATA_COMPLETE:
			if(m_state == e_WaitingHisto)
			{
				m_state = e_WaitingDcnx;
			}
		break;
	}
	if(m_state == e_WaitingDcnx)
	{
		if(m_equipment.mustDisconnect())	
		{
			m_equipment.demandeDcnx();
			return StillActive;
		}
		else
		{
			sendErreur(msg,DEF_TRANS,0);
			return Completed;
		}
	}
	else
	{
		m_equipment.startTimerTimeout();
		return StillActive;
	}
}
Action::Result ActionRafraichis::processEvent(const EventDcnx & event)
{
	m_equipment.setConnected( false );
	m_equipment.stopTimerTimeout();
	if(m_state == e_WaitingRealTime)
		sendErreur(msg,ERREUR,ERREUR_RAFRAICHIS);
	else if(m_state == e_WaitingHisto)
		sendErreur(msg,ERREUR,ERREUR_HISTORIQUE);
	
	if(m_state == e_WaitingDcnx)
	{
		sendErreur(msg,DEF_TRANS,0);
		return Completed;
	}
	else
	{
		sendErreur(msg,DEF_TRANS,1);
		return Failed;
	}
}
Action::Result ActionRafraichis::processEvent(const EventTimerRafraichis & event)
{
	m_equipment.stopTimerTimeout();
	if(m_state == e_WaitingRealTime)
		sendErreur(msg,ERREUR,ERREUR_RAFRAICHIS);
	if(m_state == e_WaitingHisto)
		sendErreur(msg,ERREUR,ERREUR_HISTORIQUE);
	if(m_state != e_WaitingDcnx && m_equipment.connected())
	{
		if(m_equipment.mustDisconnect())	
		{
			m_equipment.demandeDcnx();
				return StillActive;
		}
		else
		{
			sendErreur(msg,DEF_TRANS,1);
			return Failed;
		}
	}
	else
	{
		sendErreur(msg,DEF_TRANS,1);
		m_equipment.setConnected( false );
		return Failed;
	}
}

Action::Result ActionRafraichis::processEvent(const EventTimerRetry & event)
{
	m_equipment.stopTimerRetry();
	if(m_equipment.connected())
	{
		m_equipment.setConnected( true );
		m_state = e_WaitingRealTime;
		m_equipment.demandeRealTime();
		m_equipment.startTimerTimeout();
	}	
	else
	{
		m_equipment.setConnected( false );
		m_state = e_WaitingCnx;
		m_equipment.demandeCnx();
	}
	return StillActive;
}
//class ActionPoolRadio
ActionPoolRadio::ActionPoolRadio(Equipment & equipment,MESSAGE aMsg)
: ActionRafraichis( equipment, aMsg)
{
}

std::string ActionPoolRadio::traceName() const
{
	return "Refreshing radio's equipment";
}

Action::Result ActionPoolRadio::processEvent(const EventIoCtrlState & event)
{
	m_equipment.stopTimerTimeout();

	switch(event.usIoCtrlState)
	{
		case DEVIO_REALTIME_DATA_UNCOMPLETE:
			sendErreur(msg,ERREUR,ERREUR_RAFRAICHIS);
		case DEVIO_REALTIME_DATA_COMPLETE:
			if(m_state == e_WaitingRealTime)
			{
				m_state = e_WaitingHisto;
				m_equipment.demandeHisto();
			}
			else if(m_state == e_Waiting2RealTime)
			{
				m_state = e_WaitingDcnx;
			}
		break;
		case DEVIO_HISTORICAL_DATA_UNCOMPLETE:
			sendErreur(msg,ERREUR,ERREUR_HISTORIQUE);
		case DEVIO_HISTORICAL_DATA_COMPLETE:
			if(m_state == e_WaitingHisto)
			{
				m_state = e_Waiting2RealTime;
				m_equipment.demandeRealTime();
			}
		break;
	}

	if(m_state == e_WaitingDcnx)
	{
		if(m_equipment.mustDisconnect())	
		{
			m_equipment.demandeDcnx();
			return StillActive;
		}
		else
		{
			sendErreur(msg,DEF_TRANS,0);
			m_equipment.stopTimerRadio();
			m_equipment.startTimerRadio();
			return StillActive;
		}
	}
	else
	{
		m_equipment.startTimerTimeout();
		return StillActive;
	}
}

Action::Result ActionPoolRadio::processEvent(const EventDcnx & event)
{
	m_equipment.setConnected( false );
	m_equipment.stopTimerTimeout();
	if(m_state == e_WaitingRealTime)
		sendErreur(msg,ERREUR,ERREUR_RAFRAICHIS);
	else if(m_state == e_WaitingHisto)
		sendErreur(msg,ERREUR,ERREUR_HISTORIQUE);
	else if(m_state == e_Waiting2RealTime)
		sendErreur(msg,ERREUR,ERREUR_RAFRAICHIS);
	
	if(m_state == e_WaitingDcnx)
	{
		sendErreur(msg,DEF_TRANS,0);
		m_equipment.stopTimerRadio();
		m_equipment.startTimerRadio();
		return StillActive;
	}
	else
	{
		sendErreur(msg,DEF_TRANS,1);
		m_equipment.stopTimerRadio();
		m_equipment.startTimerRadio();
		return StillActive;
	}
}

Action::Result ActionPoolRadio::processEvent(const EventNotCnx & event)
{
	Result res = ActionRafraichis::processEvent(event);
	if (res != StillActive)
	{
		m_equipment.stopTimerRadio();
		m_equipment.startTimerRadio();
	}
	return StillActive;
}

Action::Result ActionPoolRadio::processEvent(const EventTimerCnxRadio & event)
{
	sendErreur(msg,DEF_TRANS,1);
	return Failed;
}

Action::Result ActionPoolRadio::processEvent(const EventTimerRafraichis & event)
{
	Result res = ActionRafraichis::processEvent(event);
	if (res != StillActive)
	{
		m_equipment.stopTimerRadio();
		m_equipment.startTimerRadio();
	}
	return StillActive;
}

Action::Result ActionPoolRadio::processEvent(const EventTimerRadio & event)
{
	return Completed;
}


// class ActionHistorique
ActionHistorique::ActionHistorique(Equipment & equipment,MESSAGE aMsg)
: ActionRafraichis( equipment, aMsg)
{
}

std::string ActionHistorique::traceName() const
{
	return "Getting Historicals equipment";
}

Action::Result ActionHistorique::start()
{
	if(!m_equipment.AsAllControlData())
	{
		sendErreur(msg,ERREUR,ERREUR_DONNEE_NON_TROUVEE);
		sendErreur(msg,DEF_TRANS,1);
		return Failed;
	}
	if(m_equipment.connected())
	{
		m_equipment.setConnected( true );
		m_state = e_WaitingHisto;
		m_equipment.demandeHisto();
		m_equipment.startTimerTimeout();
	}	
	else
	{
		m_equipment.setConnected( false );
		m_state = e_WaitingCnx;
		m_equipment.demandeCnx();		
	}
	return StillActive;
}
Action::Result ActionHistorique::processEvent(const EventCnx & event)
{
	m_equipment.setConnected( true );
	m_state = e_WaitingHisto;
	m_equipment.demandeHisto();
	m_equipment.startTimerTimeout();
	return StillActive;
}

Action::Result ActionHistorique::processEvent(const EventTimerRetry & event)
{
	m_equipment.stopTimerRetry();
	if(m_equipment.connected())
	{
		m_equipment.setConnected( true );
		m_state = e_WaitingHisto;
		m_equipment.demandeHisto();
		m_equipment.startTimerTimeout();
	}	
	else
	{
		m_equipment.setConnected( false );
		m_state = e_WaitingCnx;
		m_equipment.demandeCnx();
	}
	return StillActive;
}

// class ActionWrite
ActionWrite::ActionWrite(Equipment & equipment,MESSAGE aMsg)
	: Action( equipment )
	, msg(aMsg)
{
}

std::string ActionWrite::traceName() const
{
	if(m_equipment.isRadio())
		return "Writing in Radio equipment";
	else
		return "Writing in equipment";
}

void ActionWrite::clean()
{
	Action::clean();
}

Action::Result ActionWrite::start()
{
	if(!m_equipment.AsAllControlData())
	{
		sendErreur(msg,ERREUR,ERREUR_DONNEE_NON_TROUVEE);
		return Failed;
	}
	if(m_equipment.connected())
	{
		m_equipment.setConnected( true );

		if(!m_equipment.emissionData(msg))
		{
			sendErreur(msg,ERREUR,ERREUR_EMISSION);
			if(m_equipment.isRadio())
			{
				m_equipment.demandeDcnx();
				return StillActive;
			}
			return Failed;
		}
		if(m_equipment.isRadio())
		{
			m_equipment.demandeDcnx();
			return StillActive;
		}
		else
		{
			m_equipment.stopTimerStayInCnx();
			m_equipment.startTimerStayInCnx();
		}
		return Completed;
	}	
	else
	{
		m_equipment.setConnected( false );
		m_equipment.demandeCnx();
	}
	return StillActive;
}

Action::Result ActionWrite::processEvent(const EventCnx & event)
{
	m_equipment.setConnected( true );
	if(!m_equipment.emissionData(msg))
	{
		sendErreur(msg,ERREUR,ERREUR_EMISSION);
		if(m_equipment.isRadio())
		{
			m_equipment.demandeDcnx();
			return StillActive;
		}
		return Failed;
	}
	if(m_equipment.isRadio())
	{
		m_equipment.demandeDcnx();
		return StillActive;
	}
	else
	{
		m_equipment.stopTimerStayInCnx();
		m_equipment.startTimerStayInCnx();
	}
	return Completed;
}
Action::Result ActionWrite::processEvent(const EventTimerRadio & event)
{
	return Completed;
}
Action::Result ActionWrite::processEvent(const EventDcnx & event)
{
	m_equipment.setConnected( false );
	if(m_equipment.isRadio())
	{
		m_equipment.stopTimerRadio();
		m_equipment.startTimerRadio();
		return StillActive;
	}
	return Completed;
}
Action::Result ActionWrite::processEvent(const EventIoCtrlState & event)
{
	return StillActive;
}

Action::Result ActionWrite::processEvent(const EventNotCnx & event)
{
	m_equipment.setConnected( false );
	if( !m_equipment.getRetry())
	{
		sendErreur(msg,DEF_TRANS,1);
		if(m_equipment.isRadio())
		{
			m_equipment.stopTimerRadio();
			m_equipment.startTimerRadio();
			return StillActive;
		}
		return Failed;
	}	
	if(!event.notavailable)
		m_equipment.removeRetry();

	m_equipment.stopTimerRetry();
	m_equipment.startTimerRetry();
	return StillActive;
}

Action::Result ActionWrite::processEvent(const EventTimerCnxRadio & event)
{
	sendErreur(msg,DEF_TRANS,1);
	return Failed;
}

Action::Result ActionWrite::processEvent(const EventTimerRetry & event)
{
	m_equipment.stopTimerRetry();
	if(m_equipment.connected())
	{
		m_equipment.setConnected( true );

		if(!m_equipment.emissionData(msg))
		{
			sendErreur(msg,ERREUR,ERREUR_EMISSION);
			if(m_equipment.isRadio())
			{
				m_equipment.demandeDcnx();
				return StillActive;
			}
			return Failed;
		}
		if(m_equipment.isRadio())
		{
			m_equipment.demandeDcnx();
			return StillActive;
		}
		else
		{
			m_equipment.stopTimerStayInCnx();
			m_equipment.startTimerStayInCnx();
		}
		return Completed;
	}	
	else
	{
		m_equipment.setConnected( false );
		m_equipment.demandeCnx();
	}
	return StillActive;
}


// class ActionDcnx
ActionDcnx::ActionDcnx(Equipment & equipment)
	: Action( equipment )
{

}

std::string ActionDcnx::traceName() const
{
	return "Disconnecting equipment";
}

void ActionDcnx::clean()
{
	Action::clean();
}

Action::Result ActionDcnx::start()
{
	if(!m_equipment.connected())
		return Completed;
	if(m_equipment.mustDisconnect())	
	{
		m_equipment.demandeDcnx();
	}
	return Completed;
}