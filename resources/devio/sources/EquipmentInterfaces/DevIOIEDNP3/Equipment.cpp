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
#pragma warning( disable : 4786 4275 4503 )
#endif

#include "stdafx.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"

namespace DevIO { namespace DNP3IE {

typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & event, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
{
	// Remarque: m_actions et startNextAction sont transmis en arguments pour passer outre leur déclaration private dans Equipment.

	if (m_actions.empty())
	{
		// Reception d'un évenement inattendu
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Unexpected event for Equipment(%s)") % equipment.id;
		return;
	}

	try
	{
		// Poursuivre la 1ere action de la file
		Action::Result result = m_actions.front()->processEventBySubAction(event);
		if (result == Action::StillActive)
		{
			// L'action se poursuivra à la réception du prochain évenement
			return;
		}

		m_actions.front()->traceEnd(result);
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
	: id(aId)
	, m_connected(false)
	, m_timer(0)
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
	, m_saInfo(Interface::global().saInfo())
	, m_tlsInfo(Interface::global().tlsInfo())
	, m_dualEndPointEnabled(Interface::global().dualEndPointEnabled())
	, m_unsolEnabled(Interface::global().unsolEnabled())
	, m_tcpPortListener(Interface::global().tcpPortListener())
	, m_localUdpPort(Interface::global().localUdpPort())
{

}

Equipment::~Equipment()
{
	if (m_timer)
		delete m_timer;

	while (!m_actions.empty())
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
}

void Equipment::startTimer(unsigned long delay)
{
	if (delay == 0)
		delay = m_timeOut;

	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Waiting %d ms in Equipment(%s)")
		% delay
		% id;

	if (!m_timer)
		m_timer = new DevIOTimer(this, &Equipment::timerTimeout);

	m_timer->start(delay);
}

void Equipment::stopTimer()
{
	if (m_timer)
	{
		delete m_timer;
		m_timer = 0;
	}
}

void Equipment::startAction(Action * pAction)
{
	Action::Ptr action(pAction);

	// Empiler l'action
	m_actions.push(action);

	if (m_actions.size() == 1)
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

void Equipment::processEvent(const EventCallbackConnect& event)
{
	processEventForEquipment(event, *this, m_actions, &Equipment::startNextAction);
}

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if (!m_timer || !event.isGeneratedBy(*m_timer)) return;
	
	processEventForEquipment(event, *this, m_actions, &Equipment::startNextAction);
}

void Equipment::timerTimeout(const DevIOTimerEvent & event)
{
	Interface::global().eventManager.pushEvent(new EventTimerEquipment(id, event));
}

unsigned __int64 Equipment::filetimeToTimetMs(const FILETIME& ft)
{
	ULARGE_INTEGER ull;
	ull.LowPart = ft.dwLowDateTime;
	ull.HighPart = ft.dwHighDateTime;

	return ull.QuadPart / 10000ULL - 11644473600000ULL;
}

time_t Equipment::fileWriteTime(HANDLE hConfigFile)
{
	FILETIME lastWriteTime;
	time_t ftime_t = time(NULL);
	try {
		::GetFileTime(hConfigFile, NULL, NULL, &lastWriteTime);
		ftime_t = filetimeToTimetMs(lastWriteTime);
	}
	catch (std::exception const& e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "fileWriteTime error : %s")
		% e.what();
	}

	return ftime_t;
}

bool Equipment::setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	std::string configurationFile;
	std::string equipParameters = (PCSTR)connectRequest->sEquipment[0].aucParameters;
	Interface::global().parameters[Interface::Interface::ParamIeEqConfigurationFile].in((PCSTR)equipParameters.c_str()).getValue(DevIOParameter::vc8ToVc6(configurationFile));
	
	if (!configurationFile.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s): Loading configuration from file %s")
			% id
			% configurationFile;
		return Interface::global().readConfigurationFile(configurationFile, m_saInfo, m_tlsInfo, m_unsolEnabled, m_dualEndPointEnabled, m_tcpPortListener, m_localUdpPort);
	}
	return true;
}

void Equipment::startNextAction()
{
	while (!m_actions.empty())
	{
		try
		{
			// Démarrer la 1ere action de la file
			Action::Result result = m_actions.front()->doStart();
			if (result == Action::StillActive)
			{
				// L'action se poursuivra à la réception du prochain évenement
				return;
			}

			m_actions.front()->traceEnd(result);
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

void Equipment::unsollicitedDisconnect()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): unsollicited disconnection \n") % id;
	USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_DISCONNECTION,
		"",
		"",
		(PSZ)id.equipmentAddress.c_str(),
		(PSZ)id.equipmentCallAddress.c_str());

	if (unsollicitedCallResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
	}
}

void Equipment::unsollicitedConnect()
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): unsollicited Connection \n") % id;
	USHORT unsollicitedCallResult = DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_CONNECTION,
		"",
		"",
		(PSZ)id.equipmentAddress.c_str(),
		(PSZ)id.equipmentCallAddress.c_str());

	if (unsollicitedCallResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_CONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
		return;
	}

	// Éviter d'avoir plusieurs demandes de connexion si plusieurs messages arrivent en même temps!!.
	setConnected(true);
}
}}
