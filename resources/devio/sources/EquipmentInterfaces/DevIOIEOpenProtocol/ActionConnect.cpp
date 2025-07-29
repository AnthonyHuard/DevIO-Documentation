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
#pragma warning( disable : 4275 4251 4996)
#endif

#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventBLM.h"
#include "EventChannel.h"
#include "ActionReadOneData.h"
#include "ActionWriteOneData.h"
#include "ActionSubscriptions.h"
#include <DevIOKitTrace.h>

#include <boost/algorithm/string/trim.hpp>
#include <msclr/marshal_cppstd.h>

using namespace System::Threading;
using namespace System;

namespace DevIO { namespace IEOpenProtocol {

// class ActionConnect
ActionConnect::ActionConnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action(equipment)
	, m_connectRequest(connectRequest)
{
	memset(&m_object, 0, sizeof m_object);
	m_object.usType = DEVIO_DATA_USHORT;
	strcpy((PSZ)m_object.aucAddress, "MID0001");
	m_object.sValue.s = 1;

	memset(&m_timeObject, 0, sizeof m_timeObject);
	m_timeObject.usType = DEVIO_DATA_STRING;
	m_timeObject.sValue.sBuffer.usObjectType = DEVIO_DATA_USHORT;
	strcpy((PSZ)m_timeObject.aucAddress, "MID0082");

	memset(&m_toolDataObject, 0, sizeof m_toolDataObject);
	m_toolDataObject.usType = DEVIO_DATA_USHORT;
	m_toolDataObject.sValue.us = 5;
	strcpy((PSZ)m_toolDataObject.aucAddress, "MID0040");
	strcpy((PSZ)m_toolDataObject.aucParameters, "005");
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

Action::Result ActionConnect::start()
{
	//m_equipment.setConnected(true);
	//m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	//return Completed;

	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest.data());
	m_equipment.handle(m_connectRequest->sEquipment[0].hHandle);

	if (m_equipment.connected())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s): already connected") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	if (Interface::global().useBlmStreaming() && m_equipment.useBlmStreaming())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s) : Beginning BLM connection") % m_equipment.id;

		std::string callAddress = m_equipment.id.equipmentCallAddress;
		boost::smatch m;
		if (boost::regex_match(callAddress, m, boost::regex("-... S ([^ ]*) ([0-9]+)")))
			callAddress = m.str(1);
		m_currentBLMConnection = gcnew BLMConnect(m_equipment.id.GetManaged());

		System::String^ xxx = msclr::interop::marshal_as<String^>(callAddress);
		std::string user = msclr::interop::marshal_as<std::string>(xxx);

		Object^ connectionInfo = Interface::global().BLMApiMgr()->getConnectionInfo(msclr::interop::marshal_as<String^>(callAddress), 61234);
		m_currentBLMConnection->ConnectToAsync(connectionInfo)
			->ContinueWith(gcnew System::Action<Task<Object^>^>(m_currentBLMConnection, &BLMConnect::ProcessConnectionResult));

		return StillActive;
	}

	m_equipment.resetTighteningIds();

	return startSubAction(new ActionReadOneData(m_equipment, m_object), this, &ActionConnect::subActionReadObjectCompleted);
}


Action::Result ActionConnect::subActionReadObjectCompleted(Result subActionResult, ActionReadOneData & subAction)
{
	if (subActionResult == Failed)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): failed to get controller id") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}
	else
	{
		std::string controllerId = m_equipment.getSerialNumber();
		boost::algorithm::trim(controllerId);
		if (m_equipment.getRevNumParam() == 1)
		{
			std::string controllerName = subAction.m_response.substr(32, 25);
			boost::algorithm::trim(controllerName);
			if (controllerName != m_equipment.id.equipmentAddress)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): wrong device called or bad equipement setup. Received: <%s>") % m_equipment.id % controllerName;
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				m_equipment.setConnected(false);
				return Failed;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nEquipment(%s): connected to controller : %s") % m_equipment.id % controllerName;
			}
		}
		else if (m_equipment.getRevNumParam() >= 5)
		{
			if (controllerId != m_equipment.id.equipmentAddress)
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): wrong device called or bad equipement setup. Received: <%s>") % m_equipment.id % controllerId;
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				m_equipment.setConnected(false);
				return Failed;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nEquipment(%s): connected to controller : %s") % m_equipment.id % controllerId;
			}
		}
		else
		{
			if (controllerId != "NOT_CHECKED")
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s): wrong device called or bad equipement setup. Received: <%s>") % m_equipment.id % controllerId;
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
				m_equipment.setConnected(false);
				return Failed;
			}
			else
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_GREEN, "\nEquipment(%s): connected to controller ") % m_equipment.id;
			}
			if (controllerId == "ALREADY")
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nEquipment(%s):Device already connected") % m_equipment.id;
				m_equipment.setConnected(true);
				m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
				return Completed;
			}
		}
	}

	return startSubAction(new ActionWriteOneData(m_equipment, m_timeObject), this, &ActionConnect::subActionWriteTimeCompleted);
}

