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
   #pragma warning( disable : 4275 4251 )
#endif

#include "ActionConnect.h"
#include "Equipment.h"
#include "EventChannel.h"

#include <DevIOKitTrace.h>

namespace DevIO { namespace PatliteIE {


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
	m_equipment.setEquipmentRetryMaxAndTimeout(m_connectRequest->sEquipment[0].usMaxRetry, m_connectRequest->sEquipment[0].ulTimeOut);

	if ( m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already connected") % m_equipment.id;
	}

	//std::string request("\x58\x42\x00\x00\x00\x0a\x02\x00\x0a\x05\x13\x1c\x2f\x10\x02\x3d", 16);
	std::string request("\x58\x42\x00\x00\x00\x06\x02\x0d\x20\x01\x00\x2c", 12);
	DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
								(PSZ) m_equipment.id.channelAddress.c_str(),
								(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( request.size() ),
								(PBYTE) request.data(),
								0 );
	return StillActive;

	m_equipment.setConnected(true);

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

unsigned char Cksum(const std::string& frame)
{
	unsigned char sum = 0;
	for (int i = 0; i < frame.length(); ++i)
		sum = (sum ^ frame[i]);

	return sum;
}

Action::Result ActionConnect::processEvent(const EventChannel & evt)
{
	std::string response = std::string((PSZ)evt.data->abyFrame, evt.data->ulNumberOfByte);

	if (response.length() == 14 && response[7] == '\x1d')
	{
		std::string request("\x58\x42\x00\x00\x00\x07\x02\x00\x13\x02\x02\x11\x02", 13);
		DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
									(PSZ) m_equipment.id.channelAddress.c_str(),
									(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
									DEVIO_RID_SEND_WITH_NO_ACK,
									static_cast<ULONG>( request.size() ),
									(PBYTE) request.data(),
									0 );
		return StillActive;
	}
	else if (response.length() == 18 && response[7] == '\x10')
	{
		std::string request("\x58\x42\x00\x00\x00\x0b\x02\x00\x0a\x06\x00\x00\x04\x30\x10\x00\x28", 17);
		DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
									(PSZ) m_equipment.id.channelAddress.c_str(),
									(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
									DEVIO_RID_SEND_WITH_NO_ACK,
									static_cast<ULONG>( request.size() ),
									(PBYTE) request.data(),
									0 );
		return StillActive;

	}
	else if (response.length() == 51 && response[7] == '\x20')
	{
//< 58420000002d 0220 0b280000040000010106 ffffffffffffffff 3010000100 00255cfffebabdd9 58c232fffe57ff12 4f2f 00 f5
		std::string code = response.substr(47, 2);
		std::string request("\x58\x42\x00\x00\x00\x0a\x02\x00\x0a\x05\x4f\x2f\x2f\x10\x02\x52", 16);
		request.substr(10, 2) = code;
		request[15] = Cksum(request.substr(7, 8));
		DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
									(PSZ) m_equipment.id.channelAddress.c_str(),
									(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
									DEVIO_RID_SEND_WITH_NO_ACK,
									static_cast<ULONG>( request.size() ),
									(PBYTE) request.data(),
									0 );
		return StillActive;
	}


	m_equipment.setConnected(true);

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

Action::Result ActionConnect::subActionReadStatusCompleted(Result subActionResult, ActionReadStatus & subAction)
{
	m_equipment.setConnected(true);

	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
	return Completed;
}

} }
