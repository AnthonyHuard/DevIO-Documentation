//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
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
#include "EventIncomingCall.h"
#include "ActionReadWriteData.h"

namespace DevIO { namespace JsonMQTTIE {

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
	, m_KnownByDevio( false )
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
	if (delay == 0)
		delay = m_timeOut;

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
		mqttAck("DEVIO unknown Equipment");
	else if(m_mesg.size())
		m_mesg.clear();

	setConnected(false);
}
void Equipment::mqttAck(const std::string& msgAck)
{
	std::vector<Equipment::s_msgInfo> msgs = m_mesg;
	auto mit = msgs.begin();	
	while (mit != msgs.end())
	{
		std::string AcknowledgeMsg =" Acknowledge (" + msgAck + ")";
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) : %s")
			% mit->msgid
			% msgAck;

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

		mit = msgs.erase(mit);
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

void Equipment::processEvent(const EventTimerEquipment & event)
{
	if ( !m_timer || !event.isGeneratedBy( *m_timer ) ) return;

	processEventForEquipment( event, *this, m_actions, &Equipment::startNextAction );
}

void Equipment::processEvent(const EventIncomingCall & evnt)
{
	if (evnt.incomingCallStatus() == DEVIO_DISCONNECTION)
	{
		unsollicitedDisconnect();
		return;
	}

	if ( m_actions.empty() )
	{
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid, "received discovered data(no action)");
	}
	
	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
}
void Equipment::unsolReadData(PDEVIO_SRV_WRITE request)
{
	std::vector<Equipment::s_msgInfo> *msgs = getMsgInfo();
	auto it = msgs->begin();	
	while (it != msgs->end())
	{
		std::string acknowledgeMsg = "";
		USHORT objectNumber = 0;
		unsolData(request, it->dataArray, acknowledgeMsg, objectNumber);
		acknowledgeMsg = "Acknowledge " + std::string((PSZ) request->sHeader.sPassport.sId.aucName);
		sendACK(it->topicName, it->qos, it->msgid, acknowledgeMsg);

		if(objectNumber != 0)
			it = msgs->erase(it);
	}
}

void Equipment::unsolData(PDEVIO_SRV_WRITE request, json_spirit::mArray& dataArray, std::string& acknowledgeMsg,USHORT& objectNumber)
{
	ULONG ulStrLen0 = 0, ulStrLen = 0;
	for (USHORT i = 0; i < request->usNumberOfData; ++i)
	{
		if (request->sObject[i].usType == DEVIO_DATA_ARRAY || request->sObject[i].usType == DEVIO_DATA_STRING)
			ulStrLen0 += request->sObject[i].sValue.sBuffer.usLengthMax;
	}

	ULONG usLen = sizeof(DEVIO_SRV_READ) + (request->usNumberOfData - 1)* sizeof( DEVIO_SRV_OBJECT ) + ulStrLen0;
	DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead( (PDEVIO_SRV_READ)DevIOMemAlloc(usLen) );
	memset(pSrvRead.get(), 0, usLen);
	
	pSrvRead->sHeader.usAcces						= request->sHeader.usAcces;
	pSrvRead->sHeader.sStatus.usEquipment			= request->sHeader.sStatus.usEquipment;
	pSrvRead->hEquipmentHandle						= request->hEquipmentHandle;
	pSrvRead->hBlocHandle							= request->hBlocHandle;
	pSrvRead->sHeader.sPassport.ulNumBloc			= request->sHeader.sPassport.ulNumBloc;
	pSrvRead->usBlocTypeIO							= request->usBlocTypeIO;
	pSrvRead->sHeader.sStatus.usEquipmentInterface	= request->sHeader.sStatus.usEquipmentInterface;
	strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
	strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), (PSZ)request->aucBlocAddress);
	
	DevIOTime now = DevIOTime::now();
	PCHAR pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + (request->usNumberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);	
	PCHAR pvData0 = pvData;

	json_spirit::mArray::iterator it = dataArray.begin();
	for (; it!= dataArray.end(); ++it)
	{
		json_spirit::mObject obj = it->get_obj();
		if(obj.empty())
		{
			acknowledgeMsg = "object data empty";
			return;
		}

		// get data address
		std::string dataAddress = "";
		json_spirit::mObject::iterator it = obj.find("dataName");
		if (it  != obj.end() && (it->second.type() == json_spirit::str_type) )
			dataAddress = it->second.get_str();
		else
			continue;

		if(dataAddress.empty())
			continue;

		bool remote = ActionReadWriteData::systemNames.find(dataAddress) != ActionReadWriteData::systemNames.end();
		for (USHORT i = 0; i < request->usNumberOfData; ++i)
		{		
			std::string address = std::string((PSZ)request->sObject[i].aucAddress);
			if (remote && (("REMOTE" + dataAddress) != address))
				continue;
			if (!remote && (dataAddress != address))
				continue;

			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[objectNumber];
			strcpy((PSZ)object.aucAddress, dataAddress.c_str());
			object.sTime = now;
			object.hHandle = request->sObject[i].hHandle;
			object.usTypeIO = request->sObject[i].usTypeIO;
			object.usType = request->sObject[i].usType;

			if (object.usType == DEVIO_DATA_ARRAY)
			{
				object.sValue.sBuffer.usObjectType = request->sObject[i].sValue.sBuffer.usObjectType;
				object.sValue.sBuffer.usLength = request->sObject[i].sValue.sBuffer.usLength;
				object.sValue.sBuffer.usLengthMax = request->sObject[i].sValue.sBuffer.usLengthMax;
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;
				ulStrLen += object.sValue.sBuffer.usLengthMax;
			}
			else if(object.usType == DEVIO_DATA_STRING)
			{
				object.sValue.sBuffer.usObjectType = request->sObject[i].sValue.sBuffer.usObjectType;
				object.sValue.sBuffer.usLength = request->sObject[i].sValue.sBuffer.usLength;
				object.sValue.sBuffer.usLengthMax = request->sObject[i].sValue.sBuffer.usLengthMax;
				object.sValue.sBuffer.pvData = pvData;
				pvData += object.sValue.sBuffer.usLengthMax;
				ulStrLen += object.sValue.sBuffer.usLengthMax;
			}

			json_spirit::mObject::iterator it = obj.find("timestamp");
			if (it != obj.end())
			{
				if (it->second.type() == json_spirit::str_type)
				{
					std::string timestamp = it->second.get_str();
					if(!ActionReadWriteData::global().objectsTime(timestamp, object))
					{
						acknowledgeMsg = "timestamp error";
						return;
					}
				}
				else if (it->second.type() == json_spirit::int_type)
				{
					unsigned __int64 ts = it->second.get_uint64();
					object.sTime.ulTimeT = ULONG(ts / 1000UL);
					object.sTime.usMs = USHORT(ts % 1000UL);
				}
			}
			else
				object.sTime = now;


			it = obj.find("dataValue");
			if (it  == obj.end())
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): value not found in json file") % id;
				acknowledgeMsg = "value not found in json file";
				return;
			}

			DevIO::kit::RefValue devioValue( static_cast<e_DEVIO_Objects>(object.usType), object.sValue );
			switch (it->second.type())
			{
				case json_spirit::bool_type:
					object.usState = devioValue << it->second.get_bool();
					break;
				case json_spirit::int_type:
					object.usState = devioValue << it->second.get_int();
					break;
				case json_spirit::real_type:
					object.usState = devioValue << it->second.get_real();
					break;
				case json_spirit::str_type:
					object.usState = devioValue << it->second.get_str();
					break;
				default:
					return;
			}

			objectNumber++;
			break;
		}
	}	

	if(objectNumber == 0)
		return;

	pSrvRead->usNumberOfData = objectNumber;
	if (ulStrLen != 0 && objectNumber != request->usNumberOfData)
	{
		pvData = (PCHAR)pSrvRead.get() + sizeof(DEVIO_SRV_READ) + (objectNumber - 1) * sizeof(DEVIO_SRV_OBJECT);
		memmove(pvData, pvData0, ulStrLen);
	}

	DevIOReqSendL( (PSZ) Interface::global().serverName().c_str(),
				DEVIO_RID_UNSOLLICITED_READ,
				pSrvRead.get(),
				sizeof(DEVIO_SRV_READ) + (objectNumber - 1)* sizeof( DEVIO_SRV_OBJECT ) + ulStrLen,
				DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
}

void Equipment::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& msg)
{
	// Envoyer l'acquittement.
	std::string AcknowledgeMsg = "Acknowledge " + msg;
	std::string ack = std::string(topicName.c_str(), topicName.size() + 1) + std::string(qos.c_str(), qos.size() + 1)  
							+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + msgid;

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
				% msgid;
	}
}
void Equipment::pushBackMsgInfo(s_msgInfo& msgInfo)
{
	m_mesg.push_back(msgInfo);
}

void Equipment::pushBackHistoricalMsgInfo(s_msgInfo& msgInfo)
{
	m_hmesg.push_back(msgInfo);
}
} }
