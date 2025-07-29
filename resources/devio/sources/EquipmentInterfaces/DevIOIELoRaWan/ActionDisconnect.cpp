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

#include "stdafx.h"
#include "ActionDisconnect.h"
#include "Equipment.h"
#include "Interface.h"

namespace DevIO { namespace LoRaWANIE {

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

Action::Result ActionDisconnect::start()
{
	if ( !m_equipment.connected() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment(%s): already disconnected") % m_equipment.id;
	}
	
	if( (m_connectRequest->sIoCtrl.usFunction == DEVIO_DISCNX) && m_equipment.data() )
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_YELLOW, "\n Equipment([%s]): has unread samples -> he refuses the disconnect") % m_equipment.id;
		m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_CONNECTION;
		return Completed;
	}
	
	m_equipment.setConnected(false);
	m_connectRequest->sEquipment[0].sStatus.usEquipment = DEVIO_EQUIPMENT_DISCONNECTION;	
	
	if(!NackData())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Equipment(%s): failed to send Nack") % m_equipment.id;
		return Failed;
	}
	
	return Completed;
}
bool ActionDisconnect::NackData()
{
	std::vector<Equipment::s_msgInfo> * msgs = m_equipment.getMsgInfo();
	while(msgs->size())
	{
		std::vector<Equipment::s_msgInfo>::iterator it = msgs->begin();
		std::string AcknowledgeMsg = "NACK disconnection";
		std::string ack = std::string(it->topicName.c_str(), it->topicName.size() + 1) + std::string(it->qos.c_str(), it->qos.size() + 1)  
							+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + it->msgid;
		// Envoyer des acquittements.
		USHORT ackResult = DevIOLnkSend( (PSZ) m_equipment.id.channelInterface.c_str(),
								(PSZ) m_equipment.id.channelAddress.c_str(),
								(PSZ) m_equipment.id.equipmentCallAddress.c_str(),
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( ack.size() ),
								(PBYTE) ack.data(),
								0 );
		if(ackResult != DEVIO_OK)
			return false;
		msgs->erase(it);
	}
	return true;
}

} }