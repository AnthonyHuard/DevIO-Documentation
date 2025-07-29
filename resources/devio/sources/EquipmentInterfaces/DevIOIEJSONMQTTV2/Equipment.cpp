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
   #pragma warning( disable : 4786 4275 4503 )
#endif
#include "stdafx.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventIncomingCall.h"

namespace DevIO { namespace JsonMQTTIE {

typedef void (Equipment::*StartNextAction)();

Equipment::AllBlocList Equipment::m_allBlocList;
DevIOMutex Equipment::m_allBlocListMutex;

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
	, m_knownByDevio( false )
	, m_remoteConnect(false)
	, m_startRemoteConnect(false)
	, m_timer( 0 )
	, m_inactivityTimer( 0 )
	, m_inactivityTimeout(Interface::global().inactivityTimeout())
	, m_retryMax(Interface::global().defaultMaxRetry())
	, m_timeOut(Interface::global().defaultTimeout())
	, m_equipmentHandle(DEVIO_NO_HANDLE)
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

	DevIOScopedLock sl(m_allBlocListMutex);
	m_allBlocList.erase(id);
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

	if(m_remoteConnect)
	{
		/*
		{ 
			"equipmentName":"equipment address", 
			"blocName": "", 
			"data":  [{ "dataName":"_CNX_CMD", "dataValue":"0" }]
		}
		*/
		
		json_spirit::mArray dataArray;
		json_spirit::mObject dataObject;
		dataObject[Interface::global().sensorIdKey()] = "_CNX_CMD";
		dataObject[Interface::global().valueKey()] = 0;
		dataArray.push_back(dataObject);

		json_spirit::mObject data;
		data[Interface::global().deviceIdKey()] =  id.equipmentAddress;	
		data["data"] = dataArray;

		std::string dataToChannel;
		std::string topic = Interface::global().writeTopic();
		dataToChannel = std::string(topic.c_str(), topic.length() + 1);
		dataToChannel += std::string("Qos1", 5);
		dataToChannel += json_spirit::write_string<json_spirit::mValue>(data);
		USHORT ackResult = DevIOLnkSend( (PSZ) id.channelInterface.c_str(),
								(PSZ) id.channelAddress.c_str(),
								(PSZ) id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( dataToChannel.size() ),
								(PBYTE) dataToChannel.data(),
								0 );
		if(ackResult != DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send remote disconnection request") % id;
		}
	}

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
		sendNAK();
	else if(m_mesg.size())
		m_mesg.clear();
	setConnected(false);
}

void Equipment::sendNAK()
{
	std::vector<Equipment::s_msgInfo> msgs = m_mesg;
	auto mit = msgs.begin();	
	while (mit != msgs.end())
	{
		std::string AcknowledgeMsg =" Acknowledge (DEVIO unknown Equipment)";
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) : DEVIO unknown Equipment")
			% mit->msgid;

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

void Equipment::processEvent(EventIncomingCall & evnt)
{
	if (evnt.incomingCallStatus() == DEVIO_NO_OK)
		return;

	if ( m_actions.empty() )
	{
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid, "received discovered data(no action)");
	}
	
	processEventForEquipment( evnt, *this, m_actions, &Equipment::startNextAction );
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

size_t Equipment::registerBloc(PDEVIO_SRV_READ readRequest)
{
	BlocDescPtr bloc(new BlocDesc);
	bloc->numberOfData = readRequest->usNumberOfData;
	bloc->additionalLength = 0;
	for (USHORT usCmp = 0; usCmp < readRequest->usNumberOfData; ++usCmp)
	{
		if (readRequest->sObject[usCmp].usType == DEVIO_DATA_STRING || readRequest->sObject[usCmp].usType == DEVIO_DATA_ARRAY)
			bloc->additionalLength += readRequest->sObject[usCmp].sValue.sBuffer.usLengthMax;
	}

	DevIOScopedLock sl(m_blocListMutex);

	size_t blocNo = m_blocList.size();
	m_blocList.push_back(bloc);

	return blocNo;
}

void Equipment::getAllBlocList(AllBlocList& allBlocList)
{
	DevIOScopedLock sl(m_allBlocListMutex);
	std::swap(m_allBlocList, allBlocList);
}

bool Equipment::readBloc(BlocPtr bloc)
{
	BlocDescPtr blocDesc = bloc->blocDesc.lock();
	if (blocDesc.get() == 0)
		return false;

	DEVIO_SRV_READ& request = *bloc->request;
	ULONG ulLength0 = sizeof(DEVIO_SRV_READ) + (blocDesc->numberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);
	ULONG ulLength = sizeof(DEVIO_SRV_READ) + (request.usNumberOfData - 1) * sizeof(DEVIO_SRV_OBJECT);
	memmove((PCHAR)(&request) + ulLength, (PCHAR)(&request) + ulLength0, bloc->currentAdditionalLength);
	ulLength += bloc->currentAdditionalLength;

	DevIOReqSendL((char*)Interface::global().serverName().c_str(),
		DEVIO_RID_UNSOLLICITED_READ,
		&request,
		ulLength,
		DEVIO_PRIORITY_MIDLE_HIGHT);

	DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, &request);

	request.usNumberOfData = 0;
	bloc->currentAdditionalLength = 0;
	bloc->presence.clear();

	return true;
}

void Equipment::unsollicitedRead(registrationInfo& item)
{
	try
	{
		int usCmp = 0;
		BlocPtr bloc;
		{
			DevIOScopedLock sl(m_allBlocListMutex);
			bloc = m_allBlocList[id][item.blocNo];
		}

		BlocDescPtr blocDesc;
		if (bloc.get() == 0)
		{
			DevIOScopedLock sl(m_blocListMutex);
			blocDesc = m_blocList[item.blocNo];
		}

		if (bloc.get() == 0 && blocDesc.get() != 0)
		{
			bloc.reset(new Bloc);
			bloc->request.reset(reinterpret_cast<PDEVIO_SRV_READ>(new char[sizeof(DEVIO_SRV_READ) + (blocDesc->numberOfData - 1) * sizeof(DEVIO_SRV_OBJECT) + blocDesc->additionalLength]));
			memset(bloc->request.get(), 0, sizeof(DEVIO_SRV_READ)); // header only
			bloc->currentAdditionalLength = 0;
			bloc->blocDesc = blocDesc;

			ReadRequestPtr pSrvRead = bloc->request;
			pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
			pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
			pSrvRead->hEquipmentHandle = item.hEquipmentHandle;
			pSrvRead->hBlocHandle = item.hBlocHandle;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			pSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;

			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), id.equipmentCallAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), item.blocAddress.c_str());

