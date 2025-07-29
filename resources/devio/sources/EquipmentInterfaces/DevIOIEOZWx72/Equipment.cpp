//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2020					  |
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


namespace DevIO { namespace OZWx72IE {

const Equipment::SpecialCharactersMap Equipment::m_specialCharactersMap = boost::assign::map_list_of<CHAR, std::string>
		( 'À' ,"A") ('Á',"A" ) ( 'Â',"A" ) ( 'Ã',"A" ) ( 'Ä',"A" ) ( 'Å',"A" )	
		( 'à' ,"a") ( 'á',"a" ) ( 'â',"a" ) ( 'ã',"a" ) ( 'ä',"a" ) ( 'å',"a" )
		( 'Ò' ,"O") ( 'Ó',"O" ) ( 'Ô',"O" ) ( 'Õ',"O" ) ( 'Ö',"O" ) ( 'Ø',"O" )
		( 'ò' ,"o") ( 'ó',"o" ) ( 'ô',"o" ) ( 'õ',"o" ) ( 'ö',"o" ) ( 'ø',"o" )
		( 'È' ,"E") ( 'É',"E" ) ( 'Ê',"E" ) ( 'Ë',"E" )
		( 'è' ,"e") ( 'é',"e" ) ( 'ê',"e" ) ( 'ë',"e" )
		( 'Ì' ,"I") ( 'Í',"I" ) ( 'Î',"I" ) ( 'Ï',"I" )
		( 'ì' ,"i") ( 'í',"i" ) ( 'î',"i" ) ( 'ï',"i" )
		( 'Ù' ,"U") ( 'Ú',"U" ) ( 'Û',"U" ) ( 'Ü',"U" )
		( 'ù' ,"u") ( 'ú',"u" ) ( 'û',"u" ) ( 'ü',"u" )
		( 'ÿ' ,"y")
		( 'Ñ' ,"N") ( 'ñ' ,"n")
		( 'Ç' ,"C") ( 'ç' ,"c");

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
	, m_connected(false)
	, m_indirectAccess(false)
	, m_noHistorical(false)
	, m_noData(false)
	, m_timer( 0 )
	, m_inactivityTimer( 0 )
	, m_inactivityTimeout( Interface::global().inactivityTimeout() )
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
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
		(PSZ)id.equipmentCallAddress.c_str(),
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
	if ( !m_inactivityTimer || !event.isGeneratedBy( *m_inactivityTimer ) ) return;

	// Envoyer la demande de déconnexion non sollicitée à DevIO
	unsollicitedDisconnect();

	while (!m_actions.empty())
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
	m_passwordBase64 = (PSZ)connectRequest->sEquipment[0].aucPassword;
	m_user = (PSZ)connectRequest->sEquipment[0].aucUser;

	if(m_user.empty() || m_passwordBase64.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : user name or password value null") % id;
		return false;
	}

	Interface::global().parameters[Interface::ParamEqTreeName].in((PCSTR)equipParameters.c_str()).getValue(m_treeName);
	if(m_treeName.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : treeName value null") % id;
		return false;
	}
	
	m_noData  = Interface::global().parameters[Interface::ParamEqNoData].in((PCSTR)equipParameters.c_str()).isSet();
	m_indirectAccess  = Interface::global().parameters[Interface::ParamEqIndirectAccess].in((PCSTR)equipParameters.c_str()).isSet();
	m_noHistorical  = Interface::global().parameters[Interface::ParamEqNoHistorical].in((PCSTR)equipParameters.c_str()).isSet();
	std::stringstream s_device;
	boost::smatch mr;
	if (boost::regex_match(id.equipmentCallAddress, mr, boost::regex("-TCP S ([^ ]+) ([0-9]+)")) ||
			boost::regex_match(id.equipmentCallAddress, mr, boost::regex("([^ ]+):([0-9]+)")))
	{
		s_device << mr[1].str();
		if(mr[2].str() != "0")
			s_device << ":" << mr[2].str();
	}
	else if (id.equipmentCallAddress.find('-') != 0 && id.equipmentCallAddress.find(':') != std::string::npos)
		s_device << id.equipmentCallAddress;

	m_deviceIP = s_device.str();
	return true;
}

void Equipment::cleanName(std::string& name)
{
	for(USHORT usCmp = 0 ; usCmp < name.length(); usCmp++ )
	{
		CHAR c = name[usCmp];
		if(( c >= 'a' && c <= 'z' ) ||
		   ( c >= 'A' && c <= 'Z' ) ||
		   ( c >= '0' && c <= '9' ) ||
		   (c == ' '))
		{
			continue;
		}
		else if(m_specialCharactersMap.find(c)!= m_specialCharactersMap.end())
		{
			std::stringstream from;
			from << c;
			replaceAll(name, from.str(), m_specialCharactersMap.find(c)->second);
		}
		else 
		{
			std::stringstream from;
			from << c;
			replaceAll(name, from.str(), "_");	
		}
	}
}

void Equipment::replaceAll(std::string& str, const std::string& from, const std::string& to)
{
	if (from.empty())
		return;
	size_t start_pos = 0;
	while ((start_pos = str.find(from, start_pos)) != std::string::npos)
	{
		str.replace(start_pos, from.length(), to);
		start_pos += to.length();
	}
}
} }