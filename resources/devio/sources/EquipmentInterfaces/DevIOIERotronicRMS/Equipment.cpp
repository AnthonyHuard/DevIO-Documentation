//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2021					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251)
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventHttpResponse.h"

namespace DevIO { namespace rotronicRMSIE {

typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & event, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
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
	catch (const ServNT::Error &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e;

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
			% equipment.id
			% e.what();

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}


	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(equipment.*startNextAction)();
}


Equipment::Equipment(const EquipmentId & aId)
	: id( aId )
	, m_connected( false )
	, m_timer( 0 )
	, m_inactivityTimer( 0 )
	, m_inactivityTimeout( Interface::global().inactivityTimeout() )
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
	, m_token("")
	, m_EquipmentHandle(DEVIO_NO_HANDLE)
{
}

Equipment::~Equipment()
{
	if ( m_timer )
		delete m_timer;

	if ( m_inactivityTimer )
		delete m_inactivityTimer;

	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

bool Equipment::connected() const
{
	return m_connected;
}

void Equipment::setConnected(bool connected)
{
	m_connected = connected;

	if ( m_connected )
		startInactivityTimer();
	else
		stopInactivityTimer();
}
void Equipment::setInactivityTimeout(unsigned long timeout)
{
	m_inactivityTimeout = timeout;
}

void Equipment::setToken(std::string accessToken)
{
	m_token = accessToken;
}

std::string Equipment::getToken()
{
	return m_token;
}

void Equipment::startTimer(unsigned long delay)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% id;

	if ( !m_timer )
		m_timer = new DevIOTimer(this, &Equipment::timerTimeout);

	m_timer->start(delay);
}

void Equipment::stopTimer()
{
	if ( m_timer )
	{
		delete m_timer;
		m_timer = 0;
	}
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

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::unsollicitedDisconnect()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): unsollicited disconnection") % id;

	USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall2(
		(PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		"",
		"",
		(PSZ)id.equipmentAddress.c_str(),
		"",
		(PSZ)Interface::global().internalName().c_str());

	if (unsollicitedCallResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
	}

	setConnected(false);
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if ( !m_timer || !event.isGeneratedBy( *m_timer ) ) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventHttpResponse & event)
{
	if (event.httpStatus() == 200)
	{
		startInactivityTimer();
	}

	processEventForEquipment(event, *this, m_actions, &Equipment::startNextAction);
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
		catch (const ServNT::Error &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e;

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}
		catch (const std::exception &e)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error while processing event for Equipment(%s)\n %s")
				% id
				% e.what();

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment(id, event ) );
}
void Equipment::processEvent(const EventTimerEquipmentInactivity & event)
{
	unsollicitedDisconnect();
	while ( !m_actions.empty() )
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}
}

void Equipment::inactivityTimerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(new EventTimerEquipmentInactivity( id, event ));
}

void Equipment::startInactivityTimer()
{
	if ( m_inactivityTimeout != 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Waiting %d s of inactivity in Equipment(%s)")
			% m_inactivityTimeout
			% id;

		if ( !m_inactivityTimer )
			m_inactivityTimer = new DevIOTimer(this, &Equipment::inactivityTimerTimeout);

		m_inactivityTimer->start(m_inactivityTimeout * 1000UL);
	}
}

void Equipment::stopInactivityTimer()
{
	if ( m_inactivityTimer )
	{
		delete m_inactivityTimer;
		m_inactivityTimer = 0;
	}
}

bool Equipment::setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	std::string equipParameters = (PCSTR)connectRequest->sEquipment[0].aucParameters;
	Interface::global().parameters[Interface::ParamEqRequestType].in((PCSTR)equipParameters.c_str()).getValue(m_requestType);
	Interface::global().parameters[Interface::ParamEqUser].in((PCSTR)equipParameters.c_str()).getValue(m_user);
	if (m_user.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : user name value null") % id;
		return false;
	}

	Interface::global().parameters[Interface::ParamEqPwd].in((PCSTR)equipParameters.c_str()).getValue(m_pwd);
	if (m_pwd.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : password value null") % id;
		return false;
	}

	Interface::global().parameters[Interface::ParamEqUserId].in((PCSTR)equipParameters.c_str()).getValue(m_userId);
	if (m_pwd.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : User id value null") % id;
		return false;
	}
	
	return true;
}
}}