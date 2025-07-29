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

#include "stdafx.h"
#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace JsonMQTTIE {

// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionConnect::traceName() const
{
	return "connecting equipment";
}

void ActionConnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionConnect::processEvent(const EventTimerEquipment & evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : action time out") % m_equipment.id;
	m_equipment.stopTimer();
	if (m_connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED && m_equipment.remoteConnect())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : remote connection failed") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}

	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : data synchronisation failed") % m_equipment.id;
	if (m_equipment.connected())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}
	else
	{
		m_equipment.setConnected(true);
	}

	m_equipment.setKnownByDevio(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionConnect::start()
{
	m_equipment.setEquipmentHandle( m_connectRequest->sEquipment[0].hHandle);
	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);
	if(m_connectRequest->sIoCtrl.usFunction != DEVIO_CNX_UNSOLLICITED && m_equipment.remoteConnect())
	{
		/*
		{ 
			"equipmentName":"equipment address", 
			"blocName": "", 
			"data":  [{ "dataName":"_CNX_CMD", "dataValue":"1" }]
		}
		*/
		json_spirit::mArray dataArray;
		json_spirit::mObject dataObject;
		dataObject[Interface::global().sensorIdKey()] = "_CNX_CMD";
		dataObject[Interface::global().valueKey()] = 1;
		dataArray.push_back(dataObject);

		json_spirit::mObject data;
		data[Interface::global().deviceIdKey()] =  m_equipment.id.equipmentAddress;	
		data["data"] = dataArray;

		std::string dataToChannel;
		std::string topic = Interface::global().writeTopic();
		dataToChannel = std::string(topic.c_str(), topic.length() + 1);
		dataToChannel += std::string("Qos1", 5);
		dataToChannel += json_spirit::write_string<json_spirit::mValue>(data);
		USHORT ackResult = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
								(PSZ) m_equipment.id.channelAddress.c_str(),
								(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( dataToChannel.size() ),
								(PBYTE) dataToChannel.data(),
								0 );

		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : start remote Connect <%s>")
			% m_equipment.id
			% topic;

		if(ackResult != DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send remote connection request") % m_equipment.id;
			return Failed;
		}

		m_equipment.setStartRemoteConnect(true);
		m_equipment.startTimer();
		return StillActive;
	}

	return readData();
}

Action::Result ActionConnect::processEvent(const EventIncomingCall & evnt)
{
	if (evnt.m_msgInfo.topicName != Interface::global().replyTopic())
	{
		std::list<Equipment::s_dataArray > dataArrayList = evnt.m_msgInfo.dataArrayList;
		if (!connectResponse(dataArrayList))
		{
			sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
			return Failed;
		}
			
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return readData();
	}
	
	json_spirit::mValue message;
	try 
	{
		json_spirit::read_string_or_throw(evnt.m_msgInfo.frame, message);
	}
	catch (const json_spirit::Error_position e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): json format error line[%d] column[%d], reason[%s]")
			% m_equipment.id
			% e.line_
			% e.column_
			% e.reason_.c_str();

		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	if (message.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not a JSON object")% m_equipment.id;
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	json_spirit::mObject discoveredObj = message.get_obj();
	json_spirit::mObject::const_iterator it = discoveredObj.find("data");
	if (it == discoveredObj.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): data not found") % m_equipment.id;
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	if (it->second.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) data not a JSON OBJ_TYPE") % m_equipment.id;
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	json_spirit::mObject data = it->second.get_obj();
	m_equipment.setSynchronizationData(data);

	if (m_equipment.connected())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}
	else
	{
		m_equipment.setConnected(true);
	}

	m_equipment.setKnownByDevio(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
	return Completed;
}

bool ActionConnect::connectResponse(std::list <Equipment::s_dataArray>& dataArrayList)
{
	for (auto i = dataArrayList.begin(); i != dataArrayList.end(); i++)
	{
		if (!i->blocAddress.empty())
			continue;

		json_spirit::mArray dataArray = i->dataArray;
		json_spirit::mArray::iterator it = dataArray.begin();
		for (; it != dataArray.end(); ++it)
		{
			json_spirit::mObject obj = it->get_obj();
			if (obj.empty())
				return false;

			std::string dataAddress = "";
			json_spirit::mObject::iterator it = obj.find(Interface::global().sensorIdKey());
			if (it != obj.end() && it->second.type() == json_spirit::str_type && !it->second.is_null())
				dataAddress = it->second.get_str();

			if (dataAddress != "_CNX")
				continue;

			int dataValue = 0;
			it = obj.find(Interface::global().valueKey());
			if (it != obj.end() && it->second.type() == json_spirit::int_type && !it->second.is_null())
				dataValue = it->second.get_int();

			if (dataValue != 0)
				return true;
		}
	}
	return false;
}

Action::Result ActionConnect::readData()
{
	if(Interface::global().noSynchronization())
	{
		if (m_equipment.connected())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
		}
		else
		{
			m_equipment.setConnected(true);
		}

		m_equipment.setKnownByDevio(true);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	json_spirit::mObject data;
	data[Interface::global().deviceIdKey()] = m_equipment.id.equipmentAddress;
	data["responseTopic"] = Interface::global().replyTopic();

	std::string dataToChannel;
	std::string topic = Interface::global().requestTopic();
	dataToChannel = std::string(topic.c_str(), topic.length() + 1);
	dataToChannel += std::string("Qos1", 5);
	dataToChannel += json_spirit::write_string<json_spirit::mValue>(data);
	USHORT ackResult = DevIOLnkSend((PSZ)m_equipment.id.channelInterface.c_str(),
		(PSZ)m_equipment.id.channelAddress.c_str(),
		(PSZ)m_equipment.id.equipmentCallAddress.c_str(),
		DEVIO_RID_SEND_WITH_NO_ACK,
		static_cast<ULONG>(dataToChannel.size()),
		(PBYTE)dataToChannel.data(),
		0);

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : start reading sync data <%s>")
		% m_equipment.id
		% topic;

	if (ackResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send discovered request") % m_equipment.id;
		return Failed;
	}

	m_equipment.startTimer();
	return StillActive;
}

void ActionConnect::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid)
{
	// Envoyer l'acquittement.
	std::string AcknowledgeMsg = "Acknowledge send remote connection: " + m_equipment.id.equipmentAddress;
	std::string ack = std::string(topicName.c_str(), topicName.size() + 1) + std::string(qos.c_str(), qos.size() + 1)  
							+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + msgid;

	USHORT ackResult = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
							(PSZ) m_equipment.id.channelAddress.c_str(),
							(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
							DEVIO_RID_SEND_WITH_NO_ACK,
							static_cast<ULONG>( ack.size() ),
							(PBYTE) ack.data(),
							0 );
	if(ackResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send ack(msgId %s)") 
				% m_equipment.id
				% msgid;
	}

	m_equipment.stopTimer();
}
}}