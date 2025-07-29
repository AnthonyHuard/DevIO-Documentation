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
#include "ActionReadResult.h"
#include "ActionOnInactivity.h"

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>
#include <DevIOKitFormat.h>

#include <boost/shared_array.hpp>

namespace DevIO { namespace OneTooIE {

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
	, m_sequenceNumber(1)
	, m_sequenceName("SequenceDevIO")
	, m_notification("RES")
	, m_inactivityCounter( 0 )
	, m_inactivityEnabled( false )
	, m_hasDuration( false )
	, m_torqueCompensationFactor( 1. )
	, m_version(1)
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

void Equipment::processEvent(const EventChannel & evnt)
{
	if (evnt.data->sStatus.usChannel == DEVIO_DISCONNECTION)
	{
		unsollicitedDisconnect();
		return;
	}

	m_unsolicitedBufferRaw += std::string((PSZ)evnt.data->abyFrame, evnt.data->ulNumberOfByte);
	if (m_unsolicitedBufferRaw.find( notification() + "\r" ) == 0)
	{
		startAction(new ActionReadResult(*this));
		m_unsolicitedBufferRaw.erase(0, notification().length() + 1);
		if (m_unsolicitedBufferRaw.empty())
			return;
	}
	// DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): Message received: (%d)\n%s") % id % m_unsolicitedBufferRaw.size() % DevIO::kit::dump(m_unsolicitedBufferRaw, "\t\t\t\t\t\t\t");

	if ( m_actions.empty() )
	{
		startInactivityTimer();

		processUnsollicitedEvent();
		return;
	}

	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
	m_unsolicitedBufferRaw = "";
}

void Equipment::processUnsollicitedEvent()
{
	bool ok = false, error = false;
	size_t rawlen;
	if (m_unsolicitedBufferRaw.find( notification() + "\r" ) == 0)
	{
		startAction(new ActionReadResult(*this));
		m_unsolicitedBufferRaw.erase(0, notification().length() + 1);
		if (m_unsolicitedBufferRaw.empty())
			return;
	}
	std::string unsolicitedBuffer = ActionData::cleanUp(m_unsolicitedBufferRaw, ok, error, rawlen);
	if (error)
	{
		// DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n m_unsolicitedBufferRaw.erase(0, %s);") % rawlen;
		m_unsolicitedBufferRaw.erase(0, rawlen);
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): stuffing error") % id.equipmentAddress;
		return;
	}
	if (!ok)
		return;

	// DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n m_unsolicitedBufferRaw.erase(0, %s);") % rawlen;
	m_unsolicitedBufferRaw.erase(0, rawlen);

	processUnsollicitedEvent(unsolicitedBuffer);

	if (!m_unsolicitedBufferRaw.empty())
		processUnsollicitedEvent();
}

void Equipment::processUnsollicitedEvent(const std::string& unsolicitedBuffer)
{
	ValueMap valueList;
	size_t len;
//	size_t p;
	ActionData::Request req;
	if (ActionData::processBuffer( *this, unsolicitedBuffer, valueList, req, len ))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): request (%X) nbFields (%d)") % id.equipmentAddress % (unsigned int)req % valueList.size();
		const char* address = "";
		switch (req)
		{
		case ActionData::GetCurrentValues: if (len != 4 ) address = "CURRENT_VALUES"; break;
		}

		processValues(address, valueList); // TODO
	}
	else if (req == ActionData::GetCurrentValues && valueList.size() == 0)
	{
		Value::Ptr v(new Value);
		v->devioType = DEVIO_DATA_ULONG;
		v->devioValue.ul = 0;
		valueList.insert(std::make_pair(ActionData::opStopStreaming, v));
		processValues("", valueList);
	}
/*	else if ((p = m_unsolicitedBuffer.find("\x04\xff")) != std::string::npos)
	{
		m_unsolicitedBuffer.erase(0, p + 2);
	} */
}

