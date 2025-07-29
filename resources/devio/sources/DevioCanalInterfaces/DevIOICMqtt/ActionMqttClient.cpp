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

#include "ActionMqttClient.h"

namespace DevIO { namespace ICMqtt {

// class ActionMqttClient
ActionMqttClient::ActionMqttClient(MqttClient & mqttClient)
		: m_mqttClient(mqttClient)
{
}

ActionMqttClient::~ActionMqttClient()
{
}

ActionMqttClient::Result ActionMqttClient::doStart()
{
	traceStart();
	return start();
}

void ActionMqttClient::cleanRecursively()
{
	if (m_subAction.get())
	{
		m_subAction->cleanRecursively();
	}

	clean();
}

void ActionMqttClient::traceStart() const
{

}

void ActionMqttClient::traceEnd(Result result) const
{
	if (result == Completed)
	{
		DevIOAnalyserClearError();

	}
	else // result == Failed
	{

	}
}

ActionMqttClient::Result ActionMqttClient::processEvent(const EventEndSubActionMqttClient & event)
{
	return event.result;
}

ActionMqttClient::Result ActionMqttClient::startSubAction(ActionMqttClient * pAction)
{
	ActionMqttClient::Ptr action(pAction);
	return startSubAction(action);
}

ActionMqttClient::Result ActionMqttClient::startSubAction(ActionMqttClient::Ptr action)
{
	if (m_subAction.get())
	{
		// La sous-action ne s'est pas terminée. On la nettoie avant de la remplacer.
		m_subAction->cleanRecursively();
	}

	m_subAction = action;

	// Démarrer la sous-action
	Result result = m_subAction->doStart();
	if (result == StillActive)
	{
		// La sous-action se poursuivra à la réception du prochain évenement
		return StillActive;
	}

	// La sous-action est terminée.
	m_subAction->traceEnd(result);
	m_subAction.reset();

	EventEndSubActionMqttClient endSubAction(result);
	return processEvent(endSubAction);
}


// class EventEndSubActionMqttClient

EventEndSubActionMqttClient::EventEndSubActionMqttClient(ActionMqttClient::Result aResult)
	: result(aResult)
{
}


	}
}