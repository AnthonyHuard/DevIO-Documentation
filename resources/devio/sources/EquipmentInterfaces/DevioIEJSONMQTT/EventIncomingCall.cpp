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
#include "EventIncomingCall.h"
#include "Interface.h"
#include "Equipments.h"
#include "ActionIncomingCall.h"

namespace DevIO { namespace JsonMQTTIE {
/*
{ 
	"equipmentName":"equipment address", 
	"blocName":"bloc address",
	"free chain":  [
				{ "dataName":"data name", "dataValue":"data value","dataState":"data state(optional)" }, 
				{ "dataName":"data name", "dataValue":"data value","dataState":"data state(optional)"}....]
}
*/
EventIncomingCall::EventIncomingCall(DevIOAutoRequest<DEVIO_SRV_SEND> channelData)
	: m_data( channelData )
	, m_equipmentAddress("")
{
}

USHORT EventIncomingCall::incomingCallStatus() const
{
	if (!m_data.valid())
	{
		DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Invalid data (EventIncomingCall)" );
		return DEVIO_DISCONNECTION;
	}

	return m_data->sStatus.usChannel;
}

void EventIncomingCall::process()
{
	if(!decodeChannelData())
		return;

	EquipmentId equipmentId(
	reinterpret_cast<const unsigned char *>(m_data.source()), 
	m_data->aucChannelAddress, 
	reinterpret_cast<const unsigned char *>(m_equipmentAddress.c_str()), 
	m_data->aucEquipmentCallAddress );

	if(m_msgInfo.topicName == Interface::global().replyTopic())
	{
		EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
		if(!equipment)
		{
			DevIO::kit::ScreenMsg( DEVIO_SCR_RED, "\n Equipment(%s) not connected (EventIncomingCall)" ) % equipmentId;
			std::string acknowledgeMsg = "Acknowledge (equipment not connected)";
			sendACK(acknowledgeMsg);
			return;
		}
		
		equipment->processEvent(*this);
	}
	else
	{
		bool create = false;
		EquipmentAutoErasePtr equipment = Interface::global().equipments.find( equipmentId );
		if (!equipment)
		{
			equipment = Interface::global().equipments.findOrCreate( equipmentId );
			create = true;
		}

		//save data
		equipment->pushBackMsgInfo(m_msgInfo);

		//save historical data
		if(Interface::global().histo())
			equipment->pushBackHistoricalMsgInfo(m_msgInfo);

		if (create)
			equipment->startAction( new ActionIncomingCall(*equipment) );
		else
		{
			//MAJ de la CallAddress avec celle du dernier Message;
			//equipment->id.equipmentCallAddress = equipmentId.equipmentCallAddress;
			DevIO::kit::ScreenMsg( DEVIO_SCR_YELLOW, "\nProcessing EventIncomingCall Equipment(%s) connected " )% equipmentId;	
			USHORT unsollicitedIoCtrl = DevIOReqUnsollicitedIoCtrl((PSZ) Interface::global().serverName().c_str(),
																	(PSZ) equipmentId.equipmentAddress.c_str(),
																	equipment->getEquipmentHandle(),
																	DEVIO_READ_ALL_REALTIME_DATA);
			if ( unsollicitedIoCtrl!= DEVIO_OK )
			{
				DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n Error:%s Processing EventIncomingCall in DevIOReqUnsollicitedIoCtrl( %s,20)")
					% DevIOStatus2Text((e_DEVIO_Status) unsollicitedIoCtrl)
					% equipmentId.equipmentAddress;
			}
		}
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
		std::string acknowledgeMsg = "Acknowledge (Json data error)";
		sendACK(acknowledgeMsg);
		return false;
	}

	if(jsonData.is_null())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) : Json data is_null !!")
			% m_msgInfo.msgid;
		std::string acknowledgeMsg = "Acknowledge (Json data is_null)";
		sendACK(acknowledgeMsg);
		return false;
	}

	 json_spirit::mObject obj = jsonData.get_obj();
	//Get equipment name
	if(!getEquipmentAddress(obj))
		return false;

	//Get bloc name
	getBlocAddress(obj);

	if(m_msgInfo.topicName != Interface::global().replyTopic())
	{
		getArrayOfData(m_msgInfo.dataArray, obj);
		if(m_msgInfo.dataArray.empty())
		{
			DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) : Json data error(data array not found)")
				% m_msgInfo.msgid;
	
			std::string acknowledgeMsg = "Acknowledge (data array not found)";
			sendACK(acknowledgeMsg);
			return false;
		}
	}

	return true;
}

bool EventIncomingCall::getEquipmentAddress(json_spirit::mObject& obj)
{
	json_spirit::mObject::iterator it = obj.find("equipmentName");
	if (it  == obj.end())
	{
		DevIO::kit::ScreenMsg(DEVIO_SCR_RED, "\n msgId(%s) :equipment address not found")
			% m_msgInfo.msgid;

		std::string acknowledgeMsg = "Acknowledge (equipment address not found)";
		sendACK(acknowledgeMsg);
		return false;
	}
	
	m_equipmentAddress = it->second.get_str();
	return true;
}

void EventIncomingCall::getBlocAddress(json_spirit::mObject& obj)
{
	json_spirit::mObject::iterator it = obj.find("blocName");
	if (it != obj.end())
		m_msgInfo.blocAddress = it->second.get_str();
}

void EventIncomingCall::getArrayOfData(json_spirit::mArray& a, json_spirit::mObject& obj)
{
	json_spirit::mObject::iterator it = obj.begin();
	for (; it != obj.end(); it++)
	{
		if (it->second.type() == json_spirit::obj_type)
		{
			json_spirit::mObject dataObj = it->second.get_obj();
			getArrayOfData(a, dataObj);
		}
		else if (it->second.type() == json_spirit::array_type)
		{
			json_spirit::mArray dataArray = it->second.get_array();
			if(dataArray.empty())
				continue;
			else
			{
				// save array & break
				a = dataArray;
				break;	
			}
		} // sinon str_type, bool_type, int_type, real_type --> continue
	}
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
void EventIncomingCall::sendACK(const std::string& acknowledgeMsg)
{
	// Envoyer l'acquittement.
	std::string ack = std::string(m_msgInfo.topicName.c_str(), m_msgInfo.topicName.size() + 1) + std::string(m_msgInfo.qos.c_str(), m_msgInfo.qos.size() + 1)  
						+ "ack" + std::string(acknowledgeMsg.c_str(), acknowledgeMsg.size() + 1) + m_msgInfo.msgid;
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
}
}}