			DevIOScopedLock sl(m_allBlocListMutex);
			m_allBlocList[id][item.blocNo] = bloc;

		}

		if (bloc.get() == 0)
		{
			ULONG usLen = 0;
			ULONG usPvDataPos = 0;
		
			if (item.type == DEVIO_DATA_ARRAY || item.type == DEVIO_DATA_STRING)
			{
				if (item.sValue.sBuffer.usLength != 0 && item.sValue.sBuffer.usLength <= item.sValue.sBuffer.usLengthMax)
				{
					usLen = sizeof(DEVIO_SRV_READ) + item.sValue.sBuffer.usLengthMax;
					usPvDataPos = sizeof(DEVIO_SRV_READ);
				}
				else
				{
					DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n UnsollicitedRead: Size Error !!");
					return;
				}

			}
			else
				usLen = sizeof(DEVIO_SRV_READ);
			
			DevIOSharedPtr<DEVIO_SRV_READ, DevIOSharedPtrFree> pSrvRead;
			pSrvRead.reset((PDEVIO_SRV_READ)DevIOMemAlloc(usLen));
			memset(pSrvRead.get(), 0, usLen);

			pSrvRead->sHeader.usAcces = DEVIO_ASYNCHRONE;
			pSrvRead->sHeader.sStatus.usEquipment = DEVIO_OK;
			pSrvRead->hEquipmentHandle = item.hEquipmentHandle;
			pSrvRead->hBlocHandle = item.hBlocHandle;
			pSrvRead->sHeader.sPassport.ulNumBloc = DEVIO_UNSIGNIFIANT;
			pSrvRead->usBlocTypeIO = DEVIO_INPUT_OUTPUT;
			pSrvRead->sHeader.sStatus.usEquipmentInterface = DEVIO_OK;
	
			pSrvRead->usNumberOfData = 1;

			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentAddress), id.equipmentAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucEquipmentCallAddress), id.equipmentCallAddress.c_str());
			strcpy(reinterpret_cast<char*>(pSrvRead->aucBlocAddress), item.blocAddress.c_str());

			DEVIO_SRV_OBJECT& object = pSrvRead->sObject[usCmp];
			usPvDataPos = 0;
			if (setObjectValue(object, item, (PCHAR)(pSrvRead.get() + 1), usPvDataPos))
			{
				DevIOReqSendL((char*)Interface::global().serverName().c_str(),
					DEVIO_RID_UNSOLLICITED_READ,
					pSrvRead.get(),
					usLen,
					DEVIO_PRIORITY_MIDLE_HIGHT);

				DevIOScreenReq(DEVIO_UNSOLLICITED, DEVIO_RID_UNSOLLICITED_READ, pSrvRead.get());
			}

			return;
		}

		DEVIO_SRV_READ& request = *bloc->request;
		DataPresence::iterator already = bloc->presence.find(item.index);
		if (already != bloc->presence.end())
		{
			while (!readBloc(bloc))
			{
				DevIOScopedLock sl(m_blocListMutex);
				blocDesc = m_blocList[item.blocNo];
				if (blocDesc.get() == 0)
					break;

				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\n Equipment(%s): read data from message id %s completed") 
					% id
					% item.msgid;

				sendACK(item.topicName, item.qos, item.msgid, "Acknowledge " + item.ack);
			}
		}

		usCmp = request.usNumberOfData;
		DEVIO_SRV_OBJECT& object = request.sObject[usCmp];

		bool first = true;
		while (blocDesc.get() == 0)
		{
			blocDesc = bloc->blocDesc.lock();
			if (blocDesc.get() == 0 && first)
			{
				DevIOScopedLock sl(m_blocListMutex);
				bloc->blocDesc = m_blocList[item.blocNo];
				first = false;
			}
			else if (!first)
				break;
		}

		if (blocDesc.get() != 0 && setObjectValue(object, item, (PCHAR)&request.sObject[blocDesc->numberOfData], bloc->currentAdditionalLength))
		{
			bloc->presence.insert(item.index);
			request.usNumberOfData += 1;
		}
	}
	catch (...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n UnsollicitedRead: Erreur !!");
	}
}

