//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2017					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventHttpResponse.h"
#include "CONNIT.h"
#include "ATIM.h"
#include "EWATTCH.h"
#include "ELSYS.h"
#include "JSON.h"
#include "STREGA.h"
#include "NKE.h"
#include "ADEUNIS.h"
#include "INEO_SENSE.h"
#include "NEXELEC.h"

namespace DevIO { namespace ObjeniousIE {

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
	, m_limit(Interface::global().itemsLimit())
	, m_Port(2)
	, m_usePort(false)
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
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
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
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipmentInactivity( id, event )
		);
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
	std::string sEquipAddress = (PCSTR)connectRequest->sEquipment[0].aucAddress;
	USHORT limit = 0;

	if (sEquipAddress.length() > 1 && sEquipAddress.at(0) == '[') // utilisation du devui dans l'adresse et non pas deviceid 
		m_devui = sEquipAddress.substr(1);
	
	Interface::global().parameters[Interface::ParamEqType].in((PCSTR)equipParameters.c_str()).getValue(m_sEquipmentType);
	if(Interface::global().parameters[Interface::ParamIeEqLimit].in((PCSTR)equipParameters.c_str()).getValue(limit))
		m_limit = limit;

	if (boost::iequals(m_sEquipmentType.c_str(), MODEL_CONNIT_TIC)|| boost::iequals(m_sEquipmentType.c_str(), MODEL_CONNIT_TH)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_CONNIT_PULSE)||boost::iequals(m_sEquipmentType.c_str(), MODEL_CONNIT_LiveYellowTIC)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_DAV)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_DAC)||boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_TMI)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_DI2)||boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_DI4)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_TM1)||boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_DA1)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_TH)||boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_TM2)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_KEY1)||boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_PC)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_WL)||boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_MIX)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_BIN)||boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_MR2_EX)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_MR2)||boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_PIR)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V2_BTN) ||boost::iequals(m_sEquipmentType.c_str(), MODEL_EWATTCH_AMB)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ELSYS_ERS_DESK) ||boost::iequals(m_sEquipmentType.c_str(), MODEL_ELSYS_ERS_LITE)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ELSYS_ERS)||boost::iequals(m_sEquipmentType.c_str(), MODEL_ELSYS_ERS_EYE)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ELSYS_ELT_1) ||boost::iequals(m_sEquipmentType.c_str(), MODEL_ELSYS_ELT_2_HP)||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ELSYS_ESM_5K) || boost::iequals(m_sEquipmentType.c_str(), MODEL_GENERIQUE) ||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_RS) || boost::iequals(m_sEquipmentType.c_str(), MODEL_STREGA_VALVE) ||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_NKE_PILOT) || boost::iequals(m_sEquipmentType.c_str(), MODEL_NKE_INO )||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_NKE_TIC_PMEPMI) || boost::iequals(m_sEquipmentType.c_str(), MODEL_ADEUNIS_COMFORT) || 
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ADEUNIS_MODBUS) || boost::iequals(m_sEquipmentType.c_str(), MODEL_ADEUNIS_TIC)|| 
		boost::iequals(m_sEquipmentType.c_str(), MODEL_INS_ACS_SWITCH) || boost::iequals(m_sEquipmentType.c_str(), MODEL_NEXELEC_INSAFE_CARBON) ||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_NEXELEC_INSAFE_CARBON_V2) || boost::iequals(m_sEquipmentType.c_str(), MODEL_NEXELEC_INSAFE_PILOT) ||
		boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V3_MR4) || boost::iequals(m_sEquipmentType.c_str(), MODEL_ACW_V3_THAQ))
	{
		m_usePort = true;
		Interface::global().parameters[Interface::ParamEqPort].in((PCSTR)equipParameters.c_str()).getValue(m_Port);
		return true;
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n %s Not Found")%m_sEquipmentType.c_str();
	}
	return false;
}

} }
