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

#include "ActionIncomingCall.h"
#include "Equipment.h"
#include "Interface.h"
#include "EventTimerEquipment.h"
#include "EventChannel.h"
#include <DevIOKitTrace.h>

#include <regex>

namespace DevIO { namespace HSTechnikIE {

ActionIncomingCall::ActionIncomingCall(Equipment& equipment, const std::string& frame)
	: Action( equipment )
	, m_frame(frame)
{
}

std::string ActionIncomingCall::traceName() const
{
	return "incoming call";
}

Action::Result ActionIncomingCall::start()
{
	m_equipment.setEquipmentRetryMaxAndTimeout(Interface::global().defaultMaxRetry(), Interface::global().defaultTimeout());
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : ActionIncomingCall::start Telegram received: %s") % m_equipment.id% m_frame;

	if (m_equipment.connected())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Already connected") % m_equipment.id;
	}
	else if (Interface::global().pendingConnect.find(m_equipment.id) != Interface::global().pendingConnect.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s) : Pending connected") % m_equipment.id;
	}
	else
	{
		Interface::global().setEqFromAddress(m_equipment.id.equipmentCallAddress, m_equipment.id.handle, m_equipment.id.equipmentAddress);
		DevIOReqUnsollicitedCall((PSZ)Interface::global().serverName().c_str(),
			DEVIO_RID_UNSOLLICITED_CONNECTION,
			"",
			"",
			(PSZ)m_equipment.id.equipmentAddress.c_str(),
			"");

		m_equipment.renameTo(EquipmentId((PSZ)m_equipment.id.channelInterface.c_str(),
			(PSZ)m_equipment.id.channelAddress.c_str(),
			(PSZ)m_equipment.id.equipmentAddress.c_str(),
			(PSZ)m_equipment.id.equipmentCallAddress.c_str(),
			m_equipment.id.handle));
	}

	std::regex re(";[A-Za-z0-9]{4};\r\n$");
	std::smatch mr;
	if (!std::regex_search(m_frame, mr, re))
	{
		m_equipment.startTimer();
		m_equipment.setPendingWrenchConnected(true);
		return StillActive;
	}
	Interface::global().setWrenchStartMessage(m_equipment.id.equipmentAddress, m_frame);
	m_equipment.setConnected(true);

	return Completed;
}

Action::Result ActionIncomingCall::processEvent(const EventChannel& evt)
{
	std::string frame = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);
	if(Interface::global().traceAllData())
		DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Equipment(%s) : ActionIncomingCall::processEvent Telegram received: %s") % m_equipment.id% frame;

	m_frame += frame;
	std::regex re(";[A-Za-z0-9]{4};\r\n$");
	std::smatch mr;
	if (!std::regex_search(m_frame, mr, re))
	{
		m_equipment.startTimer();
		return StillActive;
	}

	m_equipment.stopTimer();
	m_equipment.setPendingWrenchConnected(false);
	Interface::global().setWrenchStartMessage(m_equipment.id.equipmentAddress, m_frame);
	return Completed;
}

Action::Result ActionIncomingCall::processEvent(const EventTimerEquipment& evt)
{
	DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s) : action time out(Action incomming call)") % m_equipment.id;
	return Failed;
}
}}
