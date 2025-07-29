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

#include "stdafx.h"
#include "ActionDisconnect.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace OPCUAClientIE {
ActionDisconnect::ActionDisconnect(Equipment & equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action(equipment)
	, m_connectRequest(connectRequest)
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

Action::Result ActionDisconnect::start()
{
	if (!m_equipment.connected())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already disconnected\n") % m_equipment.id;
	}
	else
	{
		// unsubscribe from ithems.
		m_equipment.unSubscribe();
		// close the session if no equipment is connected.
		if (Interface::global().closeSession()) 
			return closeSession();

		m_equipment.setConnected(false);
	}

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Completed;
}

Action::Result ActionDisconnect::closeSession()
{
	std::wstring wide_string_serverUrl = std::wstring(m_equipment.serverName().begin(), m_equipment.serverName().end());
	String^ serverUrl = gcnew String(wide_string_serverUrl.c_str());

	String^ displayName = gcnew String("Anonymous");
	if (!Object::Equals(m_equipment.identity(), nullptr))
		displayName = m_equipment.identity()->DisplayName;

	Interface::SessionIdentityMap^ sessionIdentityDictionary = nullptr;
	Interface::SessionData^ sessionData = nullptr;
	if (!Interface::global().sessionDictionary->TryGetValue(serverUrl, sessionIdentityDictionary)
		|| !sessionIdentityDictionary->TryGetValue(displayName, sessionData)
		|| sessionData->session == nullptr
		|| sessionData->equipments == nullptr)
	{
		m_equipment.setConnected(false);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
		return Completed;
	}

	if (sessionData->equipments->Contains(gcnew String(m_equipment.id.equipmentAddress.c_str())))
		sessionData->equipments->Remove(gcnew String(m_equipment.id.equipmentAddress.c_str()));

	if (sessionData->equipments->Count == 0)
	{
		try
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s): close session\n") % m_equipment.id;
			sessionData->session->Close(10000);
		}
		catch (ObjectDisposedException^)
		{
		}
	}

	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
	return Completed;
}
}}