//-----------------------------------------------------------------------------
//                                                                            |
//                              TECHNILOG							          |
//                          4 route de la Noue						          |
//                       91196 GIF SUR YVETTE CEDEX                           |
//                      Phone: 33 (0) 1 69 18 73 00			                  |
//                      Fax:   33 (0) 1 69 07 85 53				              |
//                                                                            |
//                     Copyright (C) TECHNILOG 2000-2018					  |
//                           All Rights Reserved                              |
//                                                                            |
//-----------------------------------------------------------------------------

#ifdef _MSC_VER
   #pragma warning( disable : 4275 4786 4251 )
#endif

#include "stdafx.h"
#include "EventIncomingCall.h"
#include "Interface.h"
#include "Equipments.h"
#include "ActionIncomingCall.h"

namespace DevIO { namespace OrangeIE {

EventIncomingCall::EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: m_data( channelData )
{
}

void EventIncomingCall::process()
{
	if(!decodeChannelData())
		return;

	if(!Interface::global().oneDevice())
	{
		for(size_t i = 0;i< m_vectAddr.size();i++)
		{
			EquipmentId equipmentId(
					reinterpret_cast<const unsigned char *>(m_data.source()), 
					m_data->aucChannelAddress, 
					reinterpret_cast<const unsigned char *>(m_vectAddr[i].c_str()), 
					m_data->aucEquipmentCallAddress );

			EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );
			if(!equipment)
				return;

			equipment->pushBackMsgInfo(m_msgInfo);
			equipment->startAction( new ActionIncomingCall(*equipment) );
		}
	}
	else
	{
		EquipmentId equipmentId(
					reinterpret_cast<const unsigned char *>(m_data.source()), 
					m_data->aucChannelAddress, 
					reinterpret_cast<const unsigned char *>(m_msgInfo.devEUI.c_str()), 
					m_data->aucEquipmentCallAddress );

			EquipmentAutoErasePtr equipment = Interface::global().equipments.findOrCreate( equipmentId );
			if(!equipment)
				return;

			equipment->pushBackMsgInfo(m_msgInfo);
			equipment->startAction( new ActionIncomingCall(*equipment) );
	}
}
bool EventIncomingCall::decodeChannelData()
{
	if(!getmsgInfos())
		return false;
	
	DevIO::kit::ScreenMsg(DEVIO_SCR_BLACK, "\n Message received: [<%s><%s><msgId%s><%s>]")
		% m_msgInfo.topicName 
		% m_msgInfo.qos 
		% m_msgInfo.msgid
		% m_msgInfo.frame;
		

	json_spirit::mValue jsonData;
	if(!json_spirit::read_string(m_msgInfo.frame, jsonData))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) :Json data error")
			%m_msgInfo.msgid;
		return false;
	}

	if(jsonData.is_null())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) : Json data is_null !!")
			% m_msgInfo.msgid;
		return false;
	}
	
	m_msgInfo.obj = jsonData.get_obj();
	if(!Interface::global().oneDevice())
	{
		//Get tags
		if(!getTags(m_msgInfo.obj))
			return false;
	}

	//Get device EUI
	if(!getdevEui(m_msgInfo.devEUI,m_msgInfo.obj))
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) : Json data error(devEUI not found")
			% m_msgInfo.msgid;
		return false;
	}

	return true;
}
bool EventIncomingCall::getmsgInfos()
{
	m_msgInfo.frame = std::string((PSZ)m_data->abyFrame, m_data->ulNumberOfByte);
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
bool EventIncomingCall::getdevEui(std::string & deveui,json_spirit::mObject obj)
{
	json_spirit::mObject::iterator it = obj.find("metadata");
	if (it  == obj.end())
		return false;
	
	json_spirit::mObject::iterator it1 = it->second.get_obj().find("network");
	if (it1 == it->second.get_obj().end())
		return false;
	
	json_spirit::mObject::iterator it2 = it1->second.get_obj().find("lora");
	if (it2 == it1->second.get_obj().end())
		return false;
	
	json_spirit::mObject::iterator it3 = it2->second.get_obj().find("devEUI");
	if (it3 == it2->second.get_obj().end())
		return false;
	
	deveui = it3->second.get_str();

	return true;
}
bool EventIncomingCall::getTags(json_spirit::mObject obj)
{
	std::string AcknowledgeMsg = "Acknowledge (Unknown equipment address)";

	try
	{
		json_spirit::mObject::iterator it = obj.find("tags");
		if (it == obj.end())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) : Json data error(tags not found)")
				% m_msgInfo.msgid;
			AcknowledgeMsg = "Acknowledge (tags not found)";
		}
		else
		{
			json_spirit::mArray tagsArray = it->second.get_array();
			for( unsigned short i = 0; i< tagsArray.size(); i++)
			{
				size_t	found =  tagsArray[i].get_str().find('_');
				if (found != std::string::npos )
				{
					std::string ptag = tagsArray[i].get_str().substr (0,found);
					if(ptag == Interface::global().ptag())
					{
						std::string addr = tagsArray[i].get_str().substr(found+1);
						if(std::find(m_vectAddr.begin(),m_vectAddr.end(),addr) == m_vectAddr.end())
							m_vectAddr.push_back(tagsArray[i].get_str().substr(found+1));
					}
				}
			}
		}
	}
	catch(...)
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) :Json data error")
			% m_msgInfo.msgid;
		m_vectAddr.clear();
		AcknowledgeMsg = "Acknowledge (Json data error)";
	}
		
	if(m_vectAddr.empty())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) :Unknown equipment address/ %s_ not found in tags")
			% m_msgInfo.msgid
			% Interface::global().ptag();

		std::string ack = std::string(m_msgInfo.topicName.c_str(), m_msgInfo.topicName.size() + 1) + std::string(m_msgInfo.qos.c_str(), m_msgInfo.qos.size() + 1)  
						+ "ack" + std::string(AcknowledgeMsg.c_str(), AcknowledgeMsg.size() + 1) + m_msgInfo.msgid;
		// Envoyer des acquittements.
		USHORT ackResult = DevIOLnkSend( (PSZ) m_data.source(),
								(PSZ) m_data->aucChannelAddress,
								(PSZ) m_data->aucEquipmentCallAddress,
								DEVIO_RID_SEND_WITH_NO_ACK,
								static_cast<ULONG>( ack.size() ),
								(PBYTE) ack.data(),
								0 );
		if(ackResult != DEVIO_OK)
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) :failed to send ack(unknown equipment)")
					% m_msgInfo.msgid;
		}

		return false;
	}

	return true;
}
} }