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

namespace DevIO { namespace EventHubIE {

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

Action::Result ActionConnect::start()
{
	if (m_equipment.connected())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected\n") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}

	if (!storageConnection())
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}
	
	m_equipment.startTimer();
	return StillActive;
}

Action::Result ActionConnect::processEvent(const EventCallbackConnect & event)
{
	m_equipment.stopTimer();

	if (!event.codeResult())
	{
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Failed;
	}
	
	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}
#pragma managed
bool ActionConnect::storageConnection()
{
	try
	{
		if (!Interface::global().eventProcessorHostInit(m_equipment.configurationName()))
			return false;

		EventProcessorHost ^eventProcessorHost;
		Interface::global().eventProcessorHostDictionary()->TryGetValue(gcnew String(m_equipment.configurationName().c_str()), eventProcessorHost);
		if (eventProcessorHost == nullptr)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : unregistered event processor host\n") % m_equipment.id;
			return false;
		}

 		eventProcessorHost->RegisterEventProcessorFactoryAsync(gcnew EventProcessorFactory(m_equipment));
	}
	catch (Exception ^e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : error while connecting equipment\n %s")
			% m_equipment.id
			% msclr::interop::marshal_as<std::string>(e->ToString());
		return false;
	}
	catch (const std::exception &e)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : error while connecting equipment\n %s")
			% m_equipment.id
			% e.what();
	}

	return true;
}
}}