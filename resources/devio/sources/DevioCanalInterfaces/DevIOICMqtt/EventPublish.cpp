//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------
#ifdef _MSC_VER
#pragma warning( disable : 4275 4786 4503 )
#endif

#include "EventPublish.h"
#include "EventDisconnection.h"
#include "Interface.h"
#include "ActionPublish.h"

namespace DevIO { namespace ICMqtt {
//-----------------------------------------------------------------------------
// class EventPublish
//-----------------------------------------------------------------------------
EventPublish::EventPublish(DevIOAutoRequest<DEVIO_SRV_SEND> publishRequest)
	: m_publishRequest(publishRequest)
{
}

void EventPublish::clean()
{
}

void EventPublish::process()
{
	std::string topicName = "";
	std::string topicMode = "";
	std::string qos = "";
	std::string msgId = "";
	std::string ackMsg = "";
	bool sendAck = false;

	std::string buffer = std::string(reinterpret_cast<char *>(m_publishRequest->abyFrame), m_publishRequest->ulNumberOfByte);

	if (buffer.empty())
		return;

	if (buffer == "RCNX")
	{
		Interface::global().eventManager.pushEvent(new EventDisconnection());
		return;
	}

	// decode message
	decodeMsg(buffer, topicName, qos, msgId, ackMsg, sendAck);

	if (sendAck)
		topicMode = "Subscribe";
	else
		topicMode = "Publish";

	TopicId topicId(m_publishRequest->aucEquipmentCallAddress, topicName, topicMode, qos);

	TopicAutoErasePtr topic = Interface::global().mqttTopics.findOrCreate(topicId);
	if (!topic)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("\n topic(%s) Error") % topicName);
		return;
	}

	if (sendAck && Interface::global().ack())
		topic->sendAck(msgId, qos, ackMsg);
	else if(!sendAck)
		topic->startAction(new ActionPublish(*topic, topicName, buffer));
}
void EventPublish::decodeMsg(std::string& buffer, std::string& topicName, std::string& qos,std::string& msgId, std::string& ackMsg, bool& sendAck)
{
	std::size_t found = buffer.find('\0');
	if (found != std::string::npos)
	{
		if (found > 0 && (found + 1 < buffer.length()))
		{
			topicName = buffer.substr(0, found);
			buffer.erase(0, found + 1);
			std::size_t foundQos = buffer.find('\0');
			if ((foundQos != std::string::npos) && (foundQos > 0) && (foundQos + 1 < buffer.length()))
			{
				qos = buffer.substr(0, foundQos);
				buffer.erase(0, foundQos + 1);
				std::size_t foundAck = buffer.find("ack");
				if (foundAck == 0)
				{
					sendAck = true;
					buffer.erase(0, foundAck + 3);
					std::size_t foundackMsg = buffer.find('\0');
					if (foundackMsg != std::string::npos)
					{
						ackMsg = buffer.substr(0, foundackMsg);
						buffer.erase(0, foundackMsg + 1);
					}
					
					msgId = buffer;
				}
			}
			else
				return;
		}
		else
		{
			DevIOAnalyserError(DevIO::kit::FormatedString("\n buffer(%s) : Topic or message not found") % buffer);
			return;
		}
	}
	else
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("\n buffer(%s) Error") % buffer);
		return;
	}
}
}}
