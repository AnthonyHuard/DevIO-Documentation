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
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif
#include "LerneFront.h"
#include "Equipment.h"
#include "EventLerne.h"


extern LERNE_CONTEXT G_LerneCtx;

#include <stdlib.h>


typedef void (Equipment::*StartNextAction)();

template<class Event>


void processEventForEquipment(const Event & event, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		G_LerneCtx.pLogMsg("DevioLerneFront processEventForEquipment", "Unexpected event for Equipment(%s)", equipment.id.c_str());
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction( event );
		if ( result == Action::StillActive )
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd( result );
	}
	catch ( int & e )
	{
		G_LerneCtx.pLogMsg("DevioLerneFront processEventForEquipment", "Error while processing event for Equipment(%s)\n %d",equipment.id.c_str(),e);

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanSubAction();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}


Equipment::Equipment(const std::string & aId)
	: id( aId )
	, m_connected( false )
	, m_bDemandeCnx( false )
	, m_CnxasWork( false)
	, m_radio( false )
{
	idLerneCnx = aId + std::string(NAME_CNX);
	idLerneCnxCmd = aId + std::string(NAME_CNX_CMD);
	idLerneIoCtrl = aId + std::string(NAME_IOCTRL);
	idLerneIoCtrlState = aId + std::string(NAME_IOCTRL_STATE);
	idLerneState = aId + std::string(NAME_STATE);
	m_timerRetry.setCallBack(this, &Equipment::timerRetry);
	m_timerTimeout.setCallBack(this, &Equipment::timerTimeout);
	m_timerRadio.setCallBack(this, &Equipment::timerRadio);
	m_timerCnxRadio.setCallBack(this, &Equipment::timerCnxRadio);
	m_timerStayInCnx.setCallBack(this, &Equipment::timerStayInCnx);
	m_retry = G_LerneCtx.usRetryCnx;
}

Equipment::~Equipment()
{
	
	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanSubAction();
		m_actions.pop();
	}
}
bool Equipment::AsAllControlData()
{
	iiL iil = G_LerneCtx.mapLerne.find(idLerneCnx);
	if(iil == G_LerneCtx.mapLerne.end())
		return false;
	iil = G_LerneCtx.mapLerne.find(idLerneCnxCmd);
	if(iil == G_LerneCtx.mapLerne.end())
		return false;
	iil = G_LerneCtx.mapLerne.find(idLerneIoCtrl);
	if(iil == G_LerneCtx.mapLerne.end())
		return false;
	iil = G_LerneCtx.mapLerne.find(idLerneIoCtrlState);
	if(iil == G_LerneCtx.mapLerne.end())
		return false;
	iil = G_LerneCtx.mapLerne.find(idLerneState);
	if(iil == G_LerneCtx.mapLerne.end())
		return false;

	return true;
}

bool Equipment::connected() const
{
	iiL iil = G_LerneCtx.mapLerne.find(idLerneCnx);
	if(iil != G_LerneCtx.mapLerne.end())
	{
		PtrLerneData data = iil->second;
		if( data->sInfoVar.Valeur.b != 0)
			return true;
		else
			return false;

	}
	return false;
}

bool LerneValtoDevioVal(MESSAGE msg,POPCINFOVAR pInfoVarTmp)
{
	bool bRet=false;
	int iVal;
	std::string Valeur = std::string((PSZ)msg.Valeur);
	
	if(!Valeur.empty())
	{
		while(Valeur.size() > 1)
		{
			if((Valeur[0] == '0')&&(Valeur[1] != '.'))
				Valeur = Valeur.erase(0,1);
			else
				break;
		}
	}
	
	switch(pInfoVarTmp->iFormat)
	{
		case OPCDEVIO_DATA_BOOL:
			iVal = strtoul(Valeur.c_str(),NULL,0);
			if(iVal)
				pInfoVarTmp->Valeur.b = TRUE;
			else
				pInfoVarTmp->Valeur.b = FALSE;
			bRet = true;
			break;
		case OPCDEVIO_DATA_CHAR:	
		case OPCDEVIO_DATA_BYTE:
			pInfoVarTmp->Valeur.by = (BYTE) strtol(Valeur.c_str(),NULL,0);
			bRet = true;
			break;
		case OPCDEVIO_DATA_SHORT:
			pInfoVarTmp->Valeur.s = (SHORT) strtol(Valeur.c_str(),NULL,0);
			bRet = true;
			break;
		case OPCDEVIO_DATA_USHORT:
			pInfoVarTmp->Valeur.us = (USHORT) strtoul(Valeur.c_str(),NULL,0);
			bRet = true;
			break;
		case OPCDEVIO_DATA_LONG:
		case OPCDEVIO_DATA_INT:
			pInfoVarTmp->Valeur.l = strtol(Valeur.c_str(),NULL,0);
			bRet = true;
			break;
		case OPCDEVIO_DATA_UINT:
		case OPCDEVIO_DATA_ULONG:
			pInfoVarTmp->Valeur.ul = strtoul(Valeur.c_str(),NULL,0);
			bRet = true;
		case OPCDEVIO_DATA_FLOAT:
			pInfoVarTmp->Valeur.f = (FLOAT) atof(Valeur.c_str());
			bRet = true;
			break;
		case OPCDEVIO_DATA_DOUBLE:
			pInfoVarTmp->Valeur.d = atof(Valeur.c_str());
			bRet = true;
			break;
	}

	return bRet;
}

