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
#include "ActionData.h"

#include <DevIOKitTrace.h>
#include <DevIOKitValue.h>

#include <boost/shared_array.hpp>
#include <boost/assign.hpp>
#include <boost/regex.hpp>
#include <boost/cast.hpp>
#include <iterator>

namespace DevIO { namespace DynaSAMIE {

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
	, m_handle(DEVIO_NO_HANDLE)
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
	, m_buttonEnable( 0 )
	, m_buttonCount( 0 )
	, m_wrenchMode(std::numeric_limits<unsigned short>::max())
	, m_streamingOn(false)
	, m_streamingDuration(0)
	, m_streamingPeriod(0)
	, m_streamTorque(false)
	, m_streamingCount(0)
{
	m_buttonCounter[0] = 0;
	m_buttonCounter[1] = 0;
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

		m_inputBuffer += response;

		std::string parseOk;
		boost::smatch mr;
		size_t p = std::string::npos;
		while (boost::regex_search(m_inputBuffer, mr, boost::regex("\\[[^]]*\\]"), boost::regex_constants::match_default))
		{
			if (mr[0].matched)
				parseOk += mr[0].str();
			m_inputBuffer.erase(0, mr.prefix().length() + mr[0].length());
		}

		if (!parseOk.empty())
			processUnsollicitedEvent(parseOk);
		return;
	}

	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processUnsollicitedEvent(const std::string &response)
{
	startInactivityTimer();

	size_t descNo;
	std::string parameter, formattedString;
	ActionData::TextValues textValues;
	USHORT error = ActionData::searchResponse(*this, response, descNo, parameter, formattedString, textValues);

	if (error != DEVIO_OK)
		return;

	USHORT devioType = ActionData::commandList[descNo].devioType;
	if (descNo == 45) // Stop streaming
	{
		// Prétendre que le start est passé à 0
		formattedString = "0";
		descNo = 44;
		parameter = m_lastStreamingParameter;
	}
	else if (descNo == 65 || descNo == 66)
	{
		if ((buttonCount() & (1 << (descNo - 65))) != 0)
		{
			devioType = DEVIO_DATA_USHORT;
			std::ostringstream oss;
			oss << (++m_buttonCounter[descNo - 65]);
			formattedString = oss.str();
		}
		else
			formattedString = "1";
	}

	if (ActionData::commandList[descNo].devioType == DEVIO_BLOC)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s) : Incoming request : %s") % id % ActionData::commandList[descNo].description;

		processUnsollicitedEvent(descNo, parameter, textValues);
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLUE, "\n Equipment(%s) : Incoming request : %s = %s") % id % ActionData::commandList[descNo].description % formattedString;

		sendUnsollicitedData(descNo, devioType, parameter, formattedString);
		if ((descNo == 65 || descNo == 66) && (buttonCount() & (1 << (descNo - 65))) == 0)
		{
			formattedString = "0";
			sendUnsollicitedData(descNo, devioType, parameter, formattedString);
		}
	}

	size_t pos = response.find("]");
	if (pos != std::string::npos && response.length() > pos + 1)
	{
		std::string frame = response.substr(pos + 1);
		processUnsollicitedEvent(frame);
	}
}

std::map<std::string, std::string> lightLogMap = {
	{"ROUND_TRIP", "Round trip time"},
	{"#13", "Current release angle value"},
	{"#25", "Current torque value"},
};

