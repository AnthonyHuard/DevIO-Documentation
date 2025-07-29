//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2016					  |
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
#include <DevIOKitScrambleText.h>

namespace DevIO { namespace AK255IE {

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
	, m_eqVersion(AKCS)
	, m_connected( false )
	, m_timer( 0 )
	, m_inactivityTimer( 0 )
	, m_inactivityTimeout( Interface::global().inactivityTimeout())
	, m_timeZone(0)
	, m_dayLight(false)
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
	, m_uploadSize(0)
	, m_downloadSize(0)
	, m_nbRequests(0)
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

void Equipment::sendUnsolicitedStatistics(long upl, long dnl)
{
	int nbData = 2;

	ULONG allocSize = sizeof( DEVIO_SRV_READ ) + ( ( nbData - 1 ) * sizeof( DEVIO_SRV_OBJECT ) );
	PDEVIO_SRV_READ unsolicitedData = (PDEVIO_SRV_READ) DevIOMemAlloc( allocSize ); 

	if ( unsolicitedData )
	{
		memset(unsolicitedData,0,sizeof(DEVIO_SRV_READ));
		unsolicitedData->hEquipmentHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->hBlocHandle = DEVIO_NO_HANDLE ;
		unsolicitedData->usNumberOfData = nbData;
		
		memcpy((PSZ)unsolicitedData->aucEquipmentAddress,id.equipmentAddress.c_str(),id.equipmentAddress.length());
		strcpy((PSZ)unsolicitedData->aucBlocAddress,"STATISTICS");
		unsolicitedData->usBlocTypeIO = DEVIO_INPUT;

		for ( int i = 0; i < nbData; i++ )
		{
			unsolicitedData->sObject[i].usTypeIO = DEVIO_INPUT;
			unsolicitedData->sObject[i].sTime = DevIOTime::now();
		}

		int n = 0;
		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "UPLOAD_SIZE_INC");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_ULONG;
		unsolicitedData->sObject[n].sValue.ul = upl;
		n += 1;
		
		strcpy((PSZ)unsolicitedData->sObject[n].aucAddress , "DOWNLOAD_SIZE_INC");
		unsolicitedData->sObject[n].usType = DEVIO_DATA_ULONG;
		unsolicitedData->sObject[n].sValue.ul = dnl;
		n += 1;

		// transmision des données vers le serveur
		DevIOReqSendL((PSZ)Interface::global().serverName().c_str(),
							(USHORT)DEVIO_RID_UNSOLLICITED_READ,
							(PVOID)unsolicitedData,
							allocSize,
							(USHORT)DEVIO_PRIORITY_MIDLE_HIGHT);
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, unsolicitedData);

		DevIOMemFree((PCHAR)unsolicitedData);
	}
}

void Equipment::updateStatistics(long upl, long dnl)
{
	m_uploadSize += upl;
	m_downloadSize += dnl;
	m_nbRequests += 1;
}

void Equipment::returnStatistics(DevIOAutoRequest<DEVIO_SRV_READWRITE>& readRequest)
{
	DevIOTime now = DevIOTime::now();

	bool resetUpl = false, resetDnl = false, resetNbReq = false;
	for (int i = 0; i < readRequest->usNumberOfData; ++i)
	{
		readRequest->sObject[i].sTime = now;

		bool isLong = false;
		if (readRequest->sObject[i].usType == DEVIO_DATA_ULONG || readRequest->sObject[i].usType == DEVIO_DATA_LONG)
			isLong = true;
		else if (readRequest->sObject[i].usType != DEVIO_DATA_DOUBLE)
		{
			readRequest->sObject[i].usState = DEVIO_BAD_CONFIG;
			continue;
		}

		std::string address((PSZ)readRequest->sObject[i].aucAddress);
		if (address == "DOWNLOAD_SIZE")
		{
			if (isLong)
				readRequest->sObject[i].sValue.ul += m_downloadSize;
			else
				readRequest->sObject[i].sValue.d += double(m_downloadSize);
			resetDnl = true;
		}
		else if (address == "DOWNLOAD_SIZE_INC")
		{
			if (isLong)
				readRequest->sObject[i].sValue.ul = m_downloadSize;
			else
				readRequest->sObject[i].sValue.d = double(m_downloadSize);
			resetDnl = true;
		}
		else if (address == "UPLOAD_SIZE")
		{
			if (isLong)
				readRequest->sObject[i].sValue.ul += m_uploadSize;
			else
				readRequest->sObject[i].sValue.d += double(m_uploadSize);
			resetUpl = true;
		}
		else if (address == "UPLOAD_SIZE_INC")
		{
			if (isLong)
				readRequest->sObject[i].sValue.ul = m_uploadSize;
			else
				readRequest->sObject[i].sValue.d = double(m_uploadSize);
			resetUpl = true;
		}
		else if (address == "NB_REQUESTS")
		{
			if (isLong)
				readRequest->sObject[i].sValue.ul += m_nbRequests;
			else
				readRequest->sObject[i].sValue.d += double(m_nbRequests);
			resetNbReq = true;
		}
		else if (address == "NB_REQUESTS_INC")
		{
			if (isLong)
				readRequest->sObject[i].sValue.ul = m_nbRequests;
			else
				readRequest->sObject[i].sValue.d = double(m_nbRequests);
			resetNbReq = true;
		}
		else
			readRequest->sObject[i].usState = DEVIO_BAD_CONFIG;

		readRequest->sObject[i].usState = DEVIO_OK;
	}

	if (resetDnl)
		m_downloadSize = 0;
	if (resetUpl)
		m_uploadSize = 0;
	if (resetNbReq)
		m_nbRequests = 0;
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
	Interface::global().eventManager.pushEvent( new EventTimerEquipmentInactivity( id, event ) );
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

bool Equipment::setEquipmentParameters(PDEVIO_SRV_IOCTRL_EQUIPMENT request)
{
	std::string equipmentParams = (PCSTR)request->sEquipment[0].aucParameters;

	m_user = (PCSTR)request->sEquipment[0].aucUser;
	std::string passwd = (PCSTR)request->sEquipment[0].aucPassword;
	char pwd[DEVIO_LEN_PASSWORD + 1];
	// Test pour traiter le cas des password deja encodes
	if (DevIOKitUnscrambleText64(passwd.c_str(), pwd, DEVIO_LEN_PASSWORD) == DEVIO_OK)
		m_pwd = pwd;
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n password Error");
		return false;
	}

	std::string eqVersion;

	Interface::global().parameters[Interface::ParamIeEqVersion].in((PCSTR)equipmentParams.c_str()).getValue(eqVersion);

	if (boost::algorithm::iequals(eqVersion, "AK255"))
	{
		m_eqVersion = Equipment::AK2555;
	}
	else if(boost::algorithm::iequals(eqVersion, "AKCS"))
	{
		m_eqVersion = Equipment::AKCS;
	}

	if( m_user.length() && m_pwd.length())
		return true;

	return false;
}

} }