extern std::string GetidLerne( MESSAGE msgLerne );

bool Equipment::emissionData(MESSAGE msg)
{
	bool bRet=false;
	std::string idLerne = GetidLerne(msg);
	if(idLerne.empty())
		return bRet;
	iiL iil = G_LerneCtx.mapLerne.find(idLerne);
	if(iil == G_LerneCtx.mapLerne.end())
		return bRet;
	PtrLerneData data = iil->second;
	SYSTEMTIME SystemTime;
	OPCINFOVAR sInfoVarTmp;
	memcpy(&sInfoVarTmp,&(data->sInfoVar),sizeof(OPCINFOVAR));
	if(!LerneValtoDevioVal(msg,&sInfoVarTmp))
		return bRet;
	if(G_LerneCtx.stInit.bOPCLocalTime)
		GetLocalTime( &SystemTime);
	else
		GetSystemTime(&SystemTime);
	SystemTimeToFileTime(&SystemTime, &sInfoVarTmp.fTime);
	
	if(G_LerneCtx.stInit.pFctEcrOPC(&sInfoVarTmp, FALSE) == OPCDEVIO_QUALITY_GOOD)	
		bRet = true;
	return bRet;

}

bool Equipment::demandeRealTime() 
{
	bool bRet=false;
	iiL iil = G_LerneCtx.mapLerne.find(idLerneIoCtrl);
	if(iil != G_LerneCtx.mapLerne.end())
	{
		PtrLerneData data = iil->second;
		SYSTEMTIME SystemTime;
		OPCINFOVAR sInfoVarTmp;
		memcpy(&sInfoVarTmp,&(data->sInfoVar),sizeof(OPCINFOVAR));
		sInfoVarTmp.Valeur.us = DEVIO_READ_ALL_REALTIME_DATA;
		if(G_LerneCtx.stInit.bOPCLocalTime)
			GetLocalTime( &SystemTime);
		else
			GetSystemTime(&SystemTime);
		SystemTimeToFileTime(&SystemTime, &sInfoVarTmp.fTime);
	
		if(G_LerneCtx.stInit.pFctEcrOPC(&sInfoVarTmp, FALSE) == OPCDEVIO_QUALITY_GOOD)	
			bRet = true;
	}
	
	return bRet;
}
bool Equipment::demandeHisto() 
{
	bool bRet=false;
	iiL iil = G_LerneCtx.mapLerne.find(idLerneIoCtrl);
	if(iil != G_LerneCtx.mapLerne.end())
	{
		PtrLerneData data = iil->second;
		SYSTEMTIME SystemTime;
		OPCINFOVAR sInfoVarTmp;
		memcpy(&sInfoVarTmp,&(data->sInfoVar),sizeof(OPCINFOVAR));
		sInfoVarTmp.Valeur.us = DEVIO_READ_ALL_HISTORICALS_DATA;
		if(G_LerneCtx.stInit.bOPCLocalTime)
			GetLocalTime( &SystemTime);
		else
			GetSystemTime(&SystemTime);
		SystemTimeToFileTime(&SystemTime, &sInfoVarTmp.fTime);
	
		if(G_LerneCtx.stInit.pFctEcrOPC(&sInfoVarTmp, FALSE) == OPCDEVIO_QUALITY_GOOD)	
			bRet = true;
	}
	
	return bRet;
}
USHORT Equipment::getState()
{
	USHORT usState=0;
	iiL iil = G_LerneCtx.mapLerne.find(idLerneState);
	if(iil != G_LerneCtx.mapLerne.end())
	{
		PtrLerneData data = iil->second;
		usState = data->sInfoVar.Valeur.us;
	}
	return usState;
}
bool Equipment::demandeCnxDcnx(BOOL bCnxDcnx) 
{
	bool bRet=false;
	iiL iil = G_LerneCtx.mapLerne.find(idLerneCnxCmd);
	if(iil != G_LerneCtx.mapLerne.end())
	{
		PtrLerneData data = iil->second;
		SYSTEMTIME SystemTime;
		OPCINFOVAR sInfoVarTmp;
		memcpy(&sInfoVarTmp,&(data->sInfoVar),sizeof(OPCINFOVAR));
		sInfoVarTmp.Valeur.b = bCnxDcnx;
		if(G_LerneCtx.stInit.bOPCLocalTime)
			GetLocalTime( &SystemTime);
		else
			GetSystemTime(&SystemTime);
		SystemTimeToFileTime(&SystemTime, &sInfoVarTmp.fTime);
	
		if(G_LerneCtx.stInit.pFctEcrOPC(&sInfoVarTmp, FALSE) == OPCDEVIO_QUALITY_GOOD)
		{
			if(bCnxDcnx && isRadio())
				startTimerCnxRadio();
			bRet = true;
		}
	}
	
	return bRet;
}