Action::Result ActionConnect::subActionWriteTimeCompleted(Result subActionResult, ActionWriteOneData & subAction)
{
	return startSubAction(new ActionReadOneData(m_equipment, m_toolDataObject), this, &ActionConnect::subActionReadToolDataCompleted);
}

Action::Result ActionConnect::subActionReadToolDataCompleted(Result subActionResult, ActionReadOneData& subAction)
{
	// on lance les souscriptions
	std::string subscriptions = std::string(reinterpret_cast<const char*>(m_connectRequest->sEquipment[0].aucParameters));
	ParseParameters(subscriptions);

	if (!m_subscList.empty())
		return startSubAction(new ActionSubscription(m_equipment, m_subscList.front(), true), this, &ActionConnect::subActionSubscriptionCompleted);

	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;

	return Completed;
}

Object^ ActionConnect::BLMConnect::ConnectTo()
{
	return Interface::global().BLMApiMgr()->ConnectTo(connInfo);
}

Task<Object^>^ ActionConnect::BLMConnect::ConnectToAsync(Object^ ci)
{
	connInfo = ci;
	return Task<Object^>::Factory->StartNew(gcnew Func<Object^>(this, &BLMConnect::ConnectTo));
}

void ActionConnect::BLMConnect::ProcessConnectionResult(Task<Object^>^ t)
{
	try {
		Object^ connectionResult = t->Result;
		if (Interface::global().BLMApiMgr()->isConnected(connectionResult))
		{
			deviceInfo = Interface::global().BLMApiMgr()->getDeviceInfo(connectionResult);
			Object^ activeProgramTrapEnableMessage = Interface::global().BLMApiMgr()->getActiveProgramMessageTrapPrototype(true);
			Interface::global().BLMApiMgr()->sendMessageToDevice(deviceInfo, activeProgramTrapEnableMessage);

			int deviceId = Interface::global().BLMApiMgr()->getDeviceIdFromDeviceInfo(deviceInfo);

			Interface::global().eventManager.pushEvent(new EventBLM(EquipmentId(equipmentId), deviceId, true));
			return;
		}
	}
	catch (Exception^ e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\nException: %s") % msclr::interop::marshal_as<std::string>(e->ToString());
	}
	Interface::global().eventManager.pushEvent(new EventBLM(EquipmentId(equipmentId), -1, false));
}

Action::Result ActionConnect::subActionSubscriptionCompleted(Result subActionResult, ActionSubscription & subAction)
{
	m_subscList.pop_front();

	if (!m_subscList.empty())
		return startSubAction(new ActionSubscription(m_equipment, m_subscList.front(), true), this, &ActionConnect::subActionSubscriptionCompleted);

	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionConnect::processEvent(EventChannel const& evnt)
{
	if (evnt.isDisconnection())
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}
	return StillActive;
}

Action::Result ActionConnect::processEvent(EventBLM const& evnt)
{
	if (!evnt.connected)
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;

		// Déconnexion OpenProtocol
		return Failed;
	}
	m_equipment.blmDeviceId(evnt.deviceId);
	Interface::global().setBLMDevice(evnt.deviceId, EquipmentId(m_equipment.id));
	DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\nEquipment(%s) : Ending BLM connection") % m_equipment.id;

	return startSubAction(new ActionReadOneData(m_equipment, m_object), this, &ActionConnect::subActionReadObjectCompleted);
}

void ActionConnect::ParseParameters(std::string const& parameters)
{
	std::string subscriptions;
	Interface::global().parameters[Interface::ParamEqSubscriptions].in(parameters.c_str()).getValue(subscriptions);

	boost::smatch m;
	if (boost::regex_match(subscriptions, m, boost::regex("\\[([^,]+(,[^,]+)*)\\]")))
	{
		subscriptions = m.str(1);
		boost::sregex_iterator ite, it = boost::sregex_iterator(subscriptions.begin(), subscriptions.end(), boost::regex("([^,/]+)(?:/([^,]+))?"));

		for (; it != ite; ++it)
		{
			std::list<std::string> options;
			std::string stage = it->str(2);
			for (auto it2 = boost::sregex_iterator(stage.begin(), stage.end(), boost::regex("[^/]+")); it2 != ite; ++it2)
				options.push_back(it2->str(0));
			std::string revision;
			if (!options.empty())
			{
				revision = options.front();
				options.pop_front();
			}
			m_subscList.push_back(ActionSubscription::Data{ it->str(1), revision, options });
		}
	}


	//if (subscriptions.length() > 0 && subscriptions[0] == '[')
	//{
	//	bool ok = false;
	//	size_t p0 = 1, p;
	//	while ((p = subscriptions.find_first_of(",]", p0)) != std::string::npos)
	//	{
	//		if (p == p0)
	//			break;
	//		m_subscList.push_back(subscriptions.substr(p0, p - p0));
	//		if (subscriptions[p] == ']' && p == subscriptions.length() - 1)
	//		{
	//			ok = true;
	//			break;
	//		}
	//		else if (subscriptions[p] == ']')
	//			break;

	//		p0 = p + 1;
	//	}
	//	if (!ok)
	//	{
	//		m_subscList.clear();
	//	}
	//}
}

} }