void Equipment::sendUnsollicitedData(size_t descNo, USHORT devioType, const std::string& parameter, const std::string& formattedString)
{
	ULONG usLen = boost::numeric_cast<ULONG>(sizeof(DEVIO_SRV_READ) + 2 * formattedString.size());
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->sHeader.sTimeResponse					= DevIOTime::now();
	pSrvRead->hEquipmentHandle						= handle();
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 1;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
	// strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());

	std::ostringstream oss;
	oss << "#" << std::dec << descNo;
	if (ActionData::commandList[descNo].hasParameter)
	{
		oss << "/" << parameter;
	}

	strcpy((PSZ)pSrvRead->sObject[0].aucAddress, oss.str().c_str());
	pSrvRead->sObject[0].sTime = DevIOTime::now();
	pSrvRead->sObject[0].usTypeIO = DEVIO_INPUT;
	pSrvRead->sObject[0].usType = devioType;
	if (pSrvRead->sObject[0].usType == DEVIO_DATA_STRING)
	{
		pSrvRead->sObject[0].sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
		pSrvRead->sObject[0].sValue.sBuffer.usLength = boost::numeric_cast<USHORT>(2 * formattedString.size());
		pSrvRead->sObject[0].sValue.sBuffer.usLengthMax = pSrvRead->sObject[0].sValue.sBuffer.usLength;
		pSrvRead->sObject[0].sValue.sBuffer.pvData = pSrvRead.get() + 1;
	}
	pSrvRead->sObject[0].hHandle = DEVIO_NO_HANDLE;

	DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(pSrvRead->sObject[0].usType), pSrvRead->sObject[0].sValue );
	pSrvRead->sObject[0].usState = devioValue << formattedString;

	if (descNo == 35) // Wrench task flags
		needZero( (devioValue.value().us & 1) == 1 );

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	std::map<std::string, std::string>::const_iterator ii;
	if ((ii = lightLogMap.find(oss.str())) == lightLogMap.end())
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	else
		/*DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : %s = <%s>") %id % ii->second % formattedString*/;
}

void Equipment::processUnsollicitedEvent(size_t descNo, const std::string& parameter, const ActionData::TextValues &textValues)
{
	ULONG usLen = boost::numeric_cast<ULONG>(sizeof(DEVIO_SRV_READ) + (ActionData::commandList[descNo].recordDesc.size() - 1) * sizeof(DEVIO_SRV_OBJECT));
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->sHeader.sTimeResponse					= DevIOTime::now();
	pSrvRead->hEquipmentHandle						= handle();
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = boost::numeric_cast<USHORT>(ActionData::commandList[descNo].recordDesc.size());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());

	std::ostringstream oss;
	oss << "#" << std::dec << descNo;
	if (ActionData::commandList[descNo].hasParameter)
	{
		std::string param = parameter;
		if (parameter.empty() && descNo == 36)
			param = "0";
		oss << "/" << param;
	}
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), oss.str().c_str());

	std::vector<std::string> values;
	values.reserve(textValues.size());
	std::copy(textValues.begin(), textValues.end(), std::back_inserter(values));

	DevIOTime now = DevIOTime::now();
	int i = 0;
	for (ActionData::RecordDesc::const_iterator ii = ActionData::commandList[descNo].recordDesc.begin(); ii != ActionData::commandList[descNo].recordDesc.end(); ++ii, ++i)
	{
		const ActionData::RecordFieldDesc& desc = *ii;

		DEVIO_SRV_OBJECT& object = pSrvRead->sObject[i];
		oss.str("");
		oss << "[" << std::dec << desc.index;
		if (desc.bit != -1)
			oss << "/" << std::dec << desc.bit;
		oss << "]";
		strcpy((PSZ)object.aucAddress, oss.str().c_str());
		object.sTime = now;
		object.usTypeIO = DEVIO_INPUT;
		object.usType = desc.type;
		object.hHandle = DEVIO_NO_HANDLE;
		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
		if (desc.bit == -1)
			object.usState = devioValue << values[desc.index];
		else
		{
			DevIO::kit::AutoValue receivedValue( static_cast<e_DEVIO_Objects>(DEVIO_DATA_ULONG));
			USHORT state = receivedValue << values[desc.index];
			if (state == DEVIO_OK)
			{
				ULONG bitField;
				receivedValue >> bitField;

				DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
				object.usState = devioValue << ((bitField & (1 << desc.bit)) == 0 ? false : true);
			}
			else
				object.usState = DEVIO_NO_OK;
		}
	}

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	if (reinterpret_cast<char*>(pSrvRead->aucBlocAddress) == std::string("#88"))
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\nEquipment(%s): Streaming %6.2fdeg/s %6.2fNm %4.1fdeg") % id% pSrvRead->sObject[0].sValue.f % pSrvRead->sObject[2].sValue.f% pSrvRead->sObject[1].sValue.f;
	else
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