void Equipment::setConnected(bool connected)
{
	m_connected = connected;
	if(m_connected)
	{
		if(isRadio())
			stopTimerCnxRadio();
		m_CnxasWork = true;
	}
}
bool Equipment::neverconnected()
{
	return(!m_CnxasWork);
}


void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push( action );

	if ( m_actions.size() == 1 )
	{
		// S'il n'y avait pas d'action en cours,
		// commencer l'action que l'on vient d'ajouter
		startNextAction();
	}
}
bool Equipment::mustDisconnect() const
{
	if(m_actions.size() < 2  && (m_bDemandeCnx || m_radio))
		return true;
	return false;
}
bool Equipment::isActionEmpty() const
{
	return m_actions.empty();
}

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::processEvent(const EventEndFunction & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}


void Equipment::startNextAction()
{
	while ( !m_actions.empty() )
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if ( result == Action::StillActive )
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd( result );
		}
		catch ( int & e )
		{
			G_LerneCtx.pLogMsg("DevioLerneFront Equipment::startNextAction", "Error while processing event for Equipment(%s)\n %d",id.c_str(),e);

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanSubAction();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Equipment::startTimerRetry()
{
	m_timerRetry.start(G_LerneCtx.ulDelayRetryCnx);
}

void Equipment::stopTimerRetry()
{
	m_timerRetry.stop();
}

void Equipment::timerRetry(const DevIOTimerEvent & event)
{
	G_LerneCtx.eventManager.pushEvent( new EventTimerRetry( id, event ) );
}

void Equipment::startTimerTimeout()
{
	m_timerTimeout.start(G_LerneCtx.ulDelayTimeOut);
}

void Equipment::stopTimerTimeout()
{
	m_timerTimeout.stop();
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	G_LerneCtx.eventManager.pushEvent( new EventTimerRafraichis( id, event ) );
}

void Equipment::startTimerRadio()
{
	m_timerRadio.start(G_LerneCtx.ulDelayRadioNetwork);
}

void Equipment::stopTimerRadio()
{
	m_timerRadio.stop();
}

void Equipment::timerRadio(const DevIOTimerEvent & event)
{
	if(id == std::string("START_RADIO"))
	{
		while(!G_LerneCtx.RadiosList.empty())
		{
			PtrRadio pRadio = G_LerneCtx.RadiosList.front();
			G_LerneCtx.RadiosList.pop_front();
			G_LerneCtx.eventManager.pushEvent( new EventPoolRadio( std::string(pRadio->front().Satellite) )  );
		}
		setConnected(false);
	}
	else
	{
		G_LerneCtx.eventManager.pushEvent( new EventTimerRadio( id, event ) );
	}
}

void Equipment::startTimerCnxRadio()
{
	m_timerCnxRadio.start(60000);
}

void Equipment::stopTimerCnxRadio()
{
	m_timerCnxRadio.stop();
}

void Equipment::timerCnxRadio(const DevIOTimerEvent & event)
{
	G_LerneCtx.eventManager.pushEvent( new EventTimerCnxRadio( id, event ) );
}

void Equipment::startTimerStayInCnx()
{
	m_timerStayInCnx.start(G_LerneCtx.ulDelayStayALive);
}

void Equipment::stopTimerStayInCnx()
{
	m_timerStayInCnx.stop();
}

void Equipment::timerStayInCnx(const DevIOTimerEvent & event)
{
	G_LerneCtx.eventManager.pushEvent( new EventTimerStayALive( id, event ) );
}

void Equipment::processEvent(const EventTimerRetry & event)
{
	if( !event.isGeneratedBy( m_timerRetry )  ) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}
void Equipment::processEvent(const EventTimerRafraichis & event)
{
	if( !event.isGeneratedBy( m_timerTimeout )  ) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}
void Equipment::processEvent(const EventTimerRadio & event)
{
	if( !event.isGeneratedBy( m_timerRadio )  ) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}
void Equipment::processEvent(const EventTimerCnxRadio & event)
{
	if( !event.isGeneratedBy( m_timerCnxRadio )  ) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}
void Equipment::processEvent(const EventTimerStayALive & event)
{
	if( !event.isGeneratedBy( m_timerStayInCnx )  ) return;
	

}
void Equipment::processEvent(const EventCnx & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}
void Equipment::processEvent(const EventNotCnx & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}
void Equipment::processEvent(const EventDcnx & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}
void Equipment::processEvent(const EventIoCtrlState & event)
{
	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}