void Equipment::processValues(const char *address, const ValueMap& vl)
{
	ActionData::BlocToFieldsMap::const_iterator bfi = ActionData::blocToFields.find(address);
	if (bfi == ActionData::blocToFields.end())
		return;

	ActionData::FieldList::const_iterator fli = ActionData::fieldList.find(m_version);
	if (fli == ActionData::fieldList.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): unknown protocol version (%s)") % id.equipmentAddress % m_version;
		return;
	}

	/*
	size_t strsize = 0;
	for (ValueMap::const_iterator ii = vl.begin(); ii != vl.end(); ++ii)
	{
	}
	*/
	ULONG ulStrLen0 = 0, ulStrLen = 0;
	for (ValueMap::const_iterator vi = vl.begin(); vi != vl.end(); ++vi)
	{
		if (vi->second->devioType == DEVIO_DATA_STRING)
			ulStrLen0 += vi->second->devioValue.sBuffer.usLengthMax;
	}
	ULONG usLen = sizeof(DEVIO_SRV_READ) + (vl.size() - 1) * sizeof(DEVIO_SRV_OBJECT) + ulStrLen0;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->hEquipmentHandle						= DEVIO_NO_HANDLE;
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), address);

	size_t i = 0;
	PCHAR pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + (vl.size() - 1) * sizeof(DEVIO_SRV_OBJECT);
	PCHAR pvData0 = pvData;
	for (ValueMap::const_iterator ii = vl.begin(); ii != vl.end(); ++ii)
	{
		ActionData::FieldToBlocMap::const_iterator fbi = bfi->second.find((ActionData::FieldCode)ii->first);
		if (fbi == bfi->second.end() || fbi->second.address.empty())
			continue;

		ActionData::FieldListVersion::const_iterator fdi = fli->second.find(ii->first);
		if (fdi == fli->second.end())
			continue;

		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];

		strcpy((PSZ)object.aucAddress, fbi->second.address.c_str());
		object.sTime = DevIOTime::now();
		object.usTypeIO = DEVIO_INPUT;
		object.usType = fdi->second.devioType;
		if (fbi->second.type != DEVIO_SERVER)
			object.usType = fbi->second.type;
		if (object.usType == DEVIO_DATA_STRING)
		{
			object.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
			object.sValue.sBuffer.usLength = 0;
			object.sValue.sBuffer.usLengthMax = ii->second->devioValue.sBuffer.usLengthMax;
			object.sValue.sBuffer.pvData = pvData;
			pvData += object.sValue.sBuffer.usLengthMax;
			ulStrLen += object.sValue.sBuffer.usLengthMax;
		}
		object.hHandle = DEVIO_NO_HANDLE;

		DevIO::kit::RefValue source( static_cast<e_DEVIO_Objects>(ii->second->devioType), ii->second->devioValue );
		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
		object.usState = devioValue << source;

		++i;
	}
	pSrvRead->usNumberOfData = i;

	if (ulStrLen != 0 && i != vl.size())
	{
		pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + (i - 1) * sizeof(DEVIO_SRV_OBJECT);
		memmove(pvData, pvData0, ulStrLen);
	}

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				sizeof(DEVIO_SRV_READ) + (i - 1) * sizeof(DEVIO_SRV_OBJECT) + ulStrLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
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

	DevIOParameters& parameters = Interface::global().parameters;
	parameters[Interface::ParamEqSeqNum].in(equipParameters.c_str()).getValue(m_sequenceNumber);
	setParameter(m_sequenceNumber, ActionData::opSeqNum);
	parameters[Interface::ParamEqSeqName].in(equipParameters.c_str()).getValue(m_sequenceName);
	parameters[Interface::ParamEqNotification].in(equipParameters.c_str()).getValue(m_notification);
	parameters[Interface::ParamEqProtocolVersion].in(equipParameters.c_str()).getValue(m_version);

	if (parameters[ Interface::ParamIeEqInactivityTimeout ].in(equipParameters.c_str()).isSet())
		parameters[ Interface::ParamIeEqInactivityTimeout ].in(equipParameters.c_str()).getValue(m_inactivityTimeout);

	setParameter((BYTE)2, ActionData::opProgAccessory);
	setParameter((BYTE)1, ActionData::opProgType);
	if (version() == 1)
	{
		setParameter(0.f, ActionData::opProgMinAngle);
		setParameter(99.f, ActionData::opProgMaxAngle);
		setParameter(m_sequenceName, ActionData::opSeqName);
		setParameter("ProgSerrage", ActionData::opProgName);
	}
	setParameter(m_sequenceNumber, ActionData::opSeqNum);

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

void Equipment::setParameter(DevIO::kit::Value& val, ActionData::FieldCode c)
{
	m_sequenceFields[c].reset(new Value(val.type, val.value()));
}

void Equipment::setParameter(BYTE val, ActionData::FieldCode c)
{
	_DEVIO_VALUE dv; dv.by = val;
	DevIO::kit::AutoValue value(DEVIO_DATA_BYTE, dv);
	setParameter(value, c);
}

void Equipment::setParameter(USHORT val, ActionData::FieldCode c)
{
	_DEVIO_VALUE dv; dv.us = val;
	DevIO::kit::AutoValue value(DEVIO_DATA_USHORT, dv);
	setParameter(value, c);
}

void Equipment::setParameter(ULONG val, ActionData::FieldCode c)
{
	_DEVIO_VALUE dv; dv.ul = val;
	DevIO::kit::AutoValue value(DEVIO_DATA_ULONG, dv);
	setParameter(value, c);
}

void Equipment::setParameter(FLOAT val, ActionData::FieldCode c)
{
	_DEVIO_VALUE dv; dv.f = val;
	DevIO::kit::AutoValue value(DEVIO_DATA_FLOAT, dv);
	setParameter(value, c);
}

void Equipment::setParameter(const std::string& val, ActionData::FieldCode c)
{
	DevIO::kit::AutoValue value(DEVIO_DATA_STRING, 256);
	value << val;
	setParameter(value, c);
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
	pSrvRead->sObject[0].usState = devioValue << (ULONG)(m_duration.lTimeT * 1000UL + m_duration.sMs);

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
