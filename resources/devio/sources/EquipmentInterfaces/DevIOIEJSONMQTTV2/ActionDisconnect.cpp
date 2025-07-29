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
#include "ActionDisconnect.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace JsonMQTTIE {

ActionDisconnect::ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action( equipment )
	, m_connectRequest( connectRequest )
{
}

std::string ActionDisconnect::traceName() const
{
	return "disconnecting equipment";
}

void ActionDisconnect::clean()
{
	Action::clean();

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

Action::Result ActionDisconnect::processEvent(const EventTimerEquipment & evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : action time out") % m_equipment.id;
	return Failed;
}

Action::Result ActionDisconnect::start()
{
	if(m_connectRequest->sIoCtrl.usFunction != DEVIO_DCNX_UNSOLLICITED && m_equipment.remoteConnect())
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
		if(ackResult != DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send remote disconnection request") % m_equipment.id;
			return Failed;
		}

		m_equipment.setStartRemoteConnect(true);
		m_equipment.startTimer();
		return StillActive;
	}
	else
	{
		subActionDisconnect();
		return Completed;
	}

	return Failed;
}

Action::Result ActionDisconnect::processEvent(const EventIncomingCall & evnt)
{
	json_spirit::mValue jsonMessage;
	try 
	{
		json_spirit::read_string_or_throw(evnt.m_msgInfo.frame, jsonMessage);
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

	if (jsonMessage.type() != json_spirit::obj_type)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): not a JSON object")% m_equipment.id;
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}

	std::list<Equipment::s_dataArray > dataArrayList = evnt.m_msgInfo.dataArrayList;
	if(!disconnectResponse(dataArrayList))
	{
		sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
		return Failed;
	}
		
	subActionDisconnect();
	sendACK(evnt.m_msgInfo.topicName, evnt.m_msgInfo.qos, evnt.m_msgInfo.msgid);
	return Completed;
}

bool ActionDisconnect::disconnectResponse(std::list <Equipment::s_dataArray>& dataArrayList)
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

			if (dataValue == 0)
				return true;
		}
	}

	return false;
}

void ActionDisconnect::subActionDisconnect()
{
	if ( !m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already disconnected") % m_equipment.id;
	}
	else
	{
		m_equipment.setConnected(false);
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
}

void ActionDisconnect::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid)
{
	// Envoyer l'acquittement.
	std::string AcknowledgeMsg = "Acknowledge send remote disconnection: " + m_equipment.id.equipmentAddress;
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
} }