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

#include <boost/shared_array.hpp>
#include <iterator>

namespace DevIO { namespace CognexIE {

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
	, m_inactivityCounter( 0 )
	, m_inactivityEnabled( false )
	, m_hasDuration( false )
	, m_disconnectAfter( 0 )
{
	// Pas de traitement périodique
	m_periodicTimer = 0;//new DevIOTimer(this, &Equipment::onPeriodicTimer);
	//m_periodicTimer->start(1000UL, true);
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
		/* Interface::global().checkCallAddress() ? (PSZ)id.channelInterface.c_str() : */ "",
		/* Interface::global().checkCallAddress() ? (PSZ)id.channelAddress.c_str() : */ "",
		(PSZ)id.equipmentAddress.c_str(),
		"",
		(PSZ)Interface::global().internalName().c_str());

	if (unsollicitedCallResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): Error %s in DevIOReqUnsollicitedCall(UNSOLLICITED_DISCONNECTION)")
			% id
			% DevIOStatus2Text((e_DEVIO_Status)unsollicitedCallResult);
	}
	if (!Interface::global().checkCallAddress())
		DevIOLnkDisconnect((PSZ) id.channelInterface.c_str(), (PSZ)id.equipmentCallAddress.c_str(), id.handle);
	setConnected(false);
}

void Equipment::processEvent(const EventTimerEquipment & evnt)
{
	if ( !m_timer || !evnt.isGeneratedBy( *m_timer ) ) return;

	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventChannel & evnt)
{
	if (evnt.channelStatus() == DEVIO_DISCONNECTION)
	{
		unsollicitedDisconnect();
		return;
	}

	if ( m_actions.empty() )
	{
		std::string response = std::string((PSZ)evnt.data->abyFrame, evnt.data->ulNumberOfByte);

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : Message received : %s") %id % response;

		processUnsollicitedEvent(response);
		return;
	}

	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processUnsollicitedEvent(const std::string &response)
{
	if (m_eqType == Cognex)
		processUnsollicitedEventCognex(response);
	else if (m_eqType == Rx)
		processUnsollicitedEventRx(response);
}

void Equipment::processUnsollicitedEventRx(const std::string &response)
{
	startInactivityTimer();

	if (response.length() < 1 || response[0] != '+')
		return;

	std::string toSend = (m_rxCurrentSerial.find("SER ") == 0 ? m_rxCurrentSerial : "SER " + m_rxCurrentSerial) +
							"###" +
							(m_rxCurrentReference.find("PNR ") == 0 ? m_rxCurrentReference : "PNR " + m_rxCurrentReference) + "\x0D";

	DevIOLnkSend( (PSZ) id.channelInterface.c_str(),
				(PSZ) id.channelAddress.c_str(),
				(PSZ) id.equipmentCallAddress.c_str(),
				DEVIO_RID_SEND_WITH_NO_ACK,
				static_cast<ULONG>( toSend.size() ),
				(PBYTE) toSend.data(),
				id.handle );
	
	startTimer();
}

void Equipment::cognexStopCommand()
{
	startInactivityTimer();

	std::string toSend = "\x02#stop;\r\n";

	DevIOLnkSend( (PSZ) id.channelInterface.c_str(),
				(PSZ) id.channelAddress.c_str(),
				(PSZ) id.equipmentCallAddress.c_str(),
				DEVIO_RID_SEND_WITH_NO_ACK,
				static_cast<ULONG>( toSend.size() ),
				(PBYTE) toSend.data(),
				id.handle );
	
	startTimer();
}

void Equipment::processUnsollicitedEventCognex(const std::string &response)
{
	startInactivityTimer();

	sendRawBuffer(response);

	std::string message = response;
	while (true)
	{
		if (message.length() < 10 && (message.empty() || message[0] != '\x2'))
			return; // Pas de STX

		std::string line = message.substr(1);
		std::string::size_type p = line.find("\r\n");
		if (p == std::string::npos)
			return;

		line.erase(p);
		message.erase(0, p+3);

		std::vector<std::string> values;

		while (!line.empty())
		{
			std::string token;
			if ((p = line.find('_')) == std::string::npos)
			{
				token = line;
				line = "";
			}
			else
			{
				token = line.substr(0, p);
				line.erase(0, p + 1);
			}
			values.push_back(token);
		}

		if (values.size() == 3)
		{
			std::string record = values[0] + "#" + values[1] + "#" + values[2];
			values.push_back(record);
		}

		ULONG usLen = sizeof(DEVIO_SRV_READ) + (values.size() - 1) * sizeof(DEVIO_SRV_OBJECT) + 4 * response.length();
		DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
		PCHAR pvAdditionalData = (PCHAR)&pSrvRead.get()->sObject[values.size()];
		memset(pSrvRead.get(), 0, usLen);

		pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
		pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
		pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
		pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
		pSrvRead->usNumberOfData = values.size();
		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());

		strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), "DATA");

		DevIOTime now = DevIOTime::now();
		int i = 0;
		for (size_t i = 0; i < values.size(); ++i)
		{
			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
			std::ostringstream oss;
			oss << "[" << std::dec << i << "]";
			strcpy((PSZ)object.aucAddress, oss.str().c_str());
			object.sTime = now;
			object.usTypeIO = DEVIO_INPUT;
			object.usType = DEVIO_DATA_STRING;
			if (object.usType == DEVIO_DATA_STRING)
			{
				object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
				object.sValue.sBuffer.usLength = 2 * values[i].size();
				object.sValue.sBuffer.usLengthMax = 2 * values[i].size();
				object.sValue.sBuffer.pvData = pvAdditionalData;
				pvAdditionalData += object.sValue.sBuffer.usLengthMax;
			}
			object.hHandle = DEVIO_NO_HANDLE;
			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
			object.usState = devioValue << values[i];
		}

		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					pSrvRead.get(),
					usLen,
					DEVIO_PRIORITY_MIDLE_HIGHT);

		frameReceived();

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	}
}

