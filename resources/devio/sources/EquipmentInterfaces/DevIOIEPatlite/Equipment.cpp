//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2010					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4786 4275 4503 4251 )
#endif

#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventChannel.h"
#include "ActionOnInactivity.h"

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>
#include <DevIOKitFormat.h>

#include <boost/shared_array.hpp>

namespace DevIO { namespace PatliteIE {

typedef void (Equipment::*StartNextAction)();

template<class Event>
void processEventForEquipment(const Event & evnt, Equipment & equipment, Equipment::ActionQueue & m_actions, StartNextAction startNextAction)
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
		Action::Result result = m_actions.front()->processEventBySubAction( evnt );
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
	, m_renamed( false )
	, m_timer( 0 )
	, m_inactivityTimeout( Interface::global().inactivityTimeout() )
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
	, m_needZero(false)
	, m_inactivityCounter( 0 )
	, m_inactivityEnabled( false )
	, m_hasDuration( false )
	, m_torqueCompensationFactor( 1. )
{
	m_periodicTimer = new DevIOTimer(this, &Equipment::onPeriodicTimer);
	m_periodicTimer->start(1000UL, true);
}

Equipment::~Equipment()
{
	if ( m_timer )
		delete m_timer;

	if ( m_periodicTimer )
		delete m_periodicTimer;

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
	if (delay == 0)
		delay = m_timeOut;
/*
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): Waiting %d ms")
		% id
		% delay;
*/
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
	startInactivityTimer();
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
	//setConnected(false);
}

void Equipment::processEvent(const EventTimerEquipment & evnt)
{
	if ( !m_timer || !evnt.isGeneratedBy( *m_timer ) ) return;

	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventChannel & evnt, const std::string& frame)
{
	if (evnt.data->sStatus.usChannel == DEVIO_DISCONNECTION)
	{
		unsollicitedDisconnect();
		return;
	}

	if ( m_actions.empty() )
	{
		// DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): Message received: (%d)\n%s") % id % m_unsolicitedBuffer.size() % DevIO::kit::dump(m_unsolicitedBuffer, "\t\t\t\t\t\t\t");

		if (frame.length() == 27)
			processUnsollicitedEvent(frame);
		return;
	}

	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
	m_unsolicitedBuffer = "";
}

void Equipment::processUnsollicitedEvent(const std::string& frame)
{
	startInactivityTimer();

	ULONG data = (BYTE)frame[23];
	data = data * 256 + (BYTE)frame[24];

	ULONG rssi = (BYTE)frame[7];
	rssi = rssi * 256 + (BYTE)frame[8];

	ULONG usLen = sizeof(DEVIO_SRV_READ) + (6+15+1 - 1) * sizeof(DEVIO_SRV_OBJECT);
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 6+15+1;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());

	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "STATUS");

	std::ostringstream oss;

	DevIOTime now = DevIOTime::now();
	int i = 0;
	ULONG mask = 7;
	int j = 0;
	for (int i = 0; i < 6; ++i)
	{
		BYTE val = (BYTE)((data & (mask << (i * 3))) >> (i * 3));

		{
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[j++];
		oss.str("");
		oss << "[" << std::dec << i << "]";
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usTypeIO = DEVIO_INPUT;
		if (i == 5)
			object.usType = DEVIO_DATA_BOOL;
		else
			object.usType = DEVIO_DATA_USHORT;
		object.hHandle = DEVIO_NO_HANDLE;
		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
		if (i == 5)
			object.usState = devioValue << (val == 0 ? false : true);
		else
			object.usState = devioValue << val;
		}

		for (int k = 0; i < 5 && k < 3; ++k)
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[j++];
			oss.str("");
			oss << "[" << std::dec << i << "/" << k << "]";
			strcpy((PSZ)object.aucAddress, oss.str().c_str());
			object.sTime = now;
			object.usTypeIO = DEVIO_INPUT;
			object.usType = DEVIO_DATA_BOOL;
			object.hHandle = DEVIO_NO_HANDLE;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
			object.usState = devioValue << (BOOL)((val & (1 << k)) == 0 ? false : true);
		}
	}
	{
		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[j++];
		oss.str("");
		oss << "[rssi]";
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = DEVIO_DATA_USHORT;
		object.hHandle = DEVIO_NO_HANDLE;
		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
		object.usState = devioValue << rssi;
	}

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
}

void Equipment::processValues(const char *address, const ValueMap& vl)
{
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

void Equipment::timerTimeout(const DevIOTimerEvent & evnt)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment(id, evnt ) );
}

void Equipment::processEvent(const EventTimerEquipmentInactivity & evnt)
{
	return; // Rien pour l'instant

	publishCurrentRoundTrip();

	if ( m_inactivityTimeout != 0 && m_inactivityEnabled )
	{
		// Inactivity => keep alive
		if (++m_inactivityCounter >= m_inactivityTimeout)
		{
			m_inactivityCounter = 0;
			startAction( new ActionOnInactivity(*this) );
		}
	}
}

void Equipment::onPeriodicTimer(const DevIOTimerEvent & evnt)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipmentInactivity( id, evnt )
		);
}

void Equipment::startInactivityTimer()
{
	m_inactivityEnabled = true;
	m_inactivityCounter = 0;
}

void Equipment::stopInactivityTimer()
{
	m_inactivityEnabled = false;
	m_inactivityCounter = 0;
}

bool Equipment::setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	std::string equipParameters = (PCSTR)connectRequest->sEquipment[0].aucParameters;

	return true;
}

void Equipment::renameTo( const EquipmentId& id )
{
	newId = id;
	m_renamed = true;
}

void Equipment::renameOk()
{
	m_renamed = false;
	const_cast<EquipmentId&>(id) = newId;
	newId = EquipmentId();
}

void Equipment::publishCurrentRoundTrip()
{
	if (!m_hasDuration)
		return;

	ULONG usLen = sizeof(DEVIO_SRV_READ);
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 1;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());

	strcpy((PSZ)pSrvRead->sObject[0].aucAddress, "ROUND_TRIP");
	pSrvRead->sObject[0].sTime = DevIOTime::now();
	pSrvRead->sObject[0].usTypeIO = DEVIO_INPUT;
	pSrvRead->sObject[0].usType = DEVIO_DATA_ULONG;
	pSrvRead->sObject[0].hHandle = DEVIO_NO_HANDLE;

	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(pSrvRead->sObject[0].usType), pSrvRead->sObject[0].sValue );
	pSrvRead->sObject[0].usState = devioValue << (ULONG)(m_duration.lTimeT * 1000 + m_duration.sMs);

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());

	m_hasDuration = false;
}

void Equipment::setDuration(const DevIODuration& d)
{
//	DevIO::kit::ScreenMsg(DEVIO_SCR_WHITE, "\n Equipment::setDuration %s") % d;
	m_duration = d;
	m_hasDuration = true;
}

} }