void Equipment::sendUnsollicitedData(std::string const& address, USHORT type, _DEVIO_VALUE const& sValue)
{
	ULONG usLen = sizeof(DEVIO_SRV_READ);
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->sHeader.sTimeResponse					= DevIOTime::now();
	pSrvRead->hEquipmentHandle						= handle();
	pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
	pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
	pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
	pSrvRead->usNumberOfData = 1;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());

	strcpy((PSZ)pSrvRead->sObject[0].aucAddress, address.c_str());
	pSrvRead->sObject[0].sTime = DevIOTime::now();
	pSrvRead->sObject[0].usTypeIO = DEVIO_INPUT;
	pSrvRead->sObject[0].usType = type;
	pSrvRead->sObject[0].hHandle = DEVIO_NO_HANDLE;

	pSrvRead->sObject[0].sValue = sValue;
	pSrvRead->sObject[0].usState = DEVIO_OK;

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	std::map<std::string, std::string>::const_iterator ii;
	if ((ii = lightLogMap.find(address)) == lightLogMap.end())
		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
	else
	{
		DevIO::kit::RefValue devioValue((e_DEVIO_Objects)pSrvRead->sObject[0].usType, pSrvRead->sObject[0].sValue);
		std::string printableValue;
		devioValue >> printableValue;
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : %s = <%s>") %id % ii->second % printableValue;
	}
}

void Equipment::publishCurrentRoundTrip()
{
	if (!m_hasDuration)
		return;
/*
	ULONG usLen = sizeof(DEVIO_SRV_READ);
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);

	pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
	pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
	pSrvRead->sHeader.sTimeResponse					= DevIOTime::now();
	pSrvRead->hEquipmentHandle						= handle();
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
	pSrvRead->sObject[0].usState = devioValue << ((ULONG)m_duration.lTimeT * 1000UL + m_duration.sMs);

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				usLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
*/
	DevIO::kit::AutoValue devioValue( static_cast<e_DEVIO_Objects>(DEVIO_DATA_ULONG) );
	devioValue << boost::numeric_cast<ULONG>(m_duration.lTimeT * 1000 + m_duration.sMs);
	sendUnsollicitedData("ROUND_TRIP", DEVIO_DATA_ULONG, devioValue.value());
	m_hasDuration = false;
}

void Equipment::needZero(bool n)
{
	if (m_needZero != n)
	{
		ULONG usLen = sizeof(DEVIO_SRV_READ);
		DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
		memset(pSrvRead.get(), 0, usLen);

		pSrvRead->sHeader.usAcces						= DEVIO_ASYNCHRONE;
		pSrvRead->sHeader.sStatus.usEquipment			= DEVIO_OK;
		pSrvRead->sHeader.sTimeResponse					= DevIOTime::now();
		pSrvRead->hEquipmentHandle						= handle();
		pSrvRead->hBlocHandle							= DEVIO_NO_HANDLE;
		pSrvRead->sHeader.sPassport.ulNumBloc			= DEVIO_UNSIGNIFIANT;
		pSrvRead->usBlocTypeIO							= DEVIO_INPUT_OUTPUT;
		pSrvRead->sHeader.sStatus.usEquipmentInterface	= DEVIO_OK;
		pSrvRead->usNumberOfData = 1;
		strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
		// strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), blocAddress.c_str());

		std::ostringstream oss;
		oss << "#35";

		strcpy((PSZ)pSrvRead->sObject[0].aucAddress, oss.str().c_str());
		pSrvRead->sObject[0].sTime = DevIOTime::now();
		pSrvRead->sObject[0].usTypeIO = DEVIO_INPUT;
		pSrvRead->sObject[0].usType = ActionData::commandList[35].devioType;
		pSrvRead->sObject[0].hHandle = DEVIO_NO_HANDLE;

		DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(pSrvRead->sObject[0].usType), pSrvRead->sObject[0].sValue );
		pSrvRead->sObject[0].usState = devioValue << n;

		DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					pSrvRead.get(),
					usLen,
					DEVIO_PRIORITY_MIDLE_HIGHT);

		DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());

		m_needZero = n;
	}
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

	Interface::global().parameters[ Interface::ParamIeEqButtonEnable ].in(equipParameters.c_str()).getValue(m_buttonEnable);
	Interface::global().parameters[ Interface::ParamIeEqButtonCount ].in(equipParameters.c_str()).getValue(m_buttonCount);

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