void Equipment::sendRawBuffer(const std::string &response)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ) + 2 * response.length();
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	PCHAR pvAdditionalData = (PCHAR)&pSrvRead.get()->sObject[1];
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 1;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());

	DevIOTime now = DevIOTime::now();
	DEVIO_SRV_OBJECT& object = pSrvRead->sObject[0];
	strcpy((PSZ)object.aucAddress, "RAW");
	object.sTime = now;
	object.usTypeIO = DEVIO_INPUT;
	object.usType = DEVIO_DATA_STRING;
	if (object.usType == DEVIO_DATA_STRING)
	{
		object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		object.sValue.sBuffer.usLength = 2 * response.length();
		object.sValue.sBuffer.usLengthMax = 2 * response.length();
		object.sValue.sBuffer.pvData = pvAdditionalData;
		pvAdditionalData += object.sValue.sBuffer.usLengthMax;
	}
	object.hHandle = DEVIO_NO_HANDLE;
	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
	object.usState = devioValue << response;

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
}

void Equipment::frameReceived()
{
	if (m_disconnectAfter == 0)
		return;

	m_disconnectAfter -= 1;

	if (m_disconnectAfter == 0)
	{
		unsollicitedDisconnect();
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

void Equipment::timerTimeout(const DevIOTimerEvent & evnt)
{
	Interface::global().eventManager.pushEvent( new EventTimerEquipment(id, evnt ) );
}

void Equipment::processEvent(const EventTimerEquipmentPeriodic & evnt)
{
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
	pSrvRead->sObject[0].usState = devioValue << ((ULONG)m_duration.lTimeT * 1000 + m_duration.sMs);

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());

	m_hasDuration = false;
}

void Equipment::onPeriodicTimer(const DevIOTimerEvent & evnt)
{
	Interface::global().eventManager.pushEvent(
		new EventTimerEquipmentPeriodic( id, evnt )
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
	std::string eqType;
	Interface::global().parameters[ Interface::ParamEqType ].in(equipParameters.c_str()).getValue(eqType);
	if (eqType == "COGNEX")
		m_eqType = Cognex;
	else if (eqType == "RX")
		m_eqType = Rx;
	else
		return false;

	Interface::global().parameters[ Interface::ParamEqDisconnectAfter ].in(equipParameters.c_str()).getValue(m_disconnectAfter);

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

} }
