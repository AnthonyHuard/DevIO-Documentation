//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#include "Interface.h"
#include "Topic.h"
#include "EventCbMessageArrived.h"
#include "EventCbDeliveryComplete.h"
#include "EventCbTopicListener.h"
#include "MqttCallback.h"
#include "stdafx.h"

namespace DevIO { namespace ICMqtt {

typedef void (Topic::*StartNextAction)();

template<class Event>
void processEventForMqtt(const Event & event, Topic & topic, Topic::ActionQueue & m_actions, StartNextAction startNextAction)
{
	if ( m_actions.empty() )
	{
		// Reception d'un évenement inattendu
		DevIOAnalyserLinesError( DevIO::kit::FormatedString("Unexpected event for topic(%s)") % topic.id);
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
	catch (const ServNT::Error & e )
	{
		DevIOAnalyserLinesError( DevIO::kit::FormatedString("Error while processing event for topic(%s)\n %s")
			% topic.id
			% e );

		// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
		m_actions.front()->cleanRecursively();
	}

	// L'action est terminée. Dépiler l'action.
	m_actions.pop();

	// Commencer l'action suivante
	(topic.*startNextAction)();
}


Topic::Topic(const TopicId & aId)
	: id( aId )
{
}

Topic::~Topic()
{
	while (!m_actions.empty())
	{
		m_actions.front()->cleanRecursively();
		m_actions.pop();
	}

	m_equipmentInterfaceName.clear();
}

Action::Result Topic::sendData(const std::string& topic,const std::string& msgData)
{
	unsigned short usQos;
	try
	{
		mqtt::message_ptr pubmsg = mqtt::make_message(topic, msgData.data(), msgData.size());
		if (!id.qos.empty())
		{
			if (!getQos(id.qos, usQos))
				return Action::Failed;
		}
		else
			usQos = Interface::global().qualityOfService();
				
		pubmsg->set_qos(usQos);
		m_cbPubListener.reset(new delivery_listener(*this));
		Interface::global().mqttClient()->publish(pubmsg,nullptr,*m_cbPubListener.get());
	}
	catch (const mqtt::exception& exc)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("%s") % exc.what());
		return Action::Failed;
	}

	if (usQos == Interface::Qos::Qos0)
		return Action::Completed;
	
	return Action::StillActive;
}
void Topic::getData(const std::string& topic, const std::string& msgData,const std::string& qos, int msgid)
{
	std::stringstream smsgid;
	smsgid << msgid;


	traceData(DEVIO_ANALYSER_RECEIVE, topic.c_str(), id.callAddress.c_str(), msgData.c_str(), static_cast<USHORT>(msgData.size()), smsgid.str());
	
	std::string data =  std::string(topic.c_str(), topic.size() + 1) + std::string(qos.c_str(), qos.size() + 1)
						+ std::string(smsgid.str().c_str(), smsgid.str().size() + 1) + msgData ;
	_DEVIO_STATUS devioStatus;
	memset(&devioStatus, 0, sizeof(devioStatus));
	devioStatus.usChannel = DEVIO_INCOMING_CALL;

	USHORT lnkEventResult = DevIOLnkEvent(
		(PSTR)m_equipmentInterfaceName.c_str(),
		const_cast<char *>((PSTR)Interface::global().channel().aucAddress),
		(PSTR)id.callAddress.c_str(),
		(ULONG)data.size(),
		reinterpret_cast<unsigned char *>(const_cast<char *>(data.data())),
		0,
		devioStatus
	);

	if (lnkEventResult != DEVIO_OK)
		DevIOAnalyserError(DevIO::kit::FormatedString("Failed to send data to <%s><%s>") % m_equipmentInterfaceName %id.callAddress);
}
void Topic::sendAck(const std::string &msgid,const std::string &qos,const std::string& ackMsg)
{
	unsigned short usqos;
	if (!getQos(qos, usqos))
		return;

	try
	{
		std::string msg = ((!ackMsg.empty()) ? ackMsg :"Acknowledgement Message");
		Interface::global().mqttClient()->publish_acknowledge(std::atoi(msgid.c_str()), usqos);

		traceData(DEVIO_ANALYSER_SEND, id.topicName.c_str(), id.callAddress.c_str(), msg.c_str(), static_cast<USHORT>(msg.size()), msgid);
	}
	catch (const mqtt::exception& exc)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("%s") % exc.what());
	}
}
Action::Result Topic::subscribe(std::string destination)
{
	unsigned short usQos;
	try
	{
		m_equipmentInterfaceName = destination;
		if (!id.qos.empty())
		{
			if (!getQos(id.qos, usQos))
				return Action::Failed;
		}
		else
			usQos= Interface::global().qualityOfService();
			
		m_cbSubListener.reset(new subscribe_listener(*this));
		Interface::global().mqttClient()->subscribe(id.topicName, usQos, nullptr, *m_cbSubListener.get());
	}
	catch (const mqtt::exception& exc)
	{
		DevIOAnalyserError(DevIO::kit::FormatedString("%s") % exc.what());
		return Action::Failed;
	}

	return Action::StillActive;
}
void Topic::traceData(int line, const char * topic, const char *callAddress, const char *data, USHORT nb,const std::string& msgid)
{
	std::string header = DevIO::kit::FormatedString("%s%s%s")
		% (std::string("<") + callAddress + ">/")
		% (std::string("<") + topic + ">/")
		% ((!msgid.empty()) ? (std::string("<") + msgid + ">/") : std::string());
	DevIOAnalyserLinesID(
		line,
		(PSZ)header.c_str(),
		(PSTR)data,
		nb,
		false, false, false, false, false, false);
}
bool Topic::getQos(const std::string& qos, unsigned short& usQos)
{
	if (qos == "Qos0")
		usQos = Interface::Qos::Qos0;
	else if(qos == "Qos1")
		usQos = Interface::Qos::Qos1;
	else if (qos == "Qos2")
		usQos = Interface::Qos::Qos2;
	else
	{
		DevIOAnalyserError(DevIO::kit::FormatedString(" topic (%s): Quality of service(%s) not valid") %id % qos);
		return false;
	}

	return true;
}
void Topic::startAction(Action * pAction)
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
void Topic::startNextAction()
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
		catch ( ...)
		{
			/*DevIOAnalyserLinesError( DevIO::kit::FormatedString( "\n Error while processing event for Mqtt Client(%s)\n %s")
				% id
				% e );*/

			// L'action ne s'est pas executée correctement. On la nettoie avant de la dépiler.
			m_actions.front()->cleanRecursively();
		}

		// L'action est terminée. Dépiler l'action, avant de commencer l'action suivante.
		m_actions.pop();
	}
}
bool Topic::isUnneeded() const
{
	return  !Interface::global().connected() && m_actions.empty() && (id.topicMode != "Subscribe");
}
void Topic::processEvent(const EventCbMessageArrived & event)
{
	processEventForMqtt(event, *this, m_actions, &Topic::startNextAction);
}
void Topic::processEvent(const EventCbDeliveryComplete & event)
{
	processEventForMqtt(event, *this, m_actions, &Topic::startNextAction);
}
void Topic::processEvent(const EventCbTopicListener & event)
{
	processEventForMqtt(event, *this, m_actions, &Topic::startNextAction);
}
} }