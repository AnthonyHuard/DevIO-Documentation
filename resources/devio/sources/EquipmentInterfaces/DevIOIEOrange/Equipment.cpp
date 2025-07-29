
//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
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

namespace DevIO { namespace OrangeIE {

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
	, m_unsollicitedCnx(false)
	, m_knownByDevio(false)
	, m_timer( 0 )
	, m_inactivityTimer( 0 )
	, m_inactivityTimeout( Interface::global().inactivityTimeout() )
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
	, m_oneDevice(false)
	, m_forceOneDevice(false)
	, m_port(1)
{
}

Equipment::~Equipment()
{
	if ( m_timer )
		delete m_timer;

	if ( m_inactivityTimer )
		delete m_inactivityTimer;

	if(m_mesg.size())
		m_mesg.clear();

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

void Equipment::restartInactivityTimer()
{
	if ( m_inactivityTimeout != 0 )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Waiting %d s of inactivity in Equipment(%s)")
			% m_inactivityTimeout
			% id;

		if ( !m_inactivityTimer )
		{
			m_inactivityTimer = new DevIOTimer(this, &Equipment::inactivityTimerTimeout);
			m_inactivityTimer->start(m_inactivityTimeout * 1000UL);
			return;
		}

		m_inactivityTimer->restart();
	}
}

bool Equipment::unsollicitedCnx() const
{
	return m_unsollicitedCnx;
}

void Equipment::setUnsollicitedCnx(bool unsollicitedCnx)
{
	m_unsollicitedCnx = unsollicitedCnx;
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

void Equipment::setInactivityTimeout(unsigned long timeout)
{
	m_inactivityTimeout = timeout;
}

void Equipment::unsollicitedDisconnect()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): unsollicited disconnection") % id;

	USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall2(
		(PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		(PSZ)id.channelInterface.c_str(),
		(PSZ)id.channelAddress.c_str(),
		(PSZ)id.equipmentAddress.c_str(),
		"",
		(PSZ)Interface::global().internalName().c_str());

	if (unsollicitedCallResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
	}

	if(m_mesg.size() && !getKnownByDevio())
	{
		mqttAck("DEVIO unknown Equipment");
		setConnected(false);
	}

	setKnownByDevio(false);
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

bool Equipment::isUnneeded() const
{
	return !m_connected && m_actions.empty();
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment(id, event ) );
}

void Equipment::inactivityTimerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipmentInactivity( id, event ));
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

void Equipment::mqttAck(const std::string& msgAck)
{
	std::vector<Equipment::s_msgInfo> msgs = m_mesg;
	std::vector<Equipment::s_msgInfo>::iterator mit = msgs.begin();
	for (; mit!= msgs.end(); ++mit)
	{
		std::string AcknowledgeMsg =" Acknowledge (" + msgAck + ")";
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) : %s %s")
			% mit->msgid
			% msgAck
			% mit->devEUI;

		std::string ack = std::string(mit->topicName.c_str(), mit->topicName.size() + 1) + std::string(mit->qos.c_str(), mit->qos.size() + 1)  
							+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + mit->msgid;
		// Envoyer des acquittements.
		USHORT ackResult = DevIOLnkSend( (PSZ) id.channelInterface.c_str(),
								(PSZ) id.channelAddress.c_str(),
								(PSZ) id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( ack.size() ),
								(PBYTE) ack.data(),
								0 );
		if(ackResult != DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send ack(msgId %s)") 
				% id
				% mit->msgid;
		}

		eraseMsgInfo(mit->obj);
	}
}

void Equipment::processEvent(const EventHttpResponse & event)
{
	if (event.httpStatus() == 200)
	{
		startInactivityTimer();
	}
	processEventForEquipment(event, *this, m_actions, &Equipment::startNextAction);
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if ( !m_timer || !event.isGeneratedBy( *m_timer ) ) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::pushBackMsgInfo(s_msgInfo& msgInfo)
{
	m_mesg.push_back(msgInfo);
}

void Equipment::eraseMsgInfo(json_spirit::mObject& obj)
{
	m_mesg.erase(
		std::remove_if(m_mesg.begin(), m_mesg.end(), [&](s_msgInfo& msgInfo) {
			return msgInfo.obj == obj;
		}),
	m_mesg.end());
}

void Equipment::getMsgInfo(const std::string &deveui,std::vector<s_msgInfo> &msgInfo)
{
	std::vector<Equipment::s_msgInfo>::reverse_iterator rit = m_mesg.rbegin();
	for (; rit!= m_mesg.rend(); ++rit)
	{
		if(rit->devEUI == deveui)
			msgInfo.push_back(*rit);
	}
}

bool Equipment::data()
{
	std::vector<Equipment::s_msgInfo> msgs = m_mesg;
	std::vector<Equipment::s_msgInfo>::iterator mit = msgs.begin();
	for (; mit!= msgs.end(); ++mit)
	{
		bool found = false;
		for(std::list<std::string>::const_iterator it= m_deveui.begin(); it != m_deveui.end(); ++it)
		{
			if(mit->devEUI == *it)
			{
				found = true;
				break;
			}
		}

		if(!found)
		{
			std::string AcknowledgeMsg = "Acknowledge (historical not found for device " + mit->devEUI + ")";
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) :historical not found for device %s")
				% mit->msgid
				% mit->devEUI;

			std::string ack = std::string(mit->topicName.c_str(), mit->topicName.size() + 1) + std::string(mit->qos.c_str(), mit->qos.size() + 1)  
								+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + mit->msgid;
			// Envoyer des acquittements.
			USHORT ackResult = DevIOLnkSend( (PSZ) id.channelInterface.c_str(),
									(PSZ) id.channelAddress.c_str(),
									(PSZ) id.equipmentCallAddress.c_str(),
									DEVIO_RID_SEND_WITH_NO_ACK,
									static_cast<ULONG>( ack.size() ),
									(PBYTE) ack.data(),
									0 );
			if(ackResult != DEVIO_OK)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send ack(msgId %s)") 
					% id
					% mit->msgid;
				return false;
			}

			eraseMsgInfo(mit->obj);
		}
	}

	if(!m_mesg.size())
		return false;

	return true;
}

bool Equipment::oneDevice() const
{
	return (m_forceOneDevice || m_oneDevice || Interface::global().oneDevice());
}

bool Equipment::forceOneDevice() const
{
	return (m_forceOneDevice || Interface::global().forceOneDevice());
}

void Equipment::setdevEui(const std::string& deveui)
{
	std::list<std::string>::iterator it = find (m_deveui.begin(), m_deveui.end(), deveui);
	if (it == m_deveui.end())
		m_deveui.push_back(deveui);
}

bool Equipment::setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	std::string equipParameters = (PCSTR)connectRequest->sEquipment[0].aucParameters;
	m_parameters = equipParameters;

	Interface::global().parameters[Interface::ParamEqType].in((PCSTR)equipParameters.c_str()).getValue(m_sEquipmentType);
	Interface::global().parameters[Interface::ParamEqPort].in((PCSTR)equipParameters.c_str()).getValue(m_port);

	return true;
}
}}