#pragma warning(push)
#pragma warning(disable: )
short Equipment::buttonEnable() const
{
	return m_buttonEnable | Interface::global().buttonEnable();
}

short Equipment::buttonCount() const
{
	return m_buttonCount | Interface::global().buttonCount();
}

bool Equipment::RecvWrenchMode(ActionData* action, bool read, DEVIO_SRV_OBJECT& object, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, ActionData::TextValues const& textValues, USHORT& e)
{
	DevIO::kit::RefValue devioValue(static_cast<e_DEVIO_Objects>(object.usType), object.sValue);
	e = devioValue << formattedString;
	object.sTime = DevIOTime::now();
	object.usState = e;

	m_wrenchMode = object.sValue.us;
	return true;
}

bool Equipment::SendStartStreaming(ActionData const* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& param, std::string& command, USHORT& error)
{
	if (read)
		return false;

	command = cd.writeCommand;
	size_t p = command.find("][");
	if (p == std::string::npos)
		return false;

	m_streamTorque = true;

	error = action->parseAddress(read, o, command, cd.writePattern, cd.writeFormat, param);
	if (error == DEVIO_OK)
	{
		m_streamingOn = true;

		if (Interface::global().autoStreaming())
		{
			size_t p1 = command.find('&'),
				p2 = command.find('&', p1 + 1),
				p3 = command.find(']');
			if (p1 != std::string::npos && p2 != std::string::npos)
			{
				char* pt;
				m_streamingPeriod = boost::numeric_cast<USHORT>(strtoul(command.substr(p1 + 1, p2 - p1 - 1).c_str(), &pt, 10));
				m_streamingDuration = boost::numeric_cast<ULONG>(strtoul(command.substr(p2 + 1, p3 - p2 - 1).c_str(), &pt, 10));
			}
		}
	}
	else
		m_streamingDuration = 0;

	return true;
}

bool Equipment::RecvStartStreaming(ActionData* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, ActionData::TextValues const& textValues, USHORT& e)
{
	if (!Interface::global().autoStreaming())
		return false;

	m_streamingCount = 0;
	return false;
}

bool Equipment::RecvCurrentValue(ActionData* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, ActionData::TextValues const& textValues, USHORT& e)
{
	if (!Interface::global().autoStreaming())
		return false;

	if ((m_streamTorque && cd.address == 25) || (!m_streamTorque && cd.address == 13))
	{
		m_streamingCount += 1;

		if (m_streamingCount * m_streamingCount >= m_streamingDuration * 8 / 10)
		{
			boost::format f;
			switch (m_wrenchMode)
			{
			case 0:
				f = boost::format("[qi&%1%&%2%]") % m_streamingPeriod % m_streamingDuration;
				break;
			case 1:
				f = boost::format("[gf&%1%&%2%]") % m_streamingPeriod % m_streamingDuration;
				break;
			default:
				// les deux variables
				f = boost::format("[gf&%1%&%2%][qi&%1%&%2%]") % m_streamingPeriod % m_streamingDuration;
				break;
			}
			m_streamingCount = 0;
			std::string command = f.str();
			DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) : refresh streaming <%s>") % id % command;

			DevIOLnkSend((PSZ)id.channelInterface.c_str(),
				(PSZ)id.channelAddress.c_str(),
				(PSZ)id.equipmentCallAddress.c_str(),
				DEVIO_RID_SEND_WITH_NO_ACK,
				static_cast<ULONG>(command.size()),
				(PBYTE)command.data(),
				id.handle);
		}
	}
	return false;
}

bool Equipment::RecvTorquingValues(ActionData* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, ActionData::TextValues const& textValues, USHORT& e)
{
	if (!Interface::global().autoStreaming())
		return false;
	DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s) : receiving torquing values") % id;
	m_streamingOn = false;
	m_streamingDuration = 0;

	return false;
}

bool Equipment::RecvStopStreaming(ActionData* action, bool read, DEVIO_SRV_OBJECT& o, ActionData::CommandDesc const& cd, std::string const& parameter, std::string const& formattedString, ActionData::TextValues const& textValues, USHORT& e)
{
	m_streamingOn = false;
	m_streamingDuration = 0;
	return false;
}

} }