bool Equipment::setObjectValue(DEVIO_SRV_OBJECT& object, registrationInfo& item, PCHAR requestTail, ULONG& currentAdditionalLength)
{
	USHORT devioTypeIO = DEVIO_INPUT_OUTPUT;
	
	memset(&object, 0, sizeof(DEVIO_SRV_OBJECT));
	strcpy(reinterpret_cast<char*>(object.aucAddress), item.dataAddress.c_str());
	object.usType = item.type;
	object.usTypeIO = devioTypeIO;
	object.sTime = item.sTime;
	object.usState = item.usState;
	object.hHandle = item.hHandle;

	if (object.usType == DEVIO_DATA_ARRAY)
	{
		USHORT typeObject = item.sValue.sBuffer.usObjectType;

		switch (typeObject)
		{
			case DEVIO_DATA_BYTE:
			case DEVIO_DATA_UCHAR:
			case DEVIO_DATA_CHAR:
			case DEVIO_DATA_USHORT:
			case DEVIO_DATA_SHORT:
			case DEVIO_DATA_UINT:
			case DEVIO_DATA_BOOL:
			case DEVIO_DATA_INT:
			case DEVIO_DATA_ULONG:
			case DEVIO_DATA_LONG:
			case DEVIO_DATA_FLOAT:
			case DEVIO_DATA_DOUBLE:
				setPvData(object, requestTail + currentAdditionalLength, item);
				currentAdditionalLength += object.sValue.sBuffer.usLengthMax;
				break;

			default:
				break;
		}
	}
	else if (object.usType == DEVIO_DATA_STRING)
	{
		USHORT typeObject = item.sValue.sBuffer.usObjectType;
		switch (typeObject)
		{
			case DEVIO_DATA_USHORT:
				setPvData(object, requestTail + currentAdditionalLength, item);
				currentAdditionalLength += object.sValue.sBuffer.usLengthMax;
				break;

			default:
				break;
		}
	}
	else
	{
		object.sValue = item.sValue;
	}
	
	return true;
}

void Equipment::setPvData(DEVIO_SRV_OBJECT& object, PCHAR data, registrationInfo& item)
{
	object.sValue.sBuffer.usObjectType = item.sValue.sBuffer.usObjectType;
	object.sValue.sBuffer.usLengthMax = item.sValue.sBuffer.usLengthMax;
	object.sValue.sBuffer.usLength = item.sValue.sBuffer.usLength;
	object.sValue.sBuffer.pvData = data;
	memcpy(object.sValue.sBuffer.pvData, item.sValue.sBuffer.pvData, object.sValue.sBuffer.usLength);
}

bool Equipment::setEquipmentParameters(DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
{
	std::string equipParameters = (PCSTR)connectRequest->sEquipment[0].aucParameters;
	m_remoteConnect = Interface::global().parameters[Interface::ParamEqRemoteCnx].in((PCSTR)equipParameters.c_str()).isSet();
	return true;
}

void Equipment::setEquipmentRetryMaxAndTimeout(USHORT retry, ULONG timeout)
{
	if(retry != 0)
		m_retryMax = retry;

	if(timeout != 0)
		m_timeOut = timeout;
}
}}
