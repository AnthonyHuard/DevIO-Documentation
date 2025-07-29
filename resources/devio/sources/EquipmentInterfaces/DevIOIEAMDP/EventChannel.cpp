//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2019					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "stdafx.h"
#include "EventChannel.h"
#include "Interface.h"
#include "Equipments.h"
#include "ActionUnsollData.h"


namespace DevIO { namespace AMDPIE {

EventChannel::EventChannel(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: data( channelData )
{
}

USHORT EventChannel::channelStatus() const
{
	if (!data.valid())
		return DEVIO_DISCONNECTION;

	return data->sStatus.usChannel;
}

void EventChannel::process()
{
	// L'adresse de l'équipement : DEVICE_ID(AME_XXXXXX)
	// XXXXXX sont les 6 derniers chiffres hexadécimaux de son adresse mac
	if(!decodeChannelData())
		return;

	EquipmentId equipmentId(
			reinterpret_cast<const unsigned char *>(data.source()), 
			data->aucChannelAddress, 
			reinterpret_cast<const unsigned char *>(m_equipmentAddress.c_str()), 
			data->aucEquipmentCallAddress
			);

	DevIO::kit::ScreenMsg( DEVIO_SCR_BLUE, "\n Equipment(%s) Processing EventChannel" ) % equipmentId;

	// Vérification si le message reçu est une notification ou une réponse.
	// Si id n'est pas inclus dans le message, cela est supposé être une notification.
	if(isNotification() ||
		(!isNotification() && (m_msgInfo.topicName == equipmentId.equipmentAddress + "/AME.Result.Get/rpc")))
	{
		EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );
		if(!equipment)
			return;

		equipment->startAction( new ActionUnsollData(*equipment, m_msgInfo) );
	}
	else
	{
		EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
		if(!equipment)
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected (EventChannel)" ) % equipmentId;
			return;
		}
		
		equipment->processEvent(*this);
	}
}

bool EventChannel::isNotification()
{
	try
	{
		json_spirit::mValue jsonData;
		if(!json_spirit::read_string(m_msgInfo.frame, jsonData))
			return false;

		json_spirit::mObject obj = jsonData.get_obj();
		json_spirit::mObject::iterator it = obj.find("id");
		if (it != obj.end()) // return false & save request id
		{
			m_msgInfo.reqid =  it->second.get_str();
			return false;
		}
	}
	catch(...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n isNotification : Json data error");
		return false;
	}

	return true;
}

bool EventChannel::decodeChannelData()
{
	if(!getmsgInfos())
		return false;

	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n EventChannel Message received: [<%s><%s><msgId%s><%s>]")
		% m_msgInfo.topicName 
		% m_msgInfo.qos 
		% m_msgInfo.msgid
		% m_msgInfo.frame;
		

	json_spirit::mValue jsonData;
	if(!json_spirit::read_string(m_msgInfo.frame, jsonData))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) :decodeChannelData (Json data error)")
			%m_msgInfo.msgid;
		sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, m_msgInfo.reqid, "decodeChannelData : Json data error");
		return false;
	}

	if(jsonData.is_null())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) : Json data is_null !!")
			% m_msgInfo.msgid;
		return false;
	}
	
	if(!getEquipmentAddress())
		return false;

	return true;
}
//Deux type de TOPICS:
//AME_XXXXXX/AME.Result.Received : Pour les notifications de résultats.
//AME_XXXXXX/AME.Program.Selected : Pour les changements de programmes.
//AME_XXXXXX/AME.*.*/rpc : Pour les résultats.
bool EventChannel::getEquipmentAddress()
{
	const boost::regex re("(AME_[a-zA-Z0-9]+)\\/AME\\.([a-zA-Z]+).*");
	boost::smatch what;
	if (boost::regex_search( m_msgInfo.topicName, what, re ))
	{
		m_equipmentAddress = what.str(1);
		return true;
	}

	std::string msg = "getEquipmentAddress : Equipment address not found in topic name (" + m_msgInfo.topicName +")";
	sendACK(m_msgInfo.topicName, m_msgInfo.qos, m_msgInfo.msgid, m_msgInfo.reqid, msg);
	return false;
}

bool EventChannel::getmsgInfos()
{
	m_msgInfo.frame = std::string((PSZ)data->abyFrame, data->ulNumberOfByte);
	if (m_msgInfo.frame.empty())
		return false;

	std::size_t found = m_msgInfo.frame.find('\0');
	if (found != std::string::npos)
	{
		if (found > 0 && (found + 1 < m_msgInfo.frame.length()))
		{
			m_msgInfo.topicName = m_msgInfo.frame.substr(0, found );
			m_msgInfo.frame.erase(0, found + 1);
			std::size_t foundQos = m_msgInfo.frame.find('\0');
			if ((foundQos != std::string::npos) && (foundQos > 0) && (foundQos + 1 < m_msgInfo.frame.length()))
			{
				m_msgInfo.qos = m_msgInfo.frame.substr(0, foundQos);
				m_msgInfo.frame.erase(0, foundQos + 1);

				std::size_t foundmsgid = m_msgInfo.frame.find('\0');
				if ((foundmsgid != std::string::npos) && (foundmsgid > 0) && (foundmsgid + 1 < m_msgInfo.frame.length()))
				{
					m_msgInfo.msgid= m_msgInfo.frame.substr(0, foundmsgid);
					m_msgInfo.frame.erase(0, foundmsgid + 1);
				}
				else
					return false;
			}
			else
				return false;
		}
		else
		{	
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n msgId(%s) : topic or qos not found") 
				% m_msgInfo.msgid;
			return false;
		}
	}
	else
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED,"\n msgId(%s) :  error")
			%m_msgInfo.msgid;
		return false;
	}

	return true;
}

void EventChannel::sendACK(const std::string& topicName, const std::string& qos, const std::string& msgid, const std::string& reqid, const std::string& msg)
{
	// Envoyer l'acquittement.
	std::string AcknowledgeMsg = "Acknowledge " + msg;
	std::string ack = std::string(topicName.c_str(), topicName.size() + 1) + std::string(qos.c_str(), qos.size() + 1)  
							+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + msgid;

	USHORT ackResult = DevIOLnkSend((PSZ)data.source(), 
							(PSZ)data->aucChannelAddress,
							(PSZ)data->aucEquipmentCallAddress,
							DEVIO_RID_SEND_WITH_NO_ACK,
							static_cast<ULONG>( ack.size() ),
							(PBYTE) ack.data(),
							0 );
	if(ackResult != DEVIO_OK)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n failed to send ack(msgId %s)") 
				% msgid;
	}
}
}}