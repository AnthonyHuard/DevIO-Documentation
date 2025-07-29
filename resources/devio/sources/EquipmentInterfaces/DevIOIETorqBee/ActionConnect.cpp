//-----------------------------------------------------------------------------
//                                                                            |
//                                TECHNILOG							          |
//                      Bat 13, Domaine de Saint Paul				          |
//                          102, route de Limours							  |
//                      78471 Saint Rémy Lès Chevreuse						  |
//                       Phone: 33 (0) 1 30 52 26 25		                  |
//                            www.technilog.com								  |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2024					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4251 )
#endif

#include "ActionConnect.h"
#include "Equipment.h"
#include "Interface.h"
#include "ActionReadTelegram.h"

#include <DevIOKitTrace.h>

#include <boost/shared_array.hpp>
#include <boost/assign.hpp>
#include <boost/regex.hpp>
#include <boost/cast.hpp>
#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/regex.hpp>
#include <boost/algorithm/string/split.hpp>
#include <boost/lexical_cast.hpp>


namespace DevIO { namespace HSTechnikIE {

// class ActionConnect
ActionConnect::ActionConnect(Equipment& equipment, DevIOAutoRequest<DEVIO_SRV_IOCTRL_EQUIPMENT> connectRequest)
	: Action(equipment)
	, m_connectRequest(connectRequest)
{
	m_equipment.handle(m_connectRequest->sEquipment[0].hHandle);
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
	// Arrêter le timeout initial de connexion de 5s
	m_equipment.stopInactivityTimer();

	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);
	Interface::global().setEqFromAddress(m_equipment.id.equipmentCallAddress, m_equipment.id.handle, m_equipment.id.equipmentAddress);
	// Rmove equipment from pending list
	if(Interface::global().pendingConnect.size() > 0) Interface::global().pendingConnect.erase(m_equipment.id);

	if (m_equipment.connected())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Already connected") % m_equipment.id;
	}

	if (m_connectRequest->sIoCtrl.usFunction == DEVIO_CNX_UNSOLLICITED)
	{
		std::string rmsg = Interface::global().wrenchStartMessage(m_equipment.id.equipmentAddress);
		if (rmsg.empty())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Start message not found(RMSG)") % m_equipment.id;
			m_equipment.setConnected(false);
			m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;
			return Failed;
		}

		m_equipment.setConnected(true);
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		// ACK for RMSG and data in the spool
		return decodeTelegram(rmsg);
	}
	else
		m_equipment.setWrenchConnected(true);

	m_equipment.setConnected(true);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	// ACK for RMSG and data in the spool
	std::string rmsg = Interface::global().wrenchStartMessage(m_equipment.id.equipmentAddress);
	if (rmsg.empty()) return Completed;
	return decodeTelegram(rmsg);
}

Action::Result ActionConnect::decodeTelegram(const std::string& response)
{
	//  RMSG;01;24320095;30;1;0000000000000009;0000000001005080;0;E389;[CR][LF]
	//	RSIO;01;24320095;25;19;0000;histo01;0;2;1;500;1;0;1000;1;2;ES;OK;? ? ? ;0;0;1;0;0;0;0;0;0;180;545;180;0;0;0;20;0;0;396;0;0;100;0;0;100;0;0;200;5B6B;[CR][LF]
	//	RSIO;01;24320095;25;19;0000;histo01;0;2;1;500;1;0;1000;1;2;ES;OK;? ? ? ;0;0;1;0;0;0;0;0;0;180;545;180;0;0;0;20;0;0;396;0;0;100;0;0;100;0;0;200;5B6B;[CR][LF]

	// RMSG;01;00000001;3;1;0000000000000005;0000000000021088;0;1;RSIO;01;00000001;2;1;0000;
	// NO_NUMMER_SET;5161;1;1;5161;0;0;1000;1;2;ES;OK;? ? ? ;-2;0;45;0;0;0;0;0;0;120;225;120;
	// 0;0;0;32;0;0;297;0;0;100;50;1;221;0;0;200;33E3;[CR][LF]

	m_telegrams.reserve(response.size());
	boost::algorithm::split_regex(m_telegrams, response, boost::regex(";\r\n"));

	if (m_telegrams.size() == 0)
	{
		// Read out tool version
		m_equipment.sendResponse("RRAL", m_equipment.sendTelegramNumber()++, "VERSN;0;0;0;0");
		return Completed;
	}

	std::string rmsg = *m_telegrams.begin();
	m_telegrams.erase(m_telegrams.begin());
	if (!rmsg.empty())
	{
		rmsg += ";\r\n";
		return startSubAction(new ActionReadTelegram(m_equipment, rmsg, true), this, &ActionConnect::subActionReadTelegramCompleted);
	}
	// Read out tool version
	m_equipment.sendResponse("RRAL", m_equipment.sendTelegramNumber()++, "VERSN;0;0;0;0");
	return Completed;
}

Action::Result ActionConnect::subActionReadTelegramCompleted(Result subActionResult, ActionReadTelegram& subAction)
{
	if (m_telegrams.size() == 0)
	{
		// Read out tool version
		m_equipment.sendResponse("RRAL", m_equipment.sendTelegramNumber()++, "VERSN;0;0;0;0");
		return Completed;
	}

	std::string frame = *m_telegrams.begin();
	m_telegrams.erase(m_telegrams.begin());
	if (!frame.empty())
	{
		frame += ";\r\n";
		return startSubAction(new ActionReadTelegram(m_equipment, frame), this, &ActionConnect::subActionReadTelegramCompleted);
	}
	// Read out tool version
	m_equipment.sendResponse("RRAL", m_equipment.sendTelegramNumber()++, "VERSN;0;0;0;0");
	return Completed;
}
}